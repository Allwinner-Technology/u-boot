/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2016-2026 Allwinner Technology Co., Ltd.
 */

/*
 * Allwinner SoCs hdmi2.0 driver.
 */
#ifndef API_H_
#define API_H_

extern void register_func_to_hdmi_core(struct hdmi_dev_func func);
void hdmitx_api_init(char *name);
void hdmitx_api_exit(void);

#endif	/* API_H_ */
