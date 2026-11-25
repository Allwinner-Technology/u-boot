/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2014-2026 Allwinner Technology Co., Ltd.
 */

/*
 * some simple description for this code
 */

#ifndef _SUNXI_CODEC_H
#define _SUNXI_CODEC_H


int sunxi_codec_probe(void);
int sunxi_codec_hw_params(u32 sb, u32 sr, u32 ch);
int sunxi_codec_playback_prepare(void);
int sunxi_codec_playback_start(ulong handle, u32 *srcBuf, u32 cnt);
int sunxi_codec_playback_debug(void);

void sunxi_codec_fill_txfifo(u32 *data);
void sunxi_codec_dump_reg(void);

#endif /* __SUNXI_CODEC_H */
