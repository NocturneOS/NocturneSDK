#include <errno.h>
#include <stddef.h>
#include <stdlib.h>

#define CXA_ATEXIT_MAX 128

typedef struct {
  void (*func)(void *);
  void (*func_void)(void);
  void *arg;
  void *dso_handle;
} atexit_entry;

static atexit_entry entries[CXA_ATEXIT_MAX];
static size_t entries_count;

extern void *__dso_handle __attribute__((weak));

static int register_exit_handler(void (*func)(void *), void (*func_void)(void),
                                 void *arg, void *dso_handle) {
  if (entries_count >= CXA_ATEXIT_MAX) {
    errno = ENOMEM;
    return -1;
  }

  atexit_entry *entry = &entries[entries_count++];

  entry->func = func;
  entry->func_void = func_void;
  entry->arg = arg;
  entry->dso_handle = dso_handle;

  return 0;
}

int __cxa_atexit(void (*func)(void *), void *arg, void *dso_handle) {
  if (func == NULL) {
    return -1;
  }

  return register_exit_handler(func, NULL, arg, dso_handle);
}

int atexit(void (*func)(void)) {
  if (func == NULL) {
    errno = EINVAL;
    return -1;
  }

  return register_exit_handler(NULL, func, NULL, (void *)&__dso_handle);
}

void __cxa_finalize(void *dso_handle) {
  size_t count = entries_count;

  for (size_t i = count; i > 0; i--) {
    atexit_entry *entry = &entries[i - 1];

    if (entry->func == NULL && entry->func_void == NULL) {
      continue;
    }

    if (dso_handle != NULL && entry->dso_handle != NULL &&
        entry->dso_handle != dso_handle) {
      continue;
    }

    void (*func)(void *) = entry->func;
    void (*func_void)(void) = entry->func_void;
    void *arg = entry->arg;

    entry->func = NULL;
    entry->func_void = NULL;

    if (func != NULL) {
      func(arg);
    } else {
      func_void();
    }
  }

  if (dso_handle == NULL) {
    entries_count = 0;
  }
}
