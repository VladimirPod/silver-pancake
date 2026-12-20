#ifndef FILE_NAV_H
#define FILE_NAV_H
#pragma once
#include "fsd.h"

typedef struct {
  Directory dlist;
  int scroll_offset;
  int visible_rows;
} FilesNavState;

void files_nav_init(FilesNavState *state, const char *start_path);
bool files_nav_handle_key(FilesNavState *state, int key);

#endif
