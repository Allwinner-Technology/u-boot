/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2016-2026 Allwinner Technology Co., Ltd.
 */

/*
 * Allwinner SoCs display driver.
 */

#ifndef __FD055HD003S_PANEL_H__
#define  __FD055HD003S_PANEL_H__

#include "panels.h"

extern __lcd_panel_t fd055hd003s_panel;

extern s32 bsp_disp_get_panel_info(u32 screen_id, disp_panel_para *info);

#endif
