/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/disp/lcd/kd101na5.h
 * kd101na5 panel driver
 */

#ifndef _KD101NA5_H
#define _KD101NA5_H

#include "panels.h"

extern __lcd_panel_t kd101na5_panel;

extern s32 bsp_disp_get_panel_info(u32 screen_id, disp_panel_para *info);

#endif /*End of file*/
