/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/hdmi2/hdmi_core/core_cec.h
 */
#ifndef _CORE_CEC_H_
#define _CORE_CEC_H_

int cec_thread_init(void *param);
void cec_thread_exit(void);
s32 hdmi_cec_enable(int enable);
void hdmi_cec_wakup_request(void);

#endif
