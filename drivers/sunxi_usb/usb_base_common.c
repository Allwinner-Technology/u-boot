/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */
#include "usb_base.h"
#include "usb_module.h"

extern sunxi_usb_setup_req_t     *sunxi_udev_active;
/*
************************************************************************************************************
*
*                                             function
*
*    name          :
*
*    parmeters     :
*
*    return        :
*
*    note          :
*
*
************************************************************************************************************
*/
int sunxi_usb_dev_register(uint dev_name)
{
	int ret = 0;
	sunxi_usb_dbg("sunxi_usb_dev_register\n");
	switch(dev_name)
	{
#ifdef  SUNXI_USB_DEVICE_MASS
		case SUNXI_USB_DEVICE_MASS:
			sunxi_usb_dbg("register SUNXI_USB_DEVICE_MASS begin\n");
			sunxi_usb_module_reg(SUNXI_USB_DEVICE_MASS);
			sunxi_usb_dbg("register SUNXI_USB_DEVICE_MASS ok\n");
			break;
#endif

#ifdef  SUNXI_USB_DEVICE_EFEX
		case SUNXI_USB_DEVICE_EFEX:
			sunxi_usb_module_reg(SUNXI_USB_DEVICE_EFEX);

			break;
#endif

#ifdef  SUNXI_USB_DEVICE_FASTBOOT
		case SUNXI_USB_DEVICE_FASTBOOT:
			sunxi_usb_module_reg(SUNXI_USB_DEVICE_FASTBOOT);

			break;
#endif

#ifdef CONFIG_SUNXI_BURN
        case SUNXI_USB_DEVICE_BURN:
        	sunxi_usb_module_reg(SUNXI_USB_DEVICE_BURN);

        	break;
#endif

#ifdef CONFIG_SUNXI_USB_DETECT
		case SUNXI_USB_DEVICE_DETECT:
			sunxi_usb_module_reg(SUNXI_USB_DEVICE_DETECT);

			break;
#endif
		default:
			ret = -1;
			break;
	}

	return ret;
}








