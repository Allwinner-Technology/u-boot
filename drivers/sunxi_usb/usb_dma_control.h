/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */
#ifndef  __USB_DMA_CONTROL_H__
#define  __USB_DMA_CONTROL_H__

#include <common.h>

extern int usb_dma_init(uint husb);

extern uint usb_dma_request(void);

extern int usb_dma_release(uint dma_index);

extern int usb_dma_setting(uint dma_index, uint trans_dir, uint ep);

extern int usb_dma_set_pktlen(uint dma_index, uint pkt_len);

extern int usb_dma_start(uint dma_index, uint addr, uint bytes);

extern int usb_dma_stop(uint dma_index);

extern int usb_dma_int_query(void);

extern int usb_dma_int_clear(void);

#endif
