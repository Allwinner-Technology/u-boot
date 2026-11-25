/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2016-2026 Allwinner Technology Co., Ltd.
 */

/*
 * Allwinner SoCs display driver.
 */

#include "default_eink.h"

#ifdef CONFIG_PMIC_TPS65185
#include <power/tps65185.h>
static struct ebc_pwr_ops g_tps65185_ops;
extern int register_ebc_pwr_ops(struct ebc_pwr_ops *ops);
#endif

static void EINK_power_on(void);
static void EINK_power_off(void);

#ifdef CONFIG_PMIC_TPS65185
static void Eink_int_panel(void)
{
	//printk("%s: register tps65185 ops\n", __func__);
	register_ebc_pwr_ops(&g_tps65185_ops);
}

static void Eink_uninit_panel(void)
{
	//printk("%s: unregister tps65185 ops\n", __func__);
	g_tps65185_ops.power_down = NULL;
	g_tps65185_ops.power_on = NULL;
}

static void panel_power_on(void)
{
	//sunxi_lcd_power_enable(sel, 0);
	//config lcd_power pin to open lcd power0
	panel_pin_cfg(1);
}

static void panel_power_off(void)
{
//	panel_pin_cfg(0);
	//sunxi_lcd_power_disable(sel, 0);
	//config lcd_power pin to close lcd power0
}
#endif

static s32 EINK_open_flow(void)
{
	EINK_INFO_MSG("\n");

#ifdef CONFIG_PMIC_TPS65185
	EINK_OPEN_FUNC(Eink_int_panel, 0);
#endif
	EINK_OPEN_FUNC(EINK_power_on, 2);
	return 0;
}

static s32 EINK_close_flow(void)
{
	EINK_INFO_MSG("\n");
	EINK_CLOSE_FUNC(EINK_power_off, 2);
#ifdef CONFIG_PMIC_TPS65185
	EINK_OPEN_FUNC(Eink_uninit_panel, 0);
#endif
	return 0;
}

static void EINK_power_on(void)
{
	EINK_INFO_MSG("EINK_power_on!\n");

#ifdef CONFIG_PMIC_TPS65185
	//tps65185_power_wakeup_with_lock(1);
	if (g_tps65185_ops.power_on) {
		g_tps65185_ops.power_on();
	} else {
		pr_warn("[%s]: tps65185 power on func has not been registed yet\n", __func__);
	}
	panel_power_on();
#else
	/* pwr3 pb2 */
	panel_gpio_set_value(0, 1);
	mdelay(1);
	/* pwr0 pb0 */
	panel_gpio_set_value(1, 1);
	mdelay(1);
	/* pb1 */
	panel_gpio_set_value(2, 1);
	mdelay(1);
	/* pwr2 pd6 */
	panel_gpio_set_value(3, 1);
	mdelay(1);
	/* pwr com pd7 */
	panel_gpio_set_value(4, 1);
	mdelay(1);

	panel_gpio_set_value(5, 1);
	mdelay(2);

	panel_pin_cfg(1);
#endif
}

static void EINK_power_off(void)
{
	EINK_INFO_MSG("EINK_power_off!\n");
#ifdef CONFIG_PMIC_TPS65185
	//tps65185_power_wakeup_with_lock(0);
	if (g_tps65185_ops.power_down) {
		g_tps65185_ops.power_down();
	} else {
		pr_warn("[%s]: tps65185 power down func has not been registed yet\n", __func__);
	}
	panel_power_off();
#else
	panel_pin_cfg(0);

	panel_gpio_set_value(5, 0);
	mdelay(1);

	panel_gpio_set_value(4, 0);
	mdelay(1);

	panel_gpio_set_value(3, 0);
	mdelay(1);

	panel_gpio_set_value(2, 0);
	mdelay(1);

	panel_gpio_set_value(1, 0);
	mdelay(1);

	panel_gpio_set_value(0, 0);
	mdelay(2);
#endif
}

struct __eink_panel ed060xd4u2_tc = {
	/* panel driver name, must mach the eink_panel_name in sys_config.fex */
	.name = "ed060xd4u2_tc",
	.func = {
		 .cfg_open_flow = EINK_open_flow,
		 .cfg_close_flow = EINK_close_flow,
		}
	,
};
