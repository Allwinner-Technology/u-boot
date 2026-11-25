/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sprite/cartoon/sprite_progressbar/sprite_progressbar.h
 */
#ifndef __SPRITE_PROGRESSBAR_H__
#define __SPRITE_PROGRESSBAR_H__
#include "sprite_progressbar_i.h"
extern  progressbar_t *sprite_cartoon_progressbar_create(int x1, int y1, int x2, int y2, int op);
extern  int       	sprite_cartoon_progressbar_config(progressbar_t *p, int frame_color, int progress_color, int thickness);

extern  int 		sprite_cartoon_progressbar_active(progressbar_t *p);
extern  int 		sprite_cartoon_progressbar_destroy(progressbar_t *p);
extern  int 		sprite_cartoon_progressbar_upgrate(progressbar_t *p, int rate);



#endif   //__SPRITE_PROGRESSBAR_H__
