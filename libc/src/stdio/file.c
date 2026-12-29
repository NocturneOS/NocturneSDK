#include "errno.h"
#include "fcntl.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "unistd.h"

#include <assert.h>
#include <sys/stat.h>

static size_t chrmode2intmode(const char *mode) {
  size_t imode = 0;

  char mode_byte;

  while ((mode_byte = *mode++)) {
    switch (mode_byte) {
    case 'r':
      imode |= O_RDONLY;
      break;
    case 'w':
      imode |= O_WRONLY;
      break;
    case 'a':
      imode |= O_APPEND;
      break;
    }
  }

  return imode;
}

FILE *fopen(const char *filename, const char *mode) {
  assert(mode != NULL);

  FILE *fp = malloc(sizeof(FILE));

  if (fp == NULL) {
    return NULL;
  }

  size_t imode = chrmode2intmode(mode);

  int fd = open(filename, imode);

  if (fd < 0) {
    free(fp);

    return NULL;
  }

  fp->__fd = fd;
  fp->__mode = imode;
  fp->__last_read_end = false;
  fp->__error = false;
  fp->__ungetc = -1;

  return fp;
}

FILE *fdopen(int fd, const char *mode) {
  assert(mode != NULL);

  FILE *fp = malloc(sizeof(FILE));

  if (fp == NULL) {
    return NULL;
  }

  fp->__fd = fd;
  fp->__mode = chrmode2intmode(mode);
  fp->__last_read_end = false;
  fp->__error = false;
  fp->__ungetc = -1;

  return fp;
}

void fclose(FILE *stream) {
  assert(stream != NULL);

  close(stream->__fd);

  free(stream);
}

long unsigned int fread(void *buffer, long unsigned int size,
                        long unsigned int count, FILE *stream) {
  if (size == 0 || count == 0) {
    return 0;
  }

  size_t total = size * count;
  unsigned char *dest = buffer;
  size_t done = 0;

  if (stream->__ungetc != -1) {
    dest[done++] = (unsigned char)stream->__ungetc;
    stream->__ungetc = -1;
  }

  int rd_count = read(stream->__fd, dest + done, total - done);

  if (rd_count <= 0) {
    if (done == 0) {
      stream->__last_read_end = true;
    }

    return done;
  }

  return done + (size_t)rd_count;
}

long unsigned int fwrite(const void *buffer, long unsigned int size,
                         long unsigned int count, FILE *stream) {
  int wr_count = write(stream->__fd, buffer, size * count);

  if (wr_count <= 0) {
    stream->__error = true;
  }

  return wr_count;
}

int fseek(FILE *stream, long offset, int origin) {
  int result = seek(stream->__fd, offset, origin);

  if (result >= 0) {
    stream->__last_read_end = false;
    stream->__ungetc = -1;
  }

  return result;
}

long int ftell(FILE *stream) { return tell(stream->__fd); }

int feof(FILE *stream) { return (int)stream->__last_read_end; }

int fputs(const char *__restrict str, FILE *__restrict stream) {
  size_t len = strlen(str);

  return fwrite(str, 1, len, stream);
}

char *fgets(char *__restrict str, int count, FILE *__restrict stream) {
  int i = 0;

  if (str == NULL || stream == NULL || count <= 0) {
    return NULL;
  }

  // Read at most count - 1 characters, stopping after a newline.
  while (i < count - 1) {
    unsigned char ch;

    if (fread(&ch, 1, 1, stream) != 1) {
      break;
    }

    str[i++] = (char)ch;

    if (ch == '\n') {
      break;
    }
  }

  // Nothing read and a read was attempted: either EOF or a read error.
  if (i == 0 && count > 1) {
    return NULL;
  }

  str[i] = '\0';

  return str;
}

int fflush(FILE *stream) {
  if (stream == NULL) {
    return 0;
  }

  return flush(stream->__fd);
}

int fstat(int fd, struct stat *buf) {
  fprintf(stderr, "fstat() is unimplemented (fd=%d; buf=%p)\n", fd, buf);

  abort();
}

int fputc(int c, FILE *stream) {
  unsigned char ch = (unsigned char)c;
  ssize_t wr_count = write(stream->__fd, &ch, 1);

  if (wr_count != 1) {
    stream->__error = true;
    return EOF;
  }

  return (int)ch;
}

int fgetc(FILE *stream) {
  if (stream->__ungetc != -1) {
    int c = stream->__ungetc;
    stream->__ungetc = -1;
    return c;
  }

  unsigned char ch;

  ssize_t rd_count = read(stream->__fd, &ch, 1);

  if (rd_count != 1) {
    if (rd_count == 0) {
      stream->__last_read_end = true;
    }
    return EOF;
  }

  return (int)ch;
}

static void __fprint(char character, void *arg) {
  FILE *stream = arg;

  fwrite(&character, 1, 1, stream);
}

int fprintf(FILE *stream, const char *text, ...) {
  va_list args;
  va_start(args, text);

  int result = vfctprintf(__fprint, stream, text, args);

  va_end(args);

  return result;
}

int ferror(FILE *stream) { return (int)stream->__error; }

int fgetpos(FILE *stream, fpos_t *pos) {
  if (pos == NULL) {
    errno = EINVAL;
    return -1;
  }

  *pos = (fpos_t)ftell(stream);

  return 0;
}

int fsetpos(FILE *stream, const fpos_t *pos) {
  if (pos == NULL) {
    errno = EINVAL;
    return -1;
  }

  return fseek(stream, (long)*pos, SEEK_SET) < 0 ? -1 : 0;
}

FILE *freopen(const char *filename, const char *mode, FILE *stream) {
  if (stream == NULL) {
    errno = EINVAL;
    return NULL;
  }

  close(stream->__fd);

  FILE *fp = fopen(filename, mode);

  if (fp == NULL) {
    stream->__fd = -1;
    return NULL;
  }

  *stream = *fp;
  free(fp);

  return stream;
}

int fileno(FILE *stream) {
  if (stream == NULL) {
    errno = EBADF;
    return -1;
  }

  return stream->__fd;
}