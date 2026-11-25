/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sprite/cartoon/sprite_cartoon_i.h
 */
#ifndef __SPRITE_CARTOON_I_H__
#define __SPRITE_CARTOON_I_H__

#include "sprite_draw/sprite_draw.h"
#include "sprite_progressbar/sprite_progressbar.h"

typedef struct {
	int screen_width;
	int screen_height;
	int screen_size;
	unsigned int color;
	int this_x;
	int this_y;
	char *screen_buf;
} sprite_cartoon_source;

extern  sprite_cartoon_source  sprite_source;


#endif  /* __SPRITE_CARTOON_I_H__ */
