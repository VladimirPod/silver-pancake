//fsd.h
#ifndef D_READ_H
#define D_READ_H
#pragma once
#include <stdbool.h>
#include <limits.h>

#define MAX_ITEMS 1024
#define MAX_NAME_LEN 256
#define MAX_ERR_LEN 128

typedef struct {
  char name[MAX_NAME_LEN];
  bool is_bool_dir;
} DirItem;

typedef struct {
  char current_path[PATH_MAX];
  DirItem entries[MAX_ITEMS];
  char err_msg[MAX_ERR_LEN];
  int total_items;
  int cursor;
} Directory;

void load_directory(Directory *dlist, const char *path);

#endif


