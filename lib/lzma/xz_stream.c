// SPDX-License-Identifier: 0BSD
/*
 * XZ Stream Format Parser for U-Boot
 *
 * Parses XZ Stream Headers, Block Headers, Index, and Stream Footer
 * Based on xz format specification and liblzma implementation
 */

#include <config.h>
#include <common.h>
#include <linux/string.h>
#include <linux/types.h>
#include <asm/unaligned.h>
#include <malloc.h>

#include "xz_stream.h"

int xz_vli_decode(const uint8_t *in, size_t *in_pos, size_t in_size, uint64_t *vli)
{
	size_t pos = 0;
	uint64_t value = 0;

	if (*in_pos >= in_size)
		return SZ_ERROR_INPUT_EOF;

	/* Read bytes until continuation bit is 0 */
	do {
		uint8_t byte = in[*in_pos + pos];
		value += (uint64_t)(byte & 0x7F) << (pos * 7);
		pos++;

		/* Check for maximum VLI size */
		if (pos > XZ_VLI_BYTES_MAX)
			return SZ_ERROR_DATA;

		/* Check for valid encoding (must be compact) */
		if (byte == 0x00 && pos > 1)
			return SZ_ERROR_DATA;

		/* Stop if continuation bit is 0 */
		if ((byte & 0x80) == 0)
			break;

		/* Need more input? */
		if (*in_pos + pos >= in_size)
			return SZ_ERROR_INPUT_EOF;

	} while (true);

	*vli = value;
	*in_pos += pos;

	return SZ_OK;
}

int xz_decode_stream_header(const uint8_t *in, xz_stream_flags *flags)
{
	/* Verify magic bytes */
	if (memcmp(in, XZ_STREAM_HEADER_MAGIC, XZ_STREAM_HEADER_MAGIC_SIZE) != 0)
		return SZ_ERROR_DATA;  /* Not XZ format */

	/*
	 * Stream Flags format (2 bytes after magic):
	 * Byte 0: Reserved, must be 0x00
	 * Byte 1: Bits [7:4] reserved (must be 0), Bits [3:0] = Check type
	 *
	 * Skip CRC32 verification as per user request
	 */

	const uint8_t *stream_flags = in + XZ_STREAM_HEADER_MAGIC_SIZE;

	/* Check reserved bits */
	if (stream_flags[0] != 0x00 || (stream_flags[1] & 0xF0) != 0x00)
		return SZ_ERROR_UNSUPPORTED;

	/* Extract check type */
	flags->check_type = stream_flags[1] & 0x0F;

	/* Validate check type */
	if (flags->check_type > 0x0F)
		return SZ_ERROR_UNSUPPORTED;

	/* Backward Size is unknown at this point (from header) */
	flags->backward_size = XZ_VLI_UNKNOWN;

	return SZ_OK;
}

int xz_decode_stream_footer(const uint8_t *in, xz_stream_flags *flags)
{
	/*
	 * Stream Footer format (12 bytes):
	 * [CRC32 4B] [Backward Size 4B] [Stream Flags 2B] [Magic 2B]
	 *
	 * Magic is at end: 'YZ' = 0x59 0x5A
	 * Note: Footer magic is different from header magic!
	 */

	const uint8_t *footer_magic = in + sizeof(uint32_t) * 2 + XZ_STREAM_FLAGS_SIZE;

	/* Verify magic bytes */
	if (memcmp(footer_magic, XZ_STREAM_FOOTER_MAGIC, XZ_STREAM_FOOTER_MAGIC_SIZE) != 0)
		return SZ_ERROR_DATA;

	/*
	 * Skip CRC32 verification as per user request
	 * CRC32 is at in[0..3]
	 */

	/* Backward Size is stored as (real_size / 4 - 1) */
	uint32_t backward_size_raw = get_unaligned_le32(in + sizeof(uint32_t));
	flags->backward_size = (backward_size_raw + 1) * 4;

	/* Stream Flags are at in[8..9] */
	const uint8_t *stream_flags = in + sizeof(uint32_t) * 2;

	/* Check reserved bits */
	if (stream_flags[0] != 0x00 || (stream_flags[1] & 0xF0) != 0x00)
		return SZ_ERROR_UNSUPPORTED;

	/* Extract check type */
	flags->check_type = stream_flags[1] & 0x0F;

	return SZ_OK;
}

/*
 * Decode Block Header Size from first byte
 * Block Header Size = (first_byte + 1) * 4
 */
static size_t xz_block_header_size_decode(uint8_t byte)
{
	return (size_t)(byte + 1) * 4;
}

/*
 * Decode Filter Flags
 * Format: [Filter ID VLI] [Properties Size VLI] [Properties data]
 */
static int xz_decode_filter_flags(const uint8_t *in, size_t *in_pos, size_t in_size,
				  xz_filter_info *filter)
{
	int ret;

	/* Decode Filter ID */
	ret = xz_vli_decode(in, in_pos, in_size, &filter->id);
	if (ret != SZ_OK)
		return ret;

	/* Check for reserved filter IDs */
	if (filter->id >= LZMA_FILTER_LZMA1)  /* Reserved start ID */
		return SZ_ERROR_UNSUPPORTED;

	/* Decode Properties Size */
	uint64_t props_size_vli;
	ret = xz_vli_decode(in, in_pos, in_size, &props_size_vli);
	if (ret != SZ_OK)
		return ret;

	/* Properties size must fit in memory */
	if (props_size_vli > 256)  /* Reasonable limit */
		return SZ_ERROR_UNSUPPORTED;

	filter->props_size = (size_t)props_size_vli;

	/* Read Properties */
	if (*in_pos + filter->props_size > in_size)
		return SZ_ERROR_INPUT_EOF;

	if (filter->props_size > 0) {
		filter->props = malloc(filter->props_size);
		if (filter->props == NULL)
			return SZ_ERROR_MEM;

		memcpy(filter->props, in + *in_pos, filter->props_size);
		*in_pos += filter->props_size;
	} else {
		filter->props = NULL;
	}

	return SZ_OK;
}

int xz_decode_block_header(const uint8_t *in, xz_block_info *block)
{
	size_t pos = 0;
	size_t header_size;
	int ret;
	uint8_t flags;

	/* Initialize filter array */
	for (int i = 0; i <= XZ_FILTERS_MAX; i++) {
		block->filters[i].id = XZ_VLI_UNKNOWN;
		block->filters[i].props = NULL;
		block->filters[i].props_size = 0;
	}

	/* First byte: Block Header Size */
	header_size = xz_block_header_size_decode(in[pos]);
	block->header_size = header_size;
	pos++;

	/* Check header size bounds */
	if (header_size < 8 || header_size > XZ_MAX_BLOCK_HEADER_SIZE)
		return SZ_ERROR_DATA;

	/* Second byte: Block Flags */
	flags = in[pos];
	pos++;

	/*
	 * Block Flags format:
	 * Bit 7: Compressed Size is present
	 * Bit 6: Uncompressed Size is present
	 * Bits 5-4: Reserved (must be 0)
	 * Bits 3-0: Number of filters minus one (0-3 filters means 1-4 filters)
	 */

	/* Check reserved bits */
	if ((flags & 0x30) != 0)
		return SZ_ERROR_UNSUPPORTED;

	/* Get number of filters */
	size_t filter_count = (flags & 0x03) + 1;
	if (filter_count > XZ_FILTERS_MAX)
		return SZ_ERROR_UNSUPPORTED;

	/* Decode Compressed Size if present */
	if (flags & 0x40) {
		ret = xz_vli_decode(in, &pos, header_size - 4, &block->compressed_size);
		if (ret != SZ_OK)
			return ret;
	} else {
		block->compressed_size = XZ_VLI_UNKNOWN;
	}

	/* Decode Uncompressed Size if present */
	if (flags & 0x80) {
		ret = xz_vli_decode(in, &pos, header_size - 4, &block->uncompressed_size);
		if (ret != SZ_OK)
			return ret;
	} else {
		block->uncompressed_size = XZ_VLI_UNKNOWN;
	}

	/* Decode Filter Flags */
	for (size_t i = 0; i < filter_count; i++) {
		ret = xz_decode_filter_flags(in, &pos, header_size - 4, &block->filters[i]);
		if (ret != SZ_OK) {
			xz_free_block_filters(block);
			return ret;
		}
	}

	/* Check padding bytes (must be all zeros) */
	while (pos < header_size - 4) {
		if (in[pos++] != 0x00) {
			xz_free_block_filters(block);
			return SZ_ERROR_UNSUPPORTED;
		}
	}

	/*
	 * CRC32 at end of header (4 bytes) - skip verification as per user request
	 * CRC is at in[header_size - 4 .. header_size - 1]
	 */

	return SZ_OK;
}

void xz_free_block_filters(xz_block_info *block)
{
	for (int i = 0; i <= XZ_FILTERS_MAX; i++) {
		if (block->filters[i].props != NULL) {
			free(block->filters[i].props);
			block->filters[i].props = NULL;
			block->filters[i].props_size = 0;
		}
		block->filters[i].id = XZ_VLI_UNKNOWN;
	}
}

int xz_find_filters(xz_block_info *block,
		    uint8_t *lzma2_props,
		    uint32_t *bcj_start_offset,
		    bool *has_bcj, bool *has_lzma2)
{
	*has_bcj = false;
	*has_lzma2 = false;
	*lzma2_props = 0;
	*bcj_start_offset = 0;

	for (int i = 0; i < XZ_FILTERS_MAX && block->filters[i].id != XZ_VLI_UNKNOWN; i++) {
		uint64_t filter_id = block->filters[i].id;

		if (filter_id == LZMA_FILTER_LZMA2) {
			*has_lzma2 = true;

			/* LZMA2 properties: single byte encoding dictionary size */
			if (block->filters[i].props_size != 1)
				return SZ_ERROR_UNSUPPORTED;

			*lzma2_props = block->filters[i].props[0];

		} else if (filter_id == LZMA_FILTER_RISCV) {
			*has_bcj = true;

			/* RISC-V BCJ properties: optional 4-byte start offset */
			if (block->filters[i].props_size == 0) {
				*bcj_start_offset = 0;
			} else if (block->filters[i].props_size == 4) {
				*bcj_start_offset = get_unaligned_le32(block->filters[i].props);
			} else {
				return SZ_ERROR_UNSUPPORTED;
			}

		} else if (filter_id == LZMA_FILTER_DELTA) {
			/* Delta filter not supported for this use case */
			return SZ_ERROR_UNSUPPORTED;

		} else if (filter_id == LZMA_FILTER_LZMA1 || filter_id == 0x4000000000000001ULL) {
			/* LZMA1 not in XZ format, but might appear in raw streams */
			return SZ_ERROR_UNSUPPORTED;

		} else {
			/* Other BCJ filters (x86, ARM, etc.) - check if supported */
			switch (filter_id) {
			case LZMA_FILTER_X86:
			case LZMA_FILTER_POWERPC:
			case LZMA_FILTER_IA64:
			case LZMA_FILTER_ARM:
			case LZMA_FILTER_ARMTHUMB:
			case LZMA_FILTER_ARM64:
			case LZMA_FILTER_SPARC:
				/* These are valid BCJ filters but not RISC-V */
				return SZ_ERROR_UNSUPPORTED;
			default:
				/* Unknown filter ID */
				return SZ_ERROR_UNSUPPORTED;
			}
		}
	}

	/* LZMA2 must be last filter in chain */
	if (*has_lzma2) {
		int last_idx = 0;
		for (int i = 0; i < XZ_FILTERS_MAX && block->filters[i].id != XZ_VLI_UNKNOWN; i++)
			last_idx = i;

		if (block->filters[last_idx].id != LZMA_FILTER_LZMA2)
			return SZ_ERROR_UNSUPPORTED;
	}

	/* Must have LZMA2 filter */
	if (!*has_lzma2)
		return SZ_ERROR_UNSUPPORTED;

	return SZ_OK;
}