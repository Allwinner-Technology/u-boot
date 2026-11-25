// SPDX-License-Identifier: 0BSD
/*
 * LZMA2 Decoder for U-Boot
 *
 * Simplified LZMA2 decoder that reuses existing LzmaDec.c
 * Based on xz/src/liblzma/lzma/lzma2_decoder.c
 */

#ifndef LZMA2_DEC_H
#define LZMA2_DEC_H

#include <stddef.h>
#include <linux/types.h>
#include "Types.h"

/* LZMA2 decoder states */
enum lzma2_state {
	LZMA2_STATE_CONTROL,
	LZMA2_STATE_UNCOMPRESSED_1,
	LZMA2_STATE_UNCOMPRESSED_2,
	LZMA2_STATE_COMPRESSED_0,
	LZMA2_STATE_COMPRESSED_1,
	LZMA2_STATE_PROPERTIES,
	LZMA2_STATE_LZMA_INIT_RESET,  /* Reset LZMA state + dictionary (0xA0-0xBF) */
	LZMA2_STATE_LZMA_INIT_CONT,   /* Continue LZMA state (0x80-0x9F) */
	LZMA2_STATE_LZMA,
	LZMA2_STATE_COPY,
};

/* LZMA2 decoder context */
typedef struct {
	enum lzma2_state state;
	enum lzma2_state next_state;

	/* LZMA properties */
	UInt32 lc;
	UInt32 lp;
	UInt32 pb;
	UInt32 dict_size;

	/* Size tracking */
	size_t uncompressed_size;
	size_t compressed_size;

	/* State flags */
	bool need_properties;
	bool need_dictionary_reset;
} lzma2_decoder;

/**
 * lzma2_props_decode() - Decode LZMA2 properties byte
 *
 * LZMA2 uses a single byte to encode dictionary size.
 * Format: bits [5:0] encode dictionary size, bits [7:6] must be 0.
 *
 * @props: Properties byte
 * @dict_size: Output dictionary size
 *
 * Return: 0 on success, SZ_ERROR_UNSUPPORTED on invalid props
 */
int lzma2_props_decode(uint8_t props, UInt32 *dict_size);

/**
 * lzma2_decode() - Decode LZMA2 data
 *
 * LZMA2 format:
 * - Control byte at start of each chunk
 * - For LZMA chunks: uncompressed_size + compressed_size + data
 * - For uncompressed chunks: just size + raw data
 *
 * This function expects the LZMA2 data (after Block Header) and
 * uses existing LzmaDec.c to decode LZMA blocks.
 *
 * @out: Output buffer
 * @out_pos: Current output position (updated)
 * @out_size: Output buffer size
 * @in: Input buffer (LZMA2 encoded data)
 * @in_pos: Current input position (updated)
 * @in_size: Input buffer size
 * @dict_size: Dictionary size from properties
 * @lc: Literal context bits (from properties or defaults)
 * @lp: Literal position bits (from properties or defaults)
 * @pb: Position bits (from properties or defaults)
 *
 * Return: SZ_OK on success, error code on failure
 */
int lzma2_decode(uint8_t *out, SizeT *out_pos, SizeT out_size,
		 const uint8_t *in, SizeT *in_pos, SizeT in_size,
		 UInt32 dict_size, UInt32 lc, UInt32 lp, UInt32 pb);

#endif /* LZMA2_DEC_H */