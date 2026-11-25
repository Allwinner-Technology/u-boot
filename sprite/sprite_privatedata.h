/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */
#ifndef  __SPRITE_PRIVATEDATA_H__
#define  __SPRITE_PRIVATEDATA_H__


extern int sunxi_sprite_store_part_data(void  *mbr);

extern int sunxi_sprite_restore_part_data(void  *mbr);

extern int sunxi_sprite_probe_prvt(void  *mbr);

extern int sunxi_sprite_erase_private_key(void *buffer);
#endif





