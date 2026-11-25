/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2019-2026 Allwinner Technology Co., Ltd.
 */

/*
 * Configuration settings for the Allwinner sunxi lradc of boards.
 */

#ifndef SUNXI_LRADC_VOL_H_
#define SUNXI_LRADC_VOL_H_
#include "sunxi_lradc.h"

#define LRADC_DATA0		(0x0c)
#define LRADC_DATA1		(0x10)

int sunxi_read_lradc_vol(void);

#endif
