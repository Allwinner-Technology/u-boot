/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

#include "sprite_common.h"
#include "./firmware/imgdecode.h"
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
void __dump_dlmap(sunxi_download_info *dl_info)
{
	dl_one_part_info *part_info;
	u32 i;
	char buffer[32];

	printf("*************DOWNLOAD MAP DUMP************\n");
	printf("total download part %d\n", dl_info->download_count);
	printf("\n");
	for (part_info = dl_info->one_part_info, i = 0;
	     i < dl_info->download_count; i++, part_info++) {
		memset(buffer, 0, 32);
		memcpy(buffer, part_info->name, 16);
		printf("download part[%d] name          :%s\n", i, buffer);
		memset(buffer, 0, 32);
		memcpy(buffer, part_info->dl_filename, 16);
		printf("download part[%d] download file :%s\n", i, buffer);
		memset(buffer, 0, 32);
		memcpy(buffer, part_info->vf_filename, 16);
		printf("download part[%d] verify file   :%s\n", i, buffer);
		printf("download part[%d] lenlo         :0x%x\n", i,
		       part_info->lenlo);
		printf("download part[%d] addrlo        :0x%x\n", i,
		       part_info->addrlo);
		printf("download part[%d] encrypt       :0x%x\n", i,
		       part_info->encrypt);
		printf("download part[%d] verify        :0x%x\n", i,
		       part_info->verify);
		printf("\n");
	}
}
