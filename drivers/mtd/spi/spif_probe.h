/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2022-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __SPIF_PROBE_H__
#define __SPIF_PROBE_H__

struct spi_flash *spif_flash_probe(unsigned int busnum, unsigned int cs,
				  unsigned int max_hz, unsigned int spi_mode);
void spif_flash_free(struct spi_flash *flash);

#endif

