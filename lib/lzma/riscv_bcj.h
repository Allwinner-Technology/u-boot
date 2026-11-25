// SPDX-License-Identifier: 0BSD
/*
 * RISC-V BCJ (Branch/Call/Jump) Filter Decoder for U-Boot
 *
 * Based on xz/src/liblzma/simple/riscv.c
 * Authors: Lasse Collin, Jia Tan
 *
 * Adapted for U-Boot environment
 */

#ifndef RISCV_BJ_H
#define RISCV_BJ_H

#include <stddef.h>
#include <linux/types.h>

/**
 * riscv_bcj_decode() - Apply RISC-V BCJ reverse filter (decode)
 *
 * This reverses the RISC-V BCJ filter applied during compression.
 * It converts absolute addresses back to PC-relative addresses
 * for JAL and AUIPC+inst2 instruction pairs.
 *
 * @start_offset: Starting offset of the data (usually 0)
 * @buffer: Buffer containing the data to filter
 * @size: Size of the buffer
 *
 * Return: Number of bytes filtered (should equal size when complete)
 */
size_t riscv_bcj_decode(uint32_t start_offset, uint8_t *buffer, size_t size);

#endif /* RISCV_BJ_H */