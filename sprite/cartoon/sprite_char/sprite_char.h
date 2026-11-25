/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sprite/cartoon/sprite_char/sprite_char.h
 */
#ifndef __UI_CHAR_H__
#define __UI_CHAR_H__

extern void sprite_uichar_coordinate(int x, int y);
extern int sprite_uichar_init(int char_size);
extern void sprite_uichar_printf(const char *str, ...);

#endif   //__UI_CHAR_H__
