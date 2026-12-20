#ifndef KEYMAP_H
#define KEYMAP_H
#pragma once

enum KEY {
  KEY_NONE = 0,
  KEY_ENTER = 10,
  KEY_ESC = 27,
  KEY_SPACE = 32,
  KEY_BACKSPACE = 127,
  KEY_ARROW_UP = 1000,
  KEY_ARROW_DOWN = 1001,
  KEY_ARROW_LEFT = 1002,
  KEY_ARROW_RIGHT = 1003
};

int read_keymap(int fd);

#endif
