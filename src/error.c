// error.c
#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <unistd.h>

//<--- file.h --->
#include "fsd.h"

//<--- ERROR HANDLING FUNCTION --->
void d_syserr_msg(Directory *dlist, int err) {
  switch (err) {
  case EACCES:
    snprintf(dlist->err_msg, sizeof(dlist->err_msg), "[ Permission denied ]");
    break;
  case ENOENT:
    snprintf(dlist->err_msg, sizeof(dlist->err_msg),
             "[ No such file or directory ]");
    break;
  case ENOTDIR:
    snprintf(dlist->err_msg, sizeof(dlist->err_msg), "[ Not a directory ]");
    break;
  case ENAMETOOLONG:
    snprintf(dlist->err_msg, sizeof(dlist->err_msg), "[ File name too long ]");
    break;
  default:
    snprintf(dlist->err_msg, sizeof(dlist->err_msg), "[ Unknown error ]");
    break;
  }
}
