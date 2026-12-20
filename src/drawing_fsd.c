#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L

#include "file_nav.h"
#include "t_layout.h"

//<--- DRAWING CONTENT-------------------->
void drawing_fsd(ScreenBuf *sbf, FilesNavState *state, TrmSize tsize) {
  int content_width = tsize.rows - 4;
  state->visible_rows = (tsize.rows > 0) ? (tsize.rows - 4) : 1;
  if (content_width < 1) {
    content_width = 1;
  }
  TrmStyle tstyle = {0};
  char content[4096];

  for (int i = 0; i < state->visible_rows; i++) {
    int entry_idx = state->scroll_offset + i;
    if (entry_idx < state->dlist.total_items) {

      tstyle.is_current = (entry_idx == state->dlist.cursor) ? 1 : 0;
      if (tstyle.is_current) {
        tstyle.fg_color = 96;
      } else {
        tstyle.fg_color = state->dlist.entries[entry_idx].is_bool_dir ? 94 : 93;
      }

      render_border_trm(content, sizeof(content),
                        state->dlist.entries[entry_idx].name, tsize, tstyle);
    } else {
      tstyle.is_current = 0;
      tstyle.fg_color = 0;
      render_border_trm(content, sizeof(content), "", tsize, tstyle);
    }
    buf_append(sbf, "%s\033[K\n", content);
  }
}
