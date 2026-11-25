/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/dsp/common/dsp_fdt.h
 */

#ifndef __DSP_FDT_H
#define __DSP_FDT_H

#include <fdt_support.h>
#define DSP_DEBUG  debug
int dts_uart_msg(struct dts_msg_t *pmsg, u32 dsp_id);
int dts_dsp_status(struct dts_msg_t *pmsg, u32 dsp_id);
int dts_gpio_int_msg(struct dts_msg_t *pmsg, u32 dsp_id);
int dts_sharespace_msg(struct dts_msg_t *pmsg, u32 dsp_id);
int dts_get_dsp_memory(ulong *start, u32 *size, u32 dsp_id);
#endif
