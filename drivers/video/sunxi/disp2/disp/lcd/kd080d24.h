/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/disp/lcd/he0801a068.h
 * he0801a-068 panel driver
 */

#ifndef _KD080D24_H
#define _KD080D24_H

#include "panels.h"

extern __lcd_panel_t kd080d24_panel;

extern s32 bsp_disp_get_panel_info(u32 screen_id, disp_panel_para *info);

#endif /*End of file*/
