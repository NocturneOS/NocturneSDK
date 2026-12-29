#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void clearerr(FILE *stream) {
  stream->__last_read_end = false;
  stream->__error = false;
}

int getc(FILE *stream) { return fgetc(stream); }

int getchar(void) { return getc(stdin); }

int putc(int c, FILE *stream) { return fputc(c, stream); }

void perror(const char *s) {
  if (s != NULL && *s != '\0') {
    fputs(s, stderr);
    fputs(": ", stderr);
  }

  fputs(strerror(errno), stderr);
  fputc('\n', stderr);
}

int remove(const char *pathname) { return unlink(pathname); }

void rewind(FILE *stream) {
  fseek(stream, 0, SEEK_SET);
  clearerr(stream);
}

int setbuf(FILE *stream, char *buf) {
  if (buf == NULL) {
    return setvbuf(stream, NULL, _IONBF, 0);
  }

  return setvbuf(stream, buf, _IOFBF, BUFSIZ);
}

int setvbuf(FILE *stream, char *buf, int mode, size_t size) {
  (void)stream;
  (void)buf;
  (void)size;

  if (mode != _IOFBF && mode != _IOLBF && mode != _IONBF) {
    errno = EINVAL;
    return -1;
  }

  return 0;
}

int ungetc(int c, FILE *stream) {
  if (c == EOF) {
    return EOF;
  }

  if (stream->__ungetc != -1) {
    return EOF;
  }

  stream->__ungetc = (unsigned char)c;
  stream->__last_read_end = false;

  return (unsigned char)c;
}