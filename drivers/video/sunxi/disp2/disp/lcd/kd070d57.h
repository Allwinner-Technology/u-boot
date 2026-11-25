/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/disp/lcd/kd070d57.h
 * kd070d57 panel driver
 */

#ifndef _KD070D57_H
#define _KD070D57_H

#include "panels.h"

extern __lcd_panel_t kd070d57_panel;

extern s32 bsp_disp_get_panel_info(u32 screen_id, disp_panel_para *info);

#endif /*End of file*/
