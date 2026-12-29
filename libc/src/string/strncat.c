#include <string.h>

char *strncat(char *dest, const char *src, size_t n) {
  char *d = dest + strlen(dest);

  while (n > 0 && *src != '\0') {
    *d++ = *src++;
    n--;
  }

  *d = '\0';

  return dest;
}
