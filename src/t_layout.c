#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "drawing_fsd.h"
#include "file_nav.h"
#include "t_layout.h"

#define memfree(ptr)                                                           \
  do {                                                                         \
    free(ptr);                                                                 \
    (ptr) = NULL;                                                              \
  } while (0)

#define MAX_SIZE 65536

//<----- GET TRM SIZE -------------------->
static TrmSize get_trm_size(void) {
  struct winsize ws = {0};
  if (ioctl(STDIN_FILENO, TIOCGWINSZ, &ws) == -1 &&
      ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) {
    return (TrmSize){.cols = 80, .rows = 24};
  }
  unsigned short rows = (ws.ws_row > 0) ? ws.ws_row : 24;
  unsigned short cols = (ws.ws_col > 0) ? ws.ws_col : 80;

  return (TrmSize){.cols = cols, .rows = rows};
}

//<------- UTF-8 ------------------------>
static int utf8_char_len(unsigned char c) {
  if ((c & 0x80) == 0) {
    return 1;
  }
  if ((c & 0xE0) == 0xC0) {
    return 2;
  }
  if ((c & 0xF0) == 0xE0) {
    return 3;
  }
  if ((c & 0xF8) == 0xF0) {
    return 4;
  }
  return 1;
}

//<-----RENDER BORDER TRM----------------->
void render_border_trm(char *array, size_t array_length, const char *text,
                       TrmSize tsize, TrmStyle tstyle) {
  int inner_width = tsize.cols - 4;

  //<------- top border -------->
  if (strcmp(text, "__TOP_BORDER_") == 0) {
    char border_line[4096] = {0};
    int lines_count = tsize.cols - 2;
    if (lines_count > 1360) {
      lines_count = 1360;
    }
    for (int i = 0; i < lines_count; i++) {
      border_line[(ptrdiff_t)i * 3] = (char)0xE2;
      border_line[(ptrdiff_t)(i * 3) + 1] = (char)0x94;
      border_line[(ptrdiff_t)(i * 3) + 2] = (char)0x80;
    }
    border_line[(ptrdiff_t)lines_count * 3] = '\0';
    (void)snprintf(array, array_length, "┌%s┐", border_line);
    return;
  }

  //<------ bottom border ------->
  if (strcmp(text, "__BOTTOM_BORDER_") == 0) {
    char border_line[4096] = {0};
    int lines_count = tsize.cols - 2;
    if (lines_count > 1360) {
      lines_count = 1360;
    }
    for (int i = 0; i < lines_count; i++) {
      border_line[(ptrdiff_t)i * 3] = (char)0xE2;
      border_line[(ptrdiff_t)(i * 3) + 1] = (char)0x94;
      border_line[(ptrdiff_t)(i * 3) + 2] = (char)0x80;
    }
    border_line[(ptrdiff_t)lines_count * 3] = '\0';
    (void)snprintf(array, array_length, "└%s┘", border_line);
    return;
  }

  //<------- content ---------->
  char clean_content[1024] = {0};

  if (tstyle.is_current) {
    (void)snprintf(clean_content, sizeof(clean_content), "▓  %s", text);
  } else {
    (void)snprintf(clean_content, sizeof(clean_content), "   %s", text);
  }

  //<------ utf-8 ------------->
  int visible_length = 0;
  int byte_idx = 0;
  while (clean_content[byte_idx] != '\0') {
    byte_idx += utf8_char_len((unsigned char)clean_content[byte_idx]);
    visible_length++;
  }

  //<--- lines right && left --->
  int padding_needed = inner_width - visible_length;
  if (padding_needed < 0) {
    padding_needed = 0;
  }
  tstyle.font_style = 1;
  (void)snprintf(array, array_length, "│ \033[%d;%dm%s%-*s\033[0m │",
                 tstyle.font_style, tstyle.fg_color, clean_content,
                 padding_needed, "");
}

//<------------- BUF APPEND --------------------->

__attribute__((format(printf, 2, 3))) void buf_append(ScreenBuf *sbf,
                                                      const char *fmt, ...) {
  if (sbf->remaining <= 1) {
    return;
  }
  va_list args;
  va_start(args, fmt);
  int written = vsnprintf(sbf->ptr, sbf->remaining, fmt, args);
  va_end(args);

  if (written > 0) {
    if ((size_t)written >= sbf->remaining) {
      sbf->ptr += (sbf->remaining - 1);
      sbf->remaining = 1;
    } else {
      sbf->ptr += written;
      sbf->remaining -= (size_t)written;
    }
  }
}

//<---------RENDER UI ------------------------->
void render_ui(FilesNavState *state) {
  static unsigned short last_cols = 0;
  static unsigned short last_rows = 0;
  TrmSize tsize = get_trm_size();
  int resized = (tsize.cols != last_cols || tsize.rows != last_rows);
  last_cols = tsize.cols;
  last_rows = tsize.rows;

  if (tsize.rows < 10 || tsize.cols < 30) {
    char win_size_err[256];
    int len =
        snprintf(win_size_err, sizeof(win_size_err),
                 "\033[?2026h\033[2J\033[H\033[31m \n Окно слишком маленькое "
                 "(%ux%u).\n Увеличьте размер.\033[0m\033[?2026l",
                 tsize.cols, tsize.rows);
    if (len > 0) {
      write(STDOUT_FILENO, win_size_err, (size_t)len);
    }
    return;
  }

  char *screen_buffer = calloc(MAX_SIZE, sizeof(char));
  if (screen_buffer == NULL) {
    const char *alloc_err = "Can't allocate memory for buffer!\n";
    write(STDERR_FILENO, alloc_err, strlen(alloc_err));
    return;
  }

  ScreenBuf sbf = {.ptr = screen_buffer, .remaining = MAX_SIZE};
  TrmStyle tstyle = {0};
  char line_style[4096];

  //<--- We freeze the terminal screen update for the duration of the frame
  // recording.

  buf_append(&sbf, "\033[?2026h");
  if (resized) {
    buf_append(&sbf, "\033[2J\033[H");
  } else {
    buf_append(&sbf, "\033[H");
  }

  //<------------TOP SCREEN ***----------->
  buf_append(&sbf,
             " 🖥️  \033[7;36m🅂 🅈 🅂 🅃 🄴 🄼  🄽 🄰 🅅 🄸 🄶 🄰 🅃 🄾 🅁 \033[0m\033[K");

  buf_append(&sbf,
             " 📀 \033[7;36m🄿 🄰 🅃 🄷 ❭❭❭\033[0m\033[7;33m %s \033[0m\033[K\n",
             state->dlist.current_path);

  //<----- Top border ***------------>

  render_border_trm(line_style, sizeof(line_style), "__TOP_BORDER_", tsize,
                    tstyle);
  buf_append(&sbf, "%s\n", line_style);

  //<---- CONTENT ***--------------------->

  drawing_fsd(&sbf, state, tsize);

  //<---- Bottom borrder ***-------------->

  render_border_trm(line_style, sizeof(line_style), "__BOTTOM_BORDER_", tsize,
                    tstyle);
  buf_append(&sbf, "%s\n", line_style);

  //<---- Footer with navigation hints ***--------->
  if (state->dlist.err_msg[0] != '\0') {
    buf_append(&sbf, " \033[1;31m%s\033[0m", state->dlist.err_msg);
  } else if (tsize.rows < 15 || tsize.cols < 72) {
    buf_append(&sbf, " \033[1;31m [q] Выход\033[0m");
  } else {
    buf_append(&sbf, " \033[90m\033[7;36m[⬅ ⬆ ⬇ ➡] ɴᴀᴠɪɢᴀᴛɪᴏɴ | [ENTER] ᴏᴘᴇɴ | "
                     "[BACKSPACE] ʙᴀᴄᴋ | [q] ᴇxɪᴛ \033[0m");
  }


//<---- Delete everything below the cursor and unfreeze the frame output --->
buf_append(&sbf, "\033[J\033[?2026l");

//<---- FINALY RENDER ***-------------->
write(STDOUT_FILENO, screen_buffer, (size_t)(sbf.ptr - screen_buffer));
memfree(screen_buffer);
}
