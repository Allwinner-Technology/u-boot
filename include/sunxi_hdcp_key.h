/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

#ifndef __SUNXI_KEY_DEAL_H__
#define __SUNXI_KEY_DEAL_H__


extern int sunxi_deal_hdcp_key(char *keydata, int keylen);
extern int sunxi_hdcp_key_post_install(void);

#endif
