#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L

#include "fsd.h"
#include "t_layout.h"

//<--- DRAWING CONTENT-------------------->
void drawing_fsd(ScreenBuf *sbf, const Directory *dlist, int selected_index,
                 TrmSize tsize) {
  int content_width = tsize.rows - 4;
  if (content_width < 1) {
    content_width = 1;
  }
  TrmStyle tstyle = {0};
  char content[4096];

  for (int i = 0; i < content_width; i++) {
    if (i < dlist->total_items) {
      tstyle.is_current = (i == selected_index) ? 1 : 0;
      tstyle.fg_color = dlist->entries[i].is_bool_dir ? 94 : 93;
      render_border_trm(content, sizeof(content), dlist->entries[i].name, tsize,
                        tstyle);
    } else {
      tstyle.is_current = 0;
      tstyle.fg_color = 0;
      render_border_trm(content, sizeof(content), "", tsize, tstyle);
    }
    buf_append(sbf, "%s\033[K\n", content);
  }
}
