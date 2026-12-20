#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t keep_running = 1;
volatile sig_atomic_t need_resize = 0;

// --------------------------------------

static void handle_exit_signal(int signal) {
  (void)signal;
  keep_running = 0;
}
// --------------------------------------
static void handle_winch_signal(int signal) {
  (void)signal;
  need_resize = 1;
}

void init_signal(void) {
  struct sigaction sa_exit;
  sa_exit.sa_handler = handle_exit_signal;
  sigemptyset(&sa_exit.sa_mask);
  sa_exit.sa_flags = 0;
  sigaction(SIGINT, &sa_exit, NULL);
  sigaction(SIGTERM, &sa_exit, NULL);

  struct sigaction sa_winch;
  sa_winch.sa_handler = handle_winch_signal;
  sigemptyset(&sa_winch.sa_mask);
  sa_winch.sa_flags = 0;
  sigaction(SIGWINCH, &sa_winch, NULL);
}
