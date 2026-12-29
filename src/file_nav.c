#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

//<--- file.h --->
#include "error.h"
#include "file_nav.h"
#include "keymap.h"

//<---  files_nav_init --------->

void files_nav_init(FilesNavState *state, const char *start_path) {
  state->dlist.cursor = 0;
  state->scroll_offset = 0;
  state->visible_rows = 10;
  snprintf(state->dlist.current_path, sizeof(state->dlist.current_path), "%s",
           start_path);
  load_directory(&state->dlist, start_path);
}

//<---------- DIRECTORY ENTRY FUNCTION -------------->
static bool open_selected_dir(FilesNavState *state) {
  char backup_path[PATH_MAX] = {0};
  char next_path[PATH_MAX] = {0};
  int len;

  if (!state->dlist.entries[state->dlist.cursor].is_bool_dir) {
    d_syserr_msg(&state->dlist, ENOTDIR);
    return true;
  }

  len = snprintf(backup_path, sizeof(backup_path), "%s",
                 state->dlist.current_path);
  if (len < 0 || (size_t)len >= sizeof(backup_path)) {
    d_syserr_msg(&state->dlist, ENAMETOOLONG);
    return true;
  }

  if (strcmp(state->dlist.current_path, "/") == 0) {
    len = snprintf(next_path, sizeof(next_path), "/%s",
                   state->dlist.entries[state->dlist.cursor].name);
  } else {
    len = snprintf(next_path, sizeof(next_path), "%s/%s",
                   state->dlist.current_path,
                   state->dlist.entries[state->dlist.cursor].name);
    if (len < 0 || (size_t)len >= sizeof(next_path)) {
      d_syserr_msg(&state->dlist, ENAMETOOLONG);
      return true;
    }
  }

  if (access(next_path, R_OK | X_OK) != 0) {
    d_syserr_msg(&state->dlist, errno);
    return true;
  }

  len = snprintf(state->dlist.current_path, sizeof(state->dlist.current_path),
                 "%s", next_path);
  if (len < 0 || (size_t)len >= sizeof(state->dlist.current_path)) {
    d_syserr_msg(&state->dlist, ENAMETOOLONG);
    return true;
  }
  load_directory(&state->dlist, state->dlist.current_path);
  state->dlist.cursor = 0;
  state->scroll_offset = 0;

  if (state->dlist.total_items <= 0) {
    const char *err_empty = "[ Directory is empty ]";
    snprintf(state->dlist.err_msg, sizeof(state->dlist.err_msg), "%s",
             err_empty);
    return true;
  }

  return false;
}

//<------ back from selected directory ------->

bool back_selected_dir(FilesNavState *state) {
  if (strncmp(state->dlist.current_path, "/",
              sizeof(state->dlist.current_path)) == 0) {
    return false;
  }

  int backup_cursor = state->dlist.cursor;
  char backup_path[PATH_MAX] = {0};
  snprintf(backup_path, sizeof(backup_path), "%s", state->dlist.current_path);
  state->dlist.cursor = backup_cursor;

  char *last_slash = strrchr(state->dlist.current_path, '/');
  if (last_slash != NULL) {
    if (last_slash == state->dlist.current_path) {
      state->dlist.current_path[1] = '\0';
    } else {
      *last_slash = '\0';
    }
  }
  load_directory(&state->dlist, state->dlist.current_path);
  state->dlist.cursor = backup_cursor;

  return false;
}

//<------------ ROUTING FUNCTION ---------->

bool files_nav_handle_key(FilesNavState *state, int key) {
  if (key == KEY_NONE) {
    return false;
  }
  if (key == KEY_ARROW_UP) {
    state->dlist.err_msg[0] = '\0';
    if (state->dlist.cursor > 0) {
      state->dlist.cursor--;

      //<--- Курсор ушёл выше окна — подтягиваем окно
      if (state->dlist.cursor < state->scroll_offset) {
        state->scroll_offset = state->dlist.cursor;
      }
      return true;
    }
  }
  if (key == KEY_ARROW_DOWN) {
    state->dlist.err_msg[0] = '\0';
    if (state->dlist.cursor < state->dlist.total_items - 1) {
      state->dlist.cursor++;
      if (state->dlist.cursor >= state->scroll_offset + state->visible_rows) {
        state->scroll_offset = state->dlist.cursor - state->visible_rows + 1;
      }
      return true;
    }
  }
  if (key == KEY_ENTER || key == KEY_ARROW_RIGHT) {
    open_selected_dir(state);
    return true;
  }
  if (key == KEY_BACKSPACE || key == KEY_ARROW_LEFT) {
    back_selected_dir(state);
    return true;
  }
  return false;
}
