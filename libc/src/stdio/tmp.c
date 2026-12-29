#include "errno.h"
#include "stdio.h"

FILE *tmpfile(void) {
  errno = ENOSYS;
  return NULL;
}

char *tmpnam(char *s) {
  (void)s;

  errno = ENOSYS;
  return NULL;
}