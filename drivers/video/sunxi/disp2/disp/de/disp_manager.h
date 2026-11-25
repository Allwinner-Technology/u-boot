/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/disp/de/disp_manager.h
 */
#ifndef __DISP_MANAGER_H__
#define __DISP_MANAGER_H__

#include "disp_private.h"

s32 disp_init_mgr(disp_bsp_init_para * para);
s32 __disp_config_transfer2inner(struct disp_layer_config_inner *cfg_inner,
				      struct disp_layer_config *config);
s32 __disp_config2_transfer2inner(struct disp_layer_config_inner *cfg_inner,
				      struct disp_layer_config2 *config2);
#endif
