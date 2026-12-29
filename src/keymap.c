#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <poll.h>
#include <stdio.h>
#include <unistd.h>

#include "keymap.h"



//-----------------------READ_KEYMAP-----------------------------//
int read_keymap(int fd) {
  char symbol;
  ssize_t bytes_read = read(fd, &symbol, 1);

  if (bytes_read == -1 && errno == EINTR) {
    return KEY_NONE;
  }
  if (bytes_read <= 0) {
    return KEY_NONE;
  }

  if (symbol == KEY_ESC) {
    struct pollfd pfd = {
        .fd = fd,
        .events = POLLIN,
        .revents = 0,
    };

    int ready = poll(&pfd, 1, 50);
    if (ready <= 0) {
      return KEY_ESC;
    }

    char seq[2] = {0};
    if (read(fd, &seq[0], 1) != 1) {
      return KEY_ESC;
    }
    if (poll(&pfd, 1, 50) <= 0) {
      return KEY_ESC;
    }
    if (read(fd, &seq[1], 1) != 1) {
      return KEY_ESC;
    }

    if (seq[0] == '[') {
      switch (seq[1]) {
      case 'A':
        return KEY_ARROW_UP;
      case 'B':
        return KEY_ARROW_DOWN;
      case 'C':
        return KEY_ARROW_RIGHT;
      case 'D':
        return KEY_ARROW_LEFT;
      default:
        return KEY_NONE;
      }
    }
    return KEY_NONE;
  }
  return (unsigned char)symbol;
}


