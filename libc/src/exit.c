#include <errno.h>
#include <stdlib.h>

#include "exit.h"
#include "syscall.h"

#define ATEXIT_MAX_FUNCS 32

static void (*quick_exit_funcs[ATEXIT_MAX_FUNCS])(void);
static unsigned int quick_exit_count;

extern void __cxa_finalize(void *dso_handle);
extern void __libc_fini_array(void);

int at_quick_exit(void (*func)(void)) {
  if (func == NULL || quick_exit_count >= ATEXIT_MAX_FUNCS) {
    errno = ENOMEM;
    return -1;
  }

  quick_exit_funcs[quick_exit_count++] = func;

  return 0;
}

__attribute__((noreturn)) void exit(int status) {
  __cxa_finalize(NULL);
  __libc_fini_array();

  _syscall1(SYS_EXIT, status);

  while (1)
    ;
}

__attribute__((noreturn)) void quick_exit(int status) {
  while (quick_exit_count > 0) {
    quick_exit_funcs[--quick_exit_count]();
  }

  _syscall1(SYS_EXIT, status);

  while (1)
    ;
}

__attribute__((noreturn)) void _Exit(int status) {
  _syscall1(SYS_EXIT, status);

  while (1)
    ;
}
