/* SPDX-License-Identifier: 0BSD */
/*
 * XZ Decoder Integration Header for U-Boot
 *
 * Provides xzBuffToBuffDecompress() - main entry point for XZ decompression
 * with LZMA2 and RISC-V BCJ filter support.
 */

#ifndef LZMA_XZ_DEC_H
#define LZMA_XZ_DEC_H

#include <lzma/LzmaTypes.h>

/**
 * xzBuffToBuffDecompress() - Decompress XZ format data
 *
 * This is the main entry point for XZ decompression, similar to
 * lzmaBuffToBuffDecompress() but supporting:
 * - XZ container format
 * - LZMA2 compression
 * - RISC-V BCJ filter
 *
 * The function automatically detects and handles:
 * - Stream Header/Footer parsing
 * - Block Header parsing (filter chain extraction)
 * - LZMA2 decoding
 * - BCJ filter reversal (if present)
 *
 * @outStream: Output buffer for decompressed data
 * @uncompressedSize: On entry: max output size; On exit: actual decompressed size
 * @inStream: Input buffer containing XZ-formatted data
 * @length: Size of input buffer
 *
 * Return: SZ_OK on success, error code on failure:
 *   - SZ_ERROR_DATA: Corrupted or invalid data
 *   - SZ_ERROR_UNSUPPORTED: Unsupported filters or options
 *   - SZ_ERROR_MEM: Memory allocation failure
 *   - SZ_ERROR_INPUT_EOF: Input buffer too small
 *   - SZ_ERROR_OUTPUT_EOF: Output buffer too small
 */
int xzBuffToBuffDecompress(unsigned char *outStream, SizeT *uncompressedSize,
			    const unsigned char *inStream, SizeT length);

#endif /* LZMA_XZ_DEC_H */
