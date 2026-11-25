/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * drivers/video/sunxi/disp2/hdmi2/config.h
 */
#ifndef _CONFIG_H_
#define _CONFIG_H_
/* #define __LINUX_PLAT__ */

#if defined(__LINUX_PLAT__)
/* define use hdmi phy model */
#if (IS_ENABLED(CONFIG_ARCH_SUN8IW20))
     #ifndef CONFIG_AW_AWPHY
     #define CONFIG_AW_AWPHY        /* allwinner phy */
     #endif
#elif (IS_ENABLED(CONFIG_ARCH_SUN55IW3))
     #ifndef CONFIG_AW_INNOPHY
     #define CONFIG_AW_INNOPHY      /* innosilicon phy */
     #endif
#else
     #ifndef CONFIG_AW_SNPSPHY
     #define CONFIG_AW_SNPSPHY      /* synopsys phy */
     #endif
#endif
#else
/* define use hdmi phy model */
#if (IS_ENABLED(CONFIG_MACH_SUN8IW20))
     #ifndef CONFIG_AW_AWPHY
     #define CONFIG_AW_AWPHY        /* allwinner phy */
     #endif
#elif (IS_ENABLED(CONFIG_MACH_SUN55IW3))
     #ifndef CONFIG_AW_INNOPHY
     #define CONFIG_AW_INNOPHY      /* innosilicon phy */
     #endif
#else
     #ifndef CONFIG_AW_SNPSPHY
     #define CONFIG_AW_SNPSPHY      /* synopsys phy */
     #endif
#endif
#endif /* __LINUX_PLAT__ */

#endif /* _CONFIG_H_ */
