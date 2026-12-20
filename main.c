#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

//--------------file.h--------------->

#include "file_nav.h"
#include "keymap.h"
#include "sig.h"
#include "t_layout.h"
#include "term.h"

//<-----------> ENTRY <-------------->

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;
  init_signal();
  enable_raw_mode_trm();

  FilesNavState state = {0};
  files_nav_init(&state, "/");
  render_ui(&state);

  while (keep_running) {
    if (need_resize) {
      need_resize = 0;
      render_ui(&state);
    }

    int key = read_keymap(STDIN_FILENO);
    if (key == KEY_NONE) {
      continue;
    }
    if (key == 'q' || key == KEY_ESC) {
      tcflush(STDIN_FILENO, TCIFLUSH);
      break;
    }
    if (files_nav_handle_key(&state, key)) {
      render_ui(&state);
    }
  }

  disable_raw_mode_trm();
  return EXIT_SUCCESS;
}
