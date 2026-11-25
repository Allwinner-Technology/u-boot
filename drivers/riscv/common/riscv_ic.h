/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/riscv/common/riscv_ic.h
 */

#ifndef __RISCV_IC_H
#define __RISCV_IC_H

#if defined(CONFIG_MACH_SUN8IW21)
#include "../sun8iw21/platform.h"
#define ADDR_TPYE	u32
#define RISCV_STATUS_STR	"allwinner,sun8iw21p1-riscv"
#define RISCV_GPIO_INT_STR	"allwinner,sun8iw21p1-riscv-gpio-int"
#define RISCV_UART_STR		"allwinner,sun8iw21p1-riscv-uart"
#define RISCV_SHARE_SPACE	"allwinner,sun8iw21p1-riscv-share-space"
#elif defined(CONFIG_MACH_SUN50IW11)
#include "../sun50iw11/platform.h"
#define ADDR_TPYE	u32
#define RISCV_UART_STR	"allwinner,sun50iw11-riscv-uart"
#elif defined(CONFIG_MACH_SUN55IW3)
#include "../sun55iw3/platform.h"
#define ADDR_TPYE	u32
#define RISCV_STATUS_STR	"allwinner,sun55iw3-riscv"
#define RISCV_GPIO_INT_STR	"allwinner,sun55iw3-riscv-gpio-int"
#define RISCV_UART_STR		"allwinner,sun55iw3-riscv-uart"
#define RISCV_SHARE_SPACE	"allwinner,sun55iw3-riscv-share-space"
#elif defined(CONFIG_MACH_SUN8IW20)
#include "../sun8iw20/platform.h"
#define ADDR_TPYE	u32
#define RISCV_STATUS_STR	"allwinner,sun8iw20-riscv"
#define RISCV_GPIO_INT_STR	"allwinner,sun8iw20-riscv-gpio-int"
#define RISCV_UART_STR		"allwinner,sun8iw20-riscv-uart"
#define RISCV_SHARE_SPACE	"allwinner,sun8iw20-riscv-share-space"
#elif defined(CONFIG_MACH_SUN300IW1)
#include "../sun300iw1/platform.h"
#define ADDR_TPYE	u32
#define RISCV_STATUS_STR	"allwinner,sun300iw1-riscv"
#define RISCV_GPIO_INT_STR	"allwinner,sun300iw1-riscv-gpio-int"
#define RISCV_UART_STR		"allwinner,sun300iw1-riscv-uart"
#define RISCV_SHARE_SPACE	"allwinner,sun300iw1-riscv-share-space"
#endif
#endif
