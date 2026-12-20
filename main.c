#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

//--------------file.h--------------->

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
  render_ui();

  
  while (keep_running) {
    if (need_resize) {
      need_resize = 0;
      render_ui();
    }

    int key = read_keymap(STDIN_FILENO);
    if (key == KEY_NONE) {
      continue;
    }
    if (key == 'q' || key == KEY_ESC) {
      tcflush(STDIN_FILENO, TCIFLUSH);
      break;
    }
  }

  disable_raw_mode_trm();
  return EXIT_SUCCESS;
}
