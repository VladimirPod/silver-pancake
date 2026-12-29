// fsd.c
#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <dirent.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

//<--- file.h --->

#include "error.h"
#include "fsd.h"

//-------------------------------------------------------//
static int compare_items(const void *a, const void *b) {
  const DirItem *item_a = (const DirItem *)a;
  const DirItem *item_b = (const DirItem *)b;
  if (item_a->is_bool_dir != item_b->is_bool_dir) {
    return item_b->is_bool_dir - item_a->is_bool_dir;
  }
  return strcasecmp(item_a->name, item_b->name);
}

//---------------------------------------------------------//
static int check_is_dir(const char *dir_path, const struct dirent *entry) {
#ifdef _DIRENT_HAVE_D_TYPE
  if (entry->d_type == DT_DIR) {
    return 1;
  }
  if (entry->d_type == DT_REG) {
    return 0;
  }
#endif
  char full_path[PATH_MAX];
  int written =
      snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
  if (written < 0 || (size_t)written >= sizeof(full_path)) {
    return 0;
  }
  struct stat statbuf;
  if (stat(full_path, &statbuf) == 0) {
    return S_ISDIR(statbuf.st_mode) ? 1 : 0;
  }
  return 0;
}
//<----- LOAD DIRECTORIES------>

void load_directory(Directory *dlist, const char *path) {

  DIR *dir = opendir(path);
  if (dir == NULL) {
    d_syserr_msg(dlist, errno);
    return;
  }
  
  dlist->err_msg[0] = '\0';
  dlist->total_items = 0;

  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL && dlist->total_items < MAX_ITEMS) {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
      continue;
    }
    DirItem *current = &dlist->entries[dlist->total_items];
    strncpy(current->name, entry->d_name, MAX_NAME_LEN - 1);
    current->name[MAX_NAME_LEN - 1] = '\0';
    current->is_bool_dir = check_is_dir(path, entry);
    dlist->total_items++;
  }
  closedir(dir);
  if (dlist->total_items > 1) {
    qsort(dlist->entries, (size_t)dlist->total_items, sizeof(DirItem),
          compare_items);
  }
}
