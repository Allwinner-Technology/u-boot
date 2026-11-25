/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sprite/cartoon/sprite_char/sfte/FontEngine.h
 */
#ifndef __FontEngine_h
#define __FontEngine_h

#include <asm/io.h>
#include "sfte.h"
typedef struct _FE_FONT_t {
	SFTE_Face face;
	int bbox_ymin;		    // unit : pixel
	unsigned int line_distance; //
	unsigned int base_width;
	unsigned char *base_addr;
	unsigned int base_psize;

} FE_FONT_t, *FE_FONT;

extern int open_font(const char *font_file, int pixel_size, unsigned int width,
		     unsigned char *addr);
extern int close_font(void);
extern int check_change_line(unsigned int x, unsigned char ch);
extern int draw_bmp_ulc(unsigned int ori_x, unsigned int ori_y,
			unsigned int color);

#endif

/* end of FontEngine.h  */
