#ifndef T_LAYOUT_H
#define T_LAYOUT_H
#pragma once
#include <unistd.h>

#include "file_nav.h"

typedef struct {
  unsigned short rows;
  unsigned short cols;
} TrmSize;

typedef struct {
  int fg_color;
  int bg_color;
  int padding_left;
  int padding_right;
  int border_style;
  int is_current;
  int font_style;
} TrmStyle;

typedef struct {
  char *ptr;
  size_t remaining;
} ScreenBuf;

void buf_append(ScreenBuf *sbf, const char *fmt, ...);
void render_border_trm(char *array, size_t array_length, const char *text,
                       TrmSize tsize, TrmStyle tstyle);
void render_ui(FilesNavState *state);

#endif
