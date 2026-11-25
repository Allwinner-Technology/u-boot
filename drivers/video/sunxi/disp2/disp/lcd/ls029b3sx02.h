/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2017-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/disp/lcd/ls029b3sx02.h
 * ls029b3sx02 panel driver
 */
#ifndef _LS029B3SX02_H
#define _LS029B3SX02_H

#include "panels.h"

extern __lcd_panel_t ls029b3sx02_panel;
extern s32 bsp_disp_get_panel_info(u32 screen_id, disp_panel_para *info);

#endif /*End of file*/
