#ifndef SIG_H
#define SIG_H
#pragma once
#include <signal.h>

extern volatile sig_atomic_t keep_running;
extern volatile sig_atomic_t need_resize;

void init_signal(void);

#endif
