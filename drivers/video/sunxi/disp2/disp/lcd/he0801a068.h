/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/disp/lcd/he0801a068.h
 * he0801a-068 panel driver
 */

#ifndef _HE0801A068_H
#define _HE0801A068_H

#include "panels.h"

extern __lcd_panel_t he0801a068_panel;

extern s32 bsp_disp_get_panel_info(u32 screen_id, disp_panel_para *info);

#endif /*End of file*/
