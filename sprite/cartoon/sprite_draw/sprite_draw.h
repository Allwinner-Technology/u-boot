/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sprite/cartoon/sprite_draw/sprite_draw.h
 */
#ifndef __SPRITE_DRAW_H__
#define __SPRITE_DRAW_H__

extern int sprite_cartoon_ui_draw_hollowrectangle(int x1, int y1, int x2,
						  int y2);
extern int sprite_cartoon_ui_draw_solidrectangle(int x1, int y1, int x2,
						 int y2);
extern int sprite_cartoon_ui_draw_line(int x1, int y1, int x2, int y2);
extern int sprite_cartoon_ui_draw_lineto(int x, int y);
extern int sprite_cartoon_ui_draw_point(int x, int y);
extern int sprite_cartoon_ui_set_color(int color);
extern int sprite_cartoon_ui_get_color(void);
extern int sprite_cartoon_ui_moveto(int x, int y);

#endif   //__SPRITE_DRAW_H__
