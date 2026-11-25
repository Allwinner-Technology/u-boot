// SPDX-License-Identifier: 0BSD
/*
 * XZ Stream Format Parser for U-Boot
 *
 * Parses XZ Stream Headers, Block Headers, Index, and Stream Footer
 * Based on xz format specification
 */

#ifndef XZ_STREAM_H
#define XZ_STREAM_H

#include <stddef.h>
#include <linux/kernel.h>
#include <linux/types.h>
#include "Types.h"

/* Define limits if not available */
#ifndef UINT64_MAX
#define UINT64_MAX 0xFFFFFFFFFFFFFFFFULL
#endif

/* XZ magic bytes */
#define XZ_STREAM_HEADER_MAGIC "\xFD\x37\x7A\x58\x5A\x00"
#define XZ_STREAM_HEADER_MAGIC_SIZE 6
#define XZ_STREAM_FOOTER_MAGIC "\x59\x5A"
#define XZ_STREAM_FOOTER_MAGIC_SIZE 2

/* XZ header/footer sizes */
#define XZ_STREAM_HEADER_SIZE 12
#define XZ_STREAM_FOOTER_SIZE 12
#define XZ_STREAM_FLAGS_SIZE 2
#define XZ_MAX_BLOCK_HEADER_SIZE 1024

/* Check types (from Stream Flags) */
#define XZ_CHECK_NONE       0x00
#define XZ_CHECK_CRC32      0x01
#define XZ_CHECK_CRC64      0x04
#define XZ_CHECK_SHA256     0x0A

/* Filter IDs (VLI encoded in real format) */
#define LZMA_FILTER_LZMA1   0x4000000000000001ULL
#define LZMA_FILTER_LZMA2   0x21
#define LZMA_FILTER_RISCV   0x0B
#define LZMA_FILTER_X86     0x04
#define LZMA_FILTER_POWERPC 0x05
#define LZMA_FILTER_IA64    0x06
#define LZMA_FILTER_ARM     0x07
#define LZMA_FILTER_ARMTHUMB 0x08
#define LZMA_FILTER_ARM64   0x0A
#define LZMA_FILTER_SPARC   0x09
#define LZMA_FILTER_DELTA   0x03

/* VLI (Variable Length Integer) constants */
#define XZ_VLI_BYTES_MAX 9
#define XZ_VLI_MAX ((uint64_t)-1 / 2)

/* Index indicator */
#define XZ_INDEX_INDICATOR 0x00

/* Maximum filters in a chain */
#define XZ_FILTERS_MAX 4

/* Filter info structure */
typedef struct {
	uint64_t id;       /* Filter ID */
	uint8_t *props;    /* Filter properties (allocated) */
	size_t props_size; /* Properties size */
} xz_filter_info;

/* Block info structure */
typedef struct {
	size_t header_size;     /* Block header size */
	uint64_t compressed_size;    /* Compressed size (VLI_UNKNOWN if not stored) */
	uint64_t uncompressed_size;  /* Uncompressed size (VLI_UNKNOWN if not stored) */
	xz_filter_info filters[XZ_FILTERS_MAX + 1]; /* Filter chain */
	int check_type;         /* Check type from Stream Flags */
} xz_block_info;

/* Stream info structure */
typedef struct {
	int check_type;         /* Check type from Stream Flags */
	uint64_t backward_size; /* Backward Size from Stream Footer (Index size) */
} xz_stream_flags;

/* Unknown VLI value */
#define XZ_VLI_UNKNOWN UINT64_MAX

/**
 * xz_vli_decode() - Decode variable-length integer
 *
 * XZ uses VLIs (Variable Length Integers) encoded as:
 * - Each byte: 7 bits of data + 1 continuation bit
 * - Continuation bit 1 = more bytes follow
 * - Continuation bit 0 = last byte
 *
 * @in: Input buffer
 * @in_pos: Input position (updated)
 * @in_size: Input buffer size
 * @vli: Output VLI value
 *
 * Return: 0 on success, error code on failure
 */
int xz_vli_decode(const uint8_t *in, size_t *in_pos, size_t in_size, uint64_t *vli);

/**
 * xz_decode_stream_header() - Parse XZ Stream Header
 *
 * Stream Header format (12 bytes):
 * [Magic 6B] [Stream Flags 2B] [CRC32 4B]
 *
 * @in: Input buffer (at least 12 bytes)
 * @flags: Output stream flags
 *
 * Return: 0 on success, SZ_ERROR_DATA on invalid magic, SZ_ERROR_UNSUPPORTED on unsupported flags
 */
int xz_decode_stream_header(const uint8_t *in, xz_stream_flags *flags);

/**
 * xz_decode_stream_footer() - Parse XZ Stream Footer
 *
 * Stream Footer format (12 bytes):
 * [CRC32 4B] [Backward Size 4B] [Stream Flags 2B] [Magic 2B]
 *
 * @in: Input buffer (at least 12 bytes)
 * @flags: Output stream flags
 *
 * Return: 0 on success, SZ_ERROR_DATA on invalid magic
 */
int xz_decode_stream_footer(const uint8_t *in, xz_stream_flags *flags);

/**
 * xz_decode_block_header() - Parse XZ Block Header
 *
 * Block Header format:
 * [Header Size-1 1B] [Flags 1B] [optional fields] [Padding] [CRC32 4B]
 *
 * Header Size = (first_byte + 1) * 4, max 1024 bytes
 *
 * @in: Input buffer starting at Block Header
 * @block: Output block info (filters must be pre-allocated array)
 *
 * Return: 0 on success, error code on failure
 */
int xz_decode_block_header(const uint8_t *in, xz_block_info *block);

/**
 * xz_find_filters() - Find specific filters in block
 *
 * Helper to find LZMA2 and BCJ filters in the decoded block header.
 *
 * @block: Block info with decoded filters
 * @lzma2_props: Output LZMA2 properties byte (if LZMA2 filter found)
 * @bcj_start_offset: Output BCJ start offset (if BCJ filter found)
 * @has_bcj: Output true if BCJ filter is present
 * @has_lzma2: Output true if LZMA2 filter is present
 *
 * Return: 0 on success, SZ_ERROR_UNSUPPORTED if unsupported filters found
 */
int xz_find_filters(xz_block_info *block,
		    uint8_t *lzma2_props,
		    uint32_t *bcj_start_offset,
		    bool *has_bcj, bool *has_lzma2);

/**
 * xz_free_block_filters() - Free filter properties memory
 *
 * @block: Block info with allocated filter properties
 */
void xz_free_block_filters(xz_block_info *block);

#endif /* XZ_STREAM_H */