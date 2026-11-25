/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * sunxi_drm_phy.h
 */
#ifndef _SUNXI_DRM_PHY_H
#define _SUNXI_DRM_PHY_H

#include <phy-mipi-dphy.h>

enum phy_mode {
	PHY_MODE_INVALID,
	PHY_MODE_USB_HOST,
	PHY_MODE_USB_HOST_LS,
	PHY_MODE_USB_HOST_FS,
	PHY_MODE_USB_HOST_HS,
	PHY_MODE_USB_HOST_SS,
	PHY_MODE_USB_DEVICE,
	PHY_MODE_USB_DEVICE_LS,
	PHY_MODE_USB_DEVICE_FS,
	PHY_MODE_USB_DEVICE_HS,
	PHY_MODE_USB_DEVICE_SS,
	PHY_MODE_USB_OTG,
	PHY_MODE_UFS_HS_A,
	PHY_MODE_UFS_HS_B,
	PHY_MODE_PCIE,
	PHY_MODE_ETHERNET,
	PHY_MODE_MIPI_DPHY,
	PHY_MODE_SATA,
	PHY_MODE_LVDS,
	PHY_MODE_DP
};

enum phy_submode {
	PHY_SINGLE_ENABLE = 1,
	PHY_DUAL_ENABLE = 2,
};

struct sunxi_drm_phy_cfg {
	enum phy_mode mode;
	enum phy_submode submode;
	struct phy_configure_opts_mipi_dphy mipi_dphy;
};

#endif /*End of file*/
