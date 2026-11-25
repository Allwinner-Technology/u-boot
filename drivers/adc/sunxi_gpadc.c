/*
 *  * Copyright 2000-2009
 *   * Wolfgang Denk, DENX Software Engineering, wd@denx.de.
 *    *
 *     * SPDX-License-Identifier:	GPL-2.0+
 *     */
#include <common.h>
#include <asm/io.h>
#include <physical_key.h>
#include <sys_config.h>
#include <console.h>
#include <asm/arch/clock.h>

#define hal_readl(addr) readl((void *)addr)
#define hal_writel(val, addr) writel((val), (void *)(addr))

static void sunxi_gpadc_channel_enbootstap(int channal)
{
    u32 reg_val;

    reg_val = hal_readl(GP_BOOTSTAP);
    reg_val |= (0x01 << channal);
    hal_writel(reg_val, GP_BOOTSTAP);
}

static void sunxi_gpadc_channel_debootstap(int channal)
{
    u32 reg_val;

    reg_val = hal_readl(GP_BOOTSTAP);
    reg_val &= ~(0x01 << channal);
    hal_writel(reg_val, GP_BOOTSTAP);
}

int sunxi_gpadc_init(void)
{
	uint reg_val = 0;

	/*choose continue work mode and enable ADC*/
	reg_val = hal_readl(GP_CTRL);
	reg_val &= ~(1<<18);
	reg_val |= ((1<<19) | (1<<16));
	hal_writel(reg_val, GP_CTRL);

	/* disable all key irq */
	hal_writel(0, GP_DATA_INTC);
	hal_writel(1, GP_DATA_INTS);

	return 0;
}

int sunxi_gpadc_read(int channel)
{
	u32 ints;
	int key = -1;
	u32 snum = 0;
	u32 reg_val = 0;

	if (VBAT_CHN == channel) {
	reg_val = hal_readl(PMU_TEST);
	reg_val |= (0x01 << 16);
	hal_writel(reg_val, PMU_TEST);
	}

	hal_writel(1 << channel, GP_CS_EN);
	udelay(1500);

	sunxi_gpadc_channel_enbootstap(channel);

	ints = hal_readl(GP_DATA_INTS);
	/* clear the pending data */
	hal_writel((ints & (0x1 << channel)), GP_DATA_INTS);

	/* if there is already data pending, read it */
	if (ints & (GPADC0_DATA_PENDING << channel)) {
		snum = hal_readl((GP_CH0_DATA + (channel * 4)));
	}

	sunxi_gpadc_channel_debootstap(channel);

	if (VBAT_CHN == channel) {
	reg_val = hal_readl(PMU_TEST);
	reg_val &= ~(0x01 << 16);
	hal_writel(reg_val, PMU_TEST);
	}

	key = snum;

	return key;
}

int sunxi_get_gpadc_vol(int channel)
{
	u32 vol_m;

	if (channel < 0) {
		printf("error: channel < 0\n");
		return -1;
	}

	vol_m = sunxi_gpadc_read(channel);

	/* convert to voltage, unit:mV */
	vol_m = (vol_m * 1800) / 4095;

	if (VBAT_CHN == channel) {
	vol_m = vol_m << 2;
	}

	return vol_m;
}

