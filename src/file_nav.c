#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <termios.h>

//<--- file.h --->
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

//<--- files_nav_handle_key --->

bool files_nav_handle_key(FilesNavState *state, int key) {
  if (key == KEY_NONE) {
    return false;
  }
  if (key == KEY_ARROW_UP) {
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
    if (state->dlist.cursor < state->dlist.total_items - 1) {
      state->dlist.cursor++;
      if (state->dlist.cursor >= state->scroll_offset + state->visible_rows) {
        state->scroll_offset = state->dlist.cursor - state->visible_rows + 1;
      }
      return true;
    }
  }
  return false;
}
