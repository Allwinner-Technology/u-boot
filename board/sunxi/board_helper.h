/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2018-2026 Allwinner Technology Co., Ltd.
 */

/*
 * Some init for sunxi platform.
 */

#ifndef _BOARD_HELPER_H_
#define _BOARD_HELPER_H_


void sunxi_dump(void *addr, unsigned int size);
int  sunxi_update_fdt_para_for_kernel(void);
int  sunxi_update_bootcmd(void);
int  sunxi_update_partinfo(void);
int sunxi_update_rotpk_info(void);
int fdt_get_storage_type(void);

#endif
