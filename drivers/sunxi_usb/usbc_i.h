/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

#ifndef  __USBC_I_H__
#define  __USBC_I_H__

#include  <common.h>
#include  <asm/arch/cpu.h>
#include  <asm/arch/usb.h>
#include  <asm/arch/clock.h>

#define  USBC_MAX_OPEN_NUM    8

/* 记录USB的公共信息 */
typedef struct __fifo_info{
    uint port0_fifo_addr;
	uint port0_fifo_size;

    uint port1_fifo_addr;
	uint port1_fifo_size;

	uint port2_fifo_addr;
	uint port2_fifo_size;
}__fifo_info_t;

/* 记录当前USB port所有的硬件信息 */
typedef struct __usbc_otg{
    uint  port_num;
	ulong base_addr;        /* usb base address 		*/

	uint used;             /* 是否正在被使用   		*/
    uint no;               /* 在管理数组中的位置 		*/
}__usbc_otg_t;

#endif   //__USBC_I_H__

