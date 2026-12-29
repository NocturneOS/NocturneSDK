#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int wint_t;

typedef struct {
  int __count;
  union {
    unsigned int __wch;
    char __wchb[4];
  } __value;
} mbstate_t;

#define WEOF ((wint_t)-1)

#define WCHAR_MIN (-2147483647 - 1)
#define WCHAR_MAX 2147483647

#ifdef __cplusplus
}
#endif
