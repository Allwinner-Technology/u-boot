/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sunxi_tcon_top.h
 */

#ifndef _SUNXI_TCON_TOP_H_
#define _SUNXI_TCON_TOP_H_

#include "tcon_top.h"

int sunxi_tcon_top_get_id(struct udevice *tcon_top);
int sunxi_tcon_top_clk_enable(struct udevice *tcon_top);
int sunxi_tcon_top_clk_disable(struct udevice *tcon_top);

#endif
