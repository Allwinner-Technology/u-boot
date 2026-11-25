/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2021-2026 Allwinner Technology Co., Ltd.
 */

#include <common.h>
#include <command.h>
#include <sprite.h>

static int do_sunxi_sysrecovery_test(cmd_tbl_t *cmdtp, int flag, int argc,
				     char *const argv[])
{
	__maybe_unused int ret;
	printf("run sprite recovery\n");
#ifdef CONFIG_SUNXI_SPRITE_LED
	sprite_led_init();
#endif
	ret = sprite_form_sysrecovery();
#ifdef CONFIG_SUNXI_SPRITE_LED
	sprite_led_exit(ret);
#endif
	return ret;
}

U_BOOT_CMD(sunxi_sysrecovery_test, 1, 1, do_sunxi_sysrecovery_test,
	   "-do a sysrecovery test", "NULL\n");
