/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/disp/lcd/ST7796S.h
 * he0801a-068 panel driver
 */
#ifndef _JD9161Z_H
#define _JD9161Z_H

#include "panels.h"

extern __lcd_panel_t jd9161z_panel;

extern s32 bsp_disp_get_panel_info(u32 screen_id, disp_panel_para *info);

#endif /*End of file*/
