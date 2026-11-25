/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2022-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __SUNXI_GPADC_H__
#define __SUNXI_GPADC_H__
#include <common.h>


int sunxi_gpadc_init(void);
int sunxi_gpadc_read(int channel);
int sunxi_get_gpadc_vol(int channel);

#endif /*__SUNXI_GPADC_H__*/