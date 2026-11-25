/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sunxi_logo_display/sunxi_logo_display.h
 */
#ifndef _DRM_LOGO_H
#define _DRM_LOGO_H

#ifdef __cplusplus
extern "C" {
#endif

int sunxi_show_bmp(char *name);
int sunxi_show_bmp_and_backlight(char *name, char *reg);
int sunxi_backlight_ctrl(char *reg);

#ifdef __cplusplus
}
#endif

#endif /*End of file*/
