#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "syscall.h"

#define MALLOC_ALIGNMENT 16

typedef struct {
  void *base;
  size_t size;
} alloc_header;

static void *allocate_aligned(size_t alignment, size_t size) {
  if (alignment == 0 || (alignment & (alignment - 1)) != 0) {
    errno = EINVAL;
    return NULL;
  }

  if (alignment < MALLOC_ALIGNMENT) {
    alignment = MALLOC_ALIGNMENT;
  }

  if (size > SIZE_MAX - sizeof(alloc_header) - alignment) {
    errno = ENOMEM;
    return NULL;
  }

  size_t total = size + sizeof(alloc_header) + alignment;
  size_t raw_addr = _syscall1(SYS_MREQUEST, total);

  // Errors are returned in (-4096; 0] range.
  if (raw_addr == 0 || raw_addr >= (size_t)-4095) {
    errno = ENOMEM;
    return NULL;
  }

  size_t aligned_addr =
      (raw_addr + sizeof(alloc_header) + alignment - 1) & ~(alignment - 1);

  alloc_header *header = (alloc_header *)(aligned_addr - sizeof(alloc_header));
  header->base = (void *)raw_addr;
  header->size = size;

  return (void *)aligned_addr;
}

void *malloc(size_t size) { return allocate_aligned(MALLOC_ALIGNMENT, size); }

void *aligned_alloc(size_t alignment, size_t size) {
  return allocate_aligned(alignment, size);
}

void *calloc(size_t nmemb, size_t count) {
  if (nmemb != 0 && count > SIZE_MAX / nmemb) {
    errno = ENOMEM;
    return NULL;
  }

  size_t total = nmemb * count;
  void *buf = allocate_aligned(MALLOC_ALIGNMENT, total);

  if (buf != NULL) {
    memset(buf, 0, total);
  }

  return buf;
}

void free(void *ptr) {
  if (ptr == NULL) {
    return;
  }

  alloc_header *header = ((alloc_header *)ptr) - 1;

  _syscall1(SYS_MFREE, (size_t)header->base);
}

void *realloc(void *ptr, size_t new_size) {
  if (ptr == NULL) {
    return malloc(new_size);
  }

  if (new_size == 0) {
    free(ptr);
    return NULL;
  }

  alloc_header *header = ((alloc_header *)ptr) - 1;
  size_t old_size = header->size;

  void *n = malloc(new_size);

  if (n == NULL) {
    return NULL;
  }

  memcpy(n, ptr, old_size < new_size ? old_size : new_size);

  free(ptr);

  return n;
}
