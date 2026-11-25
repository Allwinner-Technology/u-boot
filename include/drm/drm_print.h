/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drm_print.h
 */
#ifndef _DRM_PRINT_H
#define _DRM_PRINT_H
#include <linux/printk.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * struct drm_printer - drm output "stream"
 *
 * Do not use struct members directly.  Use drm_printer_seq_file(),
 * drm_printer_info(), etc to initialize.  And drm_printf() for output.
 */
struct drm_printer {
	void *arg;
	const char *prefix;
};

#define drm_printf(p, fmt, args...)	printf(fmt, ##args)

/**
 * drm_printf_indent - Print to a &drm_printer stream with indentation
 * @printer: DRM printer
 * @indent: Tab indentation level (max 5)
 * @fmt: Format string
 */
#define drm_printf_indent(printer, indent, fmt, ...) \
	drm_printf((printer), "%.*s" fmt, (indent), "\t\t\t\t\tX", ##__VA_ARGS__)

#define DRM_WARN(fmt, args...) pr_err(fmt, ##args)
#define DRM_ERROR(fmt, args...) pr_err(fmt, ##args)
#define DRM_INFO(fmt, args...) pr_info(fmt, ##args)
#define DRM_NOTE(fmt, args...) pr_info(fmt, ##args)
#define DRM_DEBUG(fmt, args...) pr_debug(fmt, ##args)
#define DRM_DEBUG_KMS(fmt, args...) pr_debug(fmt, ##args)
#define DRM_DEBUG_DRIVER(fmt, args...) pr_debug(fmt, ##args)


#ifdef __cplusplus
}
#endif

#endif /*End of file*/
