// SPDX-License-Identifier: 0BSD
/*
 * XZ Decoder Integration for U-Boot
 *
 * Main entry point for XZ decompression with LZMA2 and RISC-V BCJ support.
 * This ties together the XZ stream parser, LZMA2 decoder, and BCJ filter.
 */

#include <config.h>
#include <common.h>
#include <log.h>
#include <watchdog.h>
#include <linux/string.h>
#include <malloc.h>

#include <lzma/xz_dec.h>
#include "xz_stream.h"
#include "lzma2_dec.h"
#include "riscv_bcj.h"

/* Default LZMA parameters (used if not specified in Block Header) */
#define DEFAULT_LC 2
#define DEFAULT_LP 2
#define DEFAULT_PB 2

int xzBuffToBuffDecompress(unsigned char *outStream, SizeT *uncompressedSize,
			    const unsigned char *inStream, SizeT length)
{
	xz_stream_flags stream_flags;
	xz_block_info block;
	uint8_t lzma2_props = 0;
	uint32_t bcj_start_offset = 0;
	bool has_bcj = false, has_lzma2 = false;
	UInt32 dict_size = 0;
	UInt32 lc = DEFAULT_LC, lp = DEFAULT_LP, pb = DEFAULT_PB;
	SizeT in_pos = 0, out_pos = 0;
	SizeT block_data_start, block_data_end;
	int ret;

	/* Step 1: Parse and validate Stream Header */
	if (length < XZ_STREAM_HEADER_SIZE) {
		debug("XZ: Input too small for header (need %d, have %zu)\n",
		      XZ_STREAM_HEADER_SIZE, length);
		return SZ_ERROR_INPUT_EOF;
	}

	ret = xz_decode_stream_header(inStream, &stream_flags);
	if (ret != SZ_OK) {
		debug("XZ: Stream header decode failed: %d\n", ret);
		return ret;
	}

	in_pos = XZ_STREAM_HEADER_SIZE;
	block.check_type = stream_flags.check_type;

	/* Step 2: Check for Index indicator (0x00) */
	if (inStream[in_pos] == XZ_INDEX_INDICATOR) {
		debug("XZ: Found Index indicator at pos %zu\n", in_pos);
		return SZ_ERROR_DATA;
	}

	/* Decode Block Header */
	ret = xz_decode_block_header(inStream + in_pos, &block);
	if (ret != SZ_OK) {
		debug("XZ: Block header decode failed: %d\n", ret);
		return ret;
	}

	in_pos += block.header_size;

	/* Step 3: Analyze filter chain */
	ret = xz_find_filters(&block, &lzma2_props, &bcj_start_offset, &has_bcj, &has_lzma2);
	if (ret != SZ_OK) {
		debug("XZ: Filter chain analysis failed: %d\n", ret);
		xz_free_block_filters(&block);
		return ret;
	}

	/* Step 4: Decode LZMA2 properties */
	ret = lzma2_props_decode(lzma2_props, &dict_size);
	if (ret != SZ_OK) {
		debug("XZ: LZMA2 props decode failed: %d\n", ret);
		xz_free_block_filters(&block);
		return ret;
	}

	/* Step 5: Determine compressed data boundaries */
	if (block.compressed_size != XZ_VLI_UNKNOWN) {
		block_data_start = in_pos;
		block_data_end = in_pos + (SizeT)block.compressed_size;

		if (block_data_end > length - XZ_STREAM_FOOTER_SIZE) {
			xz_free_block_filters(&block);
			return SZ_ERROR_DATA;
		}
	} else {
		block_data_start = in_pos;
		block_data_end = length - XZ_STREAM_FOOTER_SIZE;
	}

	/* Step 6: Decode LZMA2 data */
	SizeT max_out = *uncompressedSize;
	if (block.uncompressed_size != XZ_VLI_UNKNOWN) {
		if (block.uncompressed_size > max_out) {
			xz_free_block_filters(&block);
			return SZ_ERROR_OUTPUT_EOF;
		}
		max_out = (SizeT)block.uncompressed_size;
	}

	out_pos = 0;
	in_pos = block_data_start;

	ret = lzma2_decode(outStream, &out_pos, max_out,
			inStream, &in_pos, block_data_end,
			dict_size, lc, lp, pb);

	if (ret != SZ_OK) {
		xz_free_block_filters(&block);
		return ret;
	}

	/* Step 7: Apply RISC-V BCJ reverse filter if present */
	if (has_bcj) {
		riscv_bcj_decode(bcj_start_offset, outStream, out_pos);
	}

	/* Step 8: Verify Stream Footer */
	SizeT footer_pos = length - XZ_STREAM_FOOTER_SIZE;
	xz_stream_flags footer_flags;

	ret = xz_decode_stream_footer(inStream + footer_pos, &footer_flags);
	if (ret != SZ_OK) {
		debug("XZ: Stream footer decode failed: %d\n", ret);
		xz_free_block_filters(&block);
		return ret;
	}

	if (stream_flags.check_type != footer_flags.check_type) {
		debug("XZ: Header/footer check type mismatch\n");
		xz_free_block_filters(&block);
		return SZ_ERROR_DATA;
	}

	/* Step 9: Return result */
	*uncompressedSize = out_pos;
	xz_free_block_filters(&block);

	return SZ_OK;
}
