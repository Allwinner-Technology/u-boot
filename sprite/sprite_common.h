/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

#include <config.h>
#include <common.h>
#include <sunxi_mbr.h>
#include <sys_config.h>
#include <private_boot0.h>
#include <malloc.h>
#include <sunxi_board.h>
#include <fdt_support.h>
#include "sunxi_flash.h"
void __dump_dlmap(sunxi_download_info *dl_info);
