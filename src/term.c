#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <termios.h>
#include <unistd.h>
#include <string.h>

#define WRITE_S(fd, str) write((fd), (str), (strlen(str)))
#define ENTER_ALT_SCREEN "\033[?1049h\033[?25l"
#define EXIT_ALT_SCREEN "\033[2J\033[H\033[?1049l\033[?25h"

struct termios termios_p = {0};
void enable_raw_mode_trm(void) {
    tcgetattr(STDIN_FILENO, &termios_p);
    struct termios raw = termios_p;
    raw.c_lflag &= ~(tcflag_t)(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    WRITE_S(STDOUT_FILENO, ENTER_ALT_SCREEN);
}

//     Очистка терминала.

void disable_raw_mode_trm(void) {
    WRITE_S(STDOUT_FILENO, EXIT_ALT_SCREEN);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &termios_p);
}
