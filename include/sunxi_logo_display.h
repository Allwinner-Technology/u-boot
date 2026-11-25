/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sunxi_logo_display/sunxi_logo_display.h
 */
#ifndef _SUNXI_LOGO_DISPLAY_H
#define _SUNXI_LOGO_DISPLAY_H

#ifdef __cplusplus
extern "C" {
#endif


int read_bmp_to_kernel(char *partition_name);

int fat_read_logo_to_kernel(char *name);

int show_bmp_on_fb(char *bmp_head_addr, unsigned int fb_id);

int sunxi_bmp_display(char *name);

int sunxi_bmp_dipslay_screen(sunxi_bmp_store_t bmp_info);

int sunxi_advert_display(char *fatname, char *filename);

#ifdef __cplusplus
}
#endif

#endif /*End of file*/
