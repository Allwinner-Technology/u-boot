/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/disp/lcd/tft08006.h
 * tft08006 panel driver
 */

#ifndef _TFT08006_H
#define _TFT08006_H

#include "panels.h"

extern __lcd_panel_t tft08006_panel;

extern s32 bsp_disp_get_panel_info(u32 screen_id, disp_panel_para *info);

#endif /*End of file*/
