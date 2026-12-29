#include <stddef.h>
#include <stdint.h>

typedef void (*init_fn)(void);

extern init_fn __preinit_array_start[] __attribute__((weak));
extern init_fn __preinit_array_end[] __attribute__((weak));
extern init_fn __init_array_start[] __attribute__((weak));
extern init_fn __init_array_end[] __attribute__((weak));
extern init_fn __fini_array_start[] __attribute__((weak));
extern init_fn __fini_array_end[] __attribute__((weak));
extern init_fn __libc_ctors_start[] __attribute__((weak));
extern init_fn __libc_ctors_end[] __attribute__((weak));
extern init_fn __libc_dtors_start[] __attribute__((weak));
extern init_fn __libc_dtors_end[] __attribute__((weak));

static int is_sentinel(init_fn fn) {
  uintptr_t value = (uintptr_t)fn;

  return value == 0 || value == (uintptr_t)-1;
}

void __libc_init_array(void) {
  init_fn *p;

  for (p = __preinit_array_start; p < __preinit_array_end; p++) {
    (*p)();
  }

  for (p = __init_array_start; p < __init_array_end; p++) {
    (*p)();
  }

  for (p = __libc_ctors_end; p > __libc_ctors_start;) {
    p--;

    if (!is_sentinel(*p)) {
      (*p)();
    }
  }
}

void __libc_fini_array(void) {
  init_fn *p;

  for (p = __fini_array_end; p > __fini_array_start;) {
    p--;

    if (!is_sentinel(*p)) {
      (*p)();
    }
  }

  for (p = __libc_dtors_start; p < __libc_dtors_end; p++) {
    if (!is_sentinel(*p)) {
      (*p)();
    }
  }
}
