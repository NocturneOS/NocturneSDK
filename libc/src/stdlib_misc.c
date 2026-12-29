#include <errno.h>
#include <stdlib.h>

div_t div(int numer, int denom) {
  div_t result;

  result.quot = numer / denom;
  result.rem = numer % denom;

  return result;
}

ldiv_t ldiv(long numer, long denom) {
  ldiv_t result;

  result.quot = numer / denom;
  result.rem = numer % denom;

  return result;
}

lldiv_t lldiv(long long numer, long long denom) {
  lldiv_t result;

  result.quot = numer / denom;
  result.rem = numer % denom;

  return result;
}

char *getenv(const char *name) {
  (void)name;

  errno = ENOSYS;

  return NULL;
}

int system(const char *command) {
  (void)command;

  errno = ENOSYS;

  return -1;
}

int mblen(const char *s, size_t n) {
  if (s == NULL) {
    return 0;
  }

  if (n == 0) {
    return -1;
  }

  return *s == '\0' ? 0 : 1;
}

int abs(int j) {
    return j < 0 ? -j : j;
}

long labs(long j) {
    return j < 0 ? -j : j;
}

long long llabs(long long j) {
    return j < 0 ? -j : j;
}

long atol(const char *s) {
    return (long)strtol(s, (char **)0, 10);
}

long long atoll(const char *s) {
    return (long long)strtoll(s, (char **)0, 10);
}

double atof(const char *s) {
    return strtod(s, (char **)0);
}
