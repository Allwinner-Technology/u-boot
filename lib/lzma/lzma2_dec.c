// SPDX-License-Identifier: 0BSD
/*
 * LZMA2 Decoder for U-Boot
 *
 * Based on official xz/liblzma implementation:
 * - lzma2_decoder.c (LZMA2 state machine)
 * - lzma_decoder.c (LZMA decoder)
 * - range_decoder.h (Range coder init)
 *
 * CRITICAL: LZMA2 LZMA chunks have a 5-byte init header!
 * - First byte MUST be 0x00 (wasted byte per official spec)
 * - Next 4 bytes are the range coder code value
 * - This is handled by LzmaDec's rc_read_init mechanism
 */

#include <config.h>
#include <common.h>
#include <log.h>
#include <watchdog.h>
#include <linux/string.h>
#include <linux/kernel.h>
#include <linux/compat.h>
#include <malloc.h>

#include "lzma2_dec.h"
#include "LzmaDec.h"

/* Define limits if not available */
#ifndef UINT32_MAX
#define UINT32_MAX 0xFFFFFFFFU
#endif

/* Dictionary size constants */
#define LZMA_DICT_SIZE_MIN (1 << 12)

/* From LzmaDec.c: kMatchSpecLenStart = 274 (kMatchMinLen + kLenNumLowSymbols*2 + kLenNumHighSymbols) */
/* remainLen values:
 *   kMatchSpecLenStart + 1 = 275: init range coder only (read 5 bytes)
 *   kMatchSpecLenStart + 2 = 276: init range coder + probs + state
 */
#define LZMA2_INIT_RANGE_ONLY    275
#define LZMA2_INIT_RANGE_AND_PROBS 276

int lzma2_props_decode(uint8_t props, UInt32 *dict_size)
{
	if (props & 0xC0) {
		debug("LZMA2: ERROR - Props reserved bits set: 0x%02X\n", props);
		return SZ_ERROR_UNSUPPORTED;
	}

	if (props > 40) {
		debug("LZMA2: ERROR - Props value too large: %d\n", props);
		return SZ_ERROR_UNSUPPORTED;
	}

	if (props == 40) {
		*dict_size = UINT32_MAX;
	} else {
		*dict_size = 2 | (props & 1U);
		*dict_size <<= props / 2U + 11;
	}

	if (*dict_size < LZMA_DICT_SIZE_MIN)
		*dict_size = LZMA_DICT_SIZE_MIN;

	debug("LZMA2: Dict size decoded: %u (0x%X)\n", *dict_size, *dict_size);
	return SZ_OK;
}

static int lzma_lclppb_decode(UInt32 *lc, UInt32 *lp, UInt32 *pb, uint8_t byte)
{
	if (byte >= (9 * 5 * 5)) {
		debug("LZMA2: ERROR - LC/LP/PB byte invalid: %d\n", byte);
		return SZ_ERROR_UNSUPPORTED;
	}

	*lc = byte % 9;
	byte /= 9;
	*pb = byte / 5;
	*lp = byte % 5;

	debug("LZMA2: LC/LP/PB decoded: lc=%u, lp=%u, pb=%u\n", *lc, *lp, *pb);
	return SZ_OK;
}

static void *lzma2_alloc(ISzAllocPtr p, size_t size) { (void)p; return malloc(size); }
static void lzma2_free(ISzAllocPtr p, void *address) { (void)p; free(address); }

int lzma2_decode(uint8_t *out, SizeT *out_pos, SizeT out_size,
		 const uint8_t *in, SizeT *in_pos, SizeT in_size,
		 UInt32 dict_size, UInt32 lc, UInt32 lp, UInt32 pb)
{
	CLzmaDec lzma_dec;
	ELzmaStatus lzma_status;
	ISzAlloc alloc;
	SizeT lzma_in_size;
	SizeT chunk_start_dicpos;

	enum lzma2_state state = LZMA2_STATE_CONTROL;
	enum lzma2_state next_state;
	SizeT uncompressed_chunk_size = 0;
	SizeT compressed_chunk_size = 0;
	bool need_properties = true;
	bool need_dict_reset = true;
	bool probs_allocated = false;
	uint8_t props_byte = 0;

	int ret = SZ_OK;


	alloc.Alloc = lzma2_alloc;
	alloc.Free = lzma2_free;

	LzmaDec_CONSTRUCT(&lzma_dec);

	/* External dictionary buffer */
	lzma_dec.dic = out;
	lzma_dec.dicBufSize = out_size;
	lzma_dec.dicPos = 0;

	while (*in_pos < in_size && *out_pos < out_size) {
		uint8_t control;

		schedule();

		switch (state) {
		case LZMA2_STATE_CONTROL:
			control = in[*in_pos];
			(*in_pos)++;


			if (control == 0x00) {
				ret = SZ_OK;
				goto cleanup;
			}

			if (control >= 0xE0 || control == 1) {
				need_properties = true;
				need_dict_reset = true;
			} else if (need_dict_reset) {
				debug("LZMA2: ERROR - Need dict reset but not at reset point\n");
				ret = SZ_ERROR_DATA;
				goto cleanup;
			}

			if (control >= 0x80) {
				/* LZMA compressed chunk */
				uncompressed_chunk_size = (control & 0x1F) << 16;
				state = LZMA2_STATE_UNCOMPRESSED_1;

				if (control >= 0xC0) {
					/* 0xC0-0xFF: New properties */
					need_properties = false;
					next_state = LZMA2_STATE_PROPERTIES;
				} else if (control >= 0xA0) {
					/* 0xA0-0xBF: Reset state with same props */
					next_state = LZMA2_STATE_LZMA_INIT_RESET;
				} else if (need_properties) {
					debug("LZMA2: ERROR - Need properties but not specified\n");
					ret = SZ_ERROR_DATA;
					goto cleanup;
				} else {
					/* 0x80-0x9F: Continue, keep dicPos and probs */
					next_state = LZMA2_STATE_LZMA_INIT_CONT;
				}
			} else {
				if (control > 2) {
					debug("LZMA2: ERROR - Invalid control byte: 0x%02X\n", control);
					ret = SZ_ERROR_DATA;
					goto cleanup;
				}
				state = LZMA2_STATE_COMPRESSED_0;
				next_state = LZMA2_STATE_COPY;
			}

			/* Allocate probs on first LZMA chunk */
			if (need_dict_reset && !probs_allocated) {
				UInt32 actual_dict_size = dict_size;
				if (actual_dict_size > out_size)
					actual_dict_size = out_size;

				uint8_t props_data[5];
				props_data[0] = (uint8_t)(lc + lp * 9 + pb * 45);
				props_data[1] = (uint8_t)(actual_dict_size);
				props_data[2] = (uint8_t)(actual_dict_size >> 8);
				props_data[3] = (uint8_t)(actual_dict_size >> 16);
				props_data[4] = (uint8_t)(actual_dict_size >> 24);


				ret = LzmaDec_AllocateProbs(&lzma_dec, props_data, 5, &alloc);
				if (ret != SZ_OK) {
					debug("LZMA2: ERROR - LzmaDec_AllocateProbs failed: %d\n", ret);
					goto cleanup;
				}

				lzma_dec.dicPos = 0;
				probs_allocated = true;
				need_dict_reset = false;
			}
			break;

		case LZMA2_STATE_UNCOMPRESSED_1:
			uncompressed_chunk_size += (SizeT)(in[(*in_pos)++]) << 8;
			state = LZMA2_STATE_UNCOMPRESSED_2;
			break;

		case LZMA2_STATE_UNCOMPRESSED_2:
			uncompressed_chunk_size += in[(*in_pos)++] + 1U;
			state = LZMA2_STATE_COMPRESSED_0;
			break;

		case LZMA2_STATE_COMPRESSED_0:
			compressed_chunk_size = (SizeT)(in[(*in_pos)++]) << 8;
			state = LZMA2_STATE_COMPRESSED_1;
			break;

		case LZMA2_STATE_COMPRESSED_1:
			compressed_chunk_size += in[(*in_pos)++] + 1U;
			state = next_state;
			break;

		case LZMA2_STATE_PROPERTIES:
			props_byte = in[(*in_pos)++];

			ret = lzma_lclppb_decode(&lc, &lp, &pb, props_byte);
			if (ret != SZ_OK) {
				debug("LZMA2: ERROR - Properties decode failed: %d\n", ret);
				goto cleanup;
			}

			LzmaDec_FreeProbs(&lzma_dec, &alloc);

			UInt32 actual_dict_size2 = dict_size;
			if (actual_dict_size2 > out_size)
				actual_dict_size2 = out_size;

			uint8_t props_data2[5];
			props_data2[0] = props_byte;
			props_data2[1] = (uint8_t)(actual_dict_size2);
			props_data2[2] = (uint8_t)(actual_dict_size2 >> 8);
			props_data2[3] = (uint8_t)(actual_dict_size2 >> 16);
			props_data2[4] = (uint8_t)(actual_dict_size2 >> 24);


			ret = LzmaDec_AllocateProbs(&lzma_dec, props_data2, 5, &alloc);
			if (ret != SZ_OK) {
				debug("LZMA2: ERROR - LzmaDec_AllocateProbs failed: %d\n", ret);
				goto cleanup;
			}

			/* Reset decoder state for new properties */
			lzma_dec.dicPos = 0;
			lzma_dec.processedPos = 0;
			lzma_dec.checkDicSize = 0;
			lzma_dec.state = 0;
			lzma_dec.reps[0] = lzma_dec.reps[1] = lzma_dec.reps[2] = lzma_dec.reps[3] = 1;
			lzma_dec.range = 0;        /* Initialize range to 0 to trigger init */
			lzma_dec.code = 0;         /* Will be filled from input */
			lzma_dec.tempBufSize = 0;  /* Initialize to 0, range decoder will read init bytes */
			lzma_dec.remainLen = LZMA2_INIT_RANGE_AND_PROBS;  /* 280: read 5 init bytes + reset probs */

			/* Reset probs */
			SizeT numProbs = lzma_dec.numProbs;
			for (SizeT i = 0; i < numProbs; i++)
				lzma_dec.probs[i] = 0x400;

			probs_allocated = true;
			state = LZMA2_STATE_LZMA;
			break;

		case LZMA2_STATE_LZMA_INIT_RESET:
			/* 0xA0-0xBF: Reset LZMA state and dictionary, keep properties */

			lzma_dec.dicPos = 0;
			lzma_dec.processedPos = 0;
			lzma_dec.checkDicSize = 0;
			lzma_dec.state = 0;
			lzma_dec.reps[0] = lzma_dec.reps[1] = lzma_dec.reps[2] = lzma_dec.reps[3] = 1;

			/* Reset probs */
			SizeT numProbs2 = lzma_dec.numProbs;
			for (SizeT i = 0; i < numProbs2; i++)
				lzma_dec.probs[i] = 0x400;

			/* Set up range coder init - will read 5 bytes (0x00 + 4-byte code) */
			lzma_dec.range = 0;        /* Initialize range to 0 to trigger init */
			lzma_dec.code = 0;         /* Will be filled from input */
			lzma_dec.remainLen = LZMA2_INIT_RANGE_ONLY;
			lzma_dec.tempBufSize = 0;  /* Initialize to 0, range decoder will read init bytes */

			state = LZMA2_STATE_LZMA;
			break;

		case LZMA2_STATE_LZMA_INIT_CONT:
			/* 0x80-0x9F: Continue - keep dictionary and probs, reset range coder */

			/* Keep dicPos, processedPos, checkDicSize, state, reps, probs */
			/* Only reset range coder - will read 5 bytes */
			lzma_dec.range = 0;        /* Initialize range to 0 to trigger init */
			lzma_dec.code = 0;         /* Will be filled from input */
			lzma_dec.remainLen = LZMA2_INIT_RANGE_ONLY;
			lzma_dec.tempBufSize = 0;  /* Initialize to 0, range decoder will read init bytes */

			state = LZMA2_STATE_LZMA;
			break;

		case LZMA2_STATE_LZMA:
			lzma_in_size = compressed_chunk_size;

				chunk_start_dicpos = lzma_dec.dicPos;
			chunk_start_dicpos = lzma_dec.dicPos;


			/* LZMA decode - will read 5 init bytes first if remainLen >= 278 */
			ret = LzmaDec_DecodeToDic(&lzma_dec, lzma_dec.dicPos + uncompressed_chunk_size,
					in + *in_pos, &lzma_in_size,
					LZMA_FINISH_END, &lzma_status);

			*in_pos += lzma_in_size;


			compressed_chunk_size -= lzma_in_size;

			if (ret != SZ_OK) {
				debug("LZMA2: ERROR - Decode failed: %d\n", ret);
				goto cleanup;
			}

			SizeT produced = lzma_dec.dicPos - chunk_start_dicpos;
			if (produced != uncompressed_chunk_size) {
				debug("LZMA2: ERROR - produced %u, expected %u\n",
				      (unsigned)produced, (unsigned)uncompressed_chunk_size);
				ret = SZ_ERROR_DATA;
				goto cleanup;
			}

			*out_pos = lzma_dec.dicPos;

			if (lzma_status != LZMA_STATUS_FINISHED_WITH_MARK) {
			}

			state = LZMA2_STATE_CONTROL;
			break;

		case LZMA2_STATE_COPY:
			{
				SizeT copy_size = compressed_chunk_size;
				if (copy_size > in_size - *in_pos)
					copy_size = in_size - *in_pos;
				if (copy_size > out_size - *out_pos)
					copy_size = out_size - *out_pos;


				memcpy(out + *out_pos, in + *in_pos, copy_size);
				*in_pos += copy_size;
				*out_pos += copy_size;
				lzma_dec.dicPos = *out_pos;

				compressed_chunk_size -= copy_size;

				if (compressed_chunk_size > 0) {
					ret = SZ_OK;
					goto cleanup;
				}
			}
			state = LZMA2_STATE_CONTROL;
			break;

		default:
			debug("LZMA2: ERROR - Invalid state: %d\n", state);
			ret = SZ_ERROR_FAIL;
			goto cleanup;
		}
	}

cleanup:
	*out_pos = lzma_dec.dicPos;
	LzmaDec_FreeProbs(&lzma_dec, &alloc);
	return ret;
}