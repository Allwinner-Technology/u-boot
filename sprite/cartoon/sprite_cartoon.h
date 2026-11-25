/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sprite/cartoon/sprite_cartoon.h
 */
#ifndef __SPRITE_CARTOON_H__
#define __SPRITE_CARTOON_H__

#include <common.h>
#include <malloc.h>

extern int clear_screen(void);
extern int screen_printf_char(int x, int y, const char *str);
int sprite_cartoon_upgrade(int rate);
uint sprite_cartoon_create(int op);

#endif  /* __SPRITE_CARTOON_H__ */
