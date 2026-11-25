// SPDX-License-Identifier: 0BSD
/*
 * RISC-V BCJ (Branch/Call/Jump) Filter Decoder for U-Boot
 *
 * Based on xz/src/liblzma/simple/riscv.c
 * Authors: Lasse Collin, Jia Tan, Igor Pavlov
 *
 * This converts absolute addresses in RISC-V binaries back to
 * PC-relative addresses for function calls and address calculations.
 *
 * Adapted for U-Boot environment - removed encoder support,
 * simplified dependencies, uses U-Boot unaligned access helpers.
 */

#include <config.h>
#include <common.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/compat.h>
#include <asm/unaligned.h>
#include "riscv_bcj.h"

/*
 * Check two conditions for AUIPC+inst2 pair matching:
 *   - AUIPC rd == inst2 rs1
 *   - inst2 opcode has lowest two bits set (32-bit instruction)
 */
#define NOT_AUIPC_PAIR(auipc, inst2) \
			((((auipc) << 8) ^ ((inst2) - 3)) & 0xF8003)

/*
 * Check if instruction matches the special BCJ-encoded format:
 *   (1) AUIPC rd == x2 (special marker)
 *   (2) AUIPC bits 12 and 13 set (packed inst2 opcode bits)
 *   (3) inst2_rs1 != x0 and != x2
 */
#define NOT_SPECIAL_AUIPC(auipc, inst2_rs1) \
			((uint32_t)(((auipc) - 0x3117) << 18) >= ((inst2_rs1) & 0x1D))

/*
 * riscv_bcj_decode() - Decode (reverse filter) RISC-V BCJ data
 */
size_t riscv_bcj_decode(uint32_t start_offset, uint8_t *buffer, size_t size)
{
	/* Need at least 8 bytes for valid AUIPC+inst2 pair */
	if (size < 8)
		return 0;

	size -= 8;
	size_t i;

	/* start_offset must be a multiple of 2 (RISC-V instruction alignment) */
	start_offset &= ~(uint32_t)1;


	/* Scan through buffer, advancing by 2 bytes (could have 16-bit insts) */
	for (i = 0; i <= size; i += 2) {
		uint32_t inst = buffer[i];

		/*
		 * Handle JAL instruction (opcode 0xEF)
		 * Only decode JAL with rd=x1 (ra) or rd=x5 (t0) to reduce
		 * false positives in non-code data.
		 */
		if (inst == 0xEF) {
			const uint32_t b1 = buffer[i + 1];

			/* Only filter rd=x1(ra) and rd=x5(t0) */
			if ((b1 & 0x0D) != 0)
				continue;

			const uint32_t b2 = buffer[i + 2];
			const uint32_t b3 = buffer[i + 3];
			const uint32_t pc = start_offset + (uint32_t)i;

			/* Read absolute address and convert to PC-relative */
			uint32_t addr = ((b1 & 0xF0) << 13)
					| (b2 << 9) | (b3 << 1);
			addr -= pc;

			/* Write back the PC-relative JAL instruction */
			buffer[i + 1] = (uint8_t)((b1 & 0x0F)
					| ((addr >> 8) & 0xF0));

			buffer[i + 2] = (uint8_t)(((addr >> 16) & 0x0F)
					| ((addr >> 7) & 0x10)
					| ((addr << 4) & 0xE0));

			buffer[i + 3] = (uint8_t)(((addr >> 4) & 0x7F)
					| ((addr >> 13) & 0x80));

			/* Skip ahead (we processed 4 bytes, loop advances by 2) */
			i += 4 - 2;

		} else if ((inst & 0x7F) == 0x17) {
			/*
			 * Handle AUIPC instruction (opcode 0x17)
			 */
			uint32_t inst2;

			/* Read full 32-bit AUIPC instruction */
			inst |= (uint32_t)buffer[i + 1] << 8;
			inst |= (uint32_t)buffer[i + 2] << 16;
			inst |= (uint32_t)buffer[i + 3] << 24;

			/* Check rd field (bits 11:7) */
			if (inst & 0xE80) {
				/* AUIPC rd != x0 and != x2 */
				inst2 = get_unaligned_le32(buffer + i + 4);

				if (NOT_AUIPC_PAIR(inst, inst2)) {
					i += 6 - 2;
					continue;
				}

				/* Decode "fake" format */
				uint32_t addr = inst & 0xFFFFF000;
				addr += inst2 >> 20;

				inst = 0x17 | (2 << 7) | (inst2 << 12);
				inst2 = addr;


			} else {
				/* AUIPC rd == x0 or == x2 */
				const uint32_t inst2_rs1 = inst >> 27;

				if (NOT_SPECIAL_AUIPC(inst, inst2_rs1)) {
					i += 4 - 2;
					continue;
				}

				/* Decode "real" BCJ-encoded pair */
				uint32_t addr = get_unaligned_be32(buffer + i + 4);
				addr -= start_offset + (uint32_t)i;

				inst2 = (inst >> 12) | (addr << 20);

				inst = 0x17 | (inst2_rs1 << 7)
					| ((addr + 0x800) & 0xFFFFF000);

			}

			/* Write back decoded pair */
			put_unaligned_le32(inst, buffer + i);
			put_unaligned_le32(inst2, buffer + i + 4);

			/* Skip ahead */
			i += 8 - 2;
		}
	}


	return i;
}