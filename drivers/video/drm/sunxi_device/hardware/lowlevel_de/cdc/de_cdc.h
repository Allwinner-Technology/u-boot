/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2020-2026 Allwinner Technology Co., Ltd.
 */

/*
 * Allwinner SoCs display driver.
 */

#ifndef _DE_CDC_H_
#define _DE_CDC_H_

#include <linux/types.h>
#include "de_base.h"
#include "de_channel.h"
#include "../csc/de_csc.h"
#include "../csc/de_csc_table.h"

struct de_cdc_handle {
	struct module_create_info cinfo;
	unsigned int block_num;
	struct de_reg_block **block;
	struct de_cdc_private *private;
};

struct de_cdc_para {
	bool bypass;
};

struct de_cdc_handle *de_cdc_create(struct module_create_info *info);
s32 de_cdc_apply_csc(struct de_cdc_handle *hdl,
	struct de_csc_info *in_info, struct de_csc_info *out_info);
s32 de_cdc_enable(struct de_cdc_handle *hdl, u32 enable);
void de_cdc_update_regs(struct de_cdc_handle *hdl);
s32 de_cdc_dump_state(struct drm_printer *p, struct de_cdc_handle *hdl);
s32 de_cdc_update_local_param(struct de_cdc_handle *hdl);


#endif /* #ifndef _DE_CDC_H_ */
