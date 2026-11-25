/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (C) 2007-2026 Allwinner Technology Co., Ltd.
 */

/*
 * load_file.h
 */
#ifndef _LOAD_FILE_H
#define _LOAD_FILE_H

#ifdef __cplusplus
extern "C" {
#endif

struct file_info_t;

/**
 * file info
 */
struct file_info_t {
	  char *name;
	  char *path;
	  unsigned int file_size;
	  void *file_addr;
	  int (*unload_file)(struct file_info_t *file);
	  int (*print_file_info)(struct file_info_t *file);
};

struct file_info_t *load_file(char *name, char *part_name);



#ifdef __cplusplus
}
#endif

#endif /*End of file*/
