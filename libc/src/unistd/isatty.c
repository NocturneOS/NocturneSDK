#include <errno.h>
#include <unistd.h>

int isatty(int fd) {
  (void)fd;

  errno = ENOSYS;
  return 0;
}
