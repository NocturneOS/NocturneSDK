#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  int quot;
  int rem;
} div_t;

typedef struct {
  long quot;
  long rem;
} ldiv_t;

typedef struct {
  long long quot;
  long long rem;
} lldiv_t;

long strtol(const char *str, char **endptr, int base);
unsigned long strtoul(const char *str, char **endptr, int base);
long long strtoll(const char *str, char **endptr, int base);
unsigned long long strtoull(const char *str, char **endptr, int base);
double strtod(const char *str, char **endptr);
float strtof(const char *str, char **endptr);
long double strtold(const char *str, char **endptr);

int rand(void);
void srand(unsigned int seed);

div_t div(int numer, int denom);
ldiv_t ldiv(long numer, long denom);
lldiv_t lldiv(long long numer, long long denom);

int atexit(void (*func)(void));
int at_quick_exit(void (*func)(void));
__attribute__((noreturn)) void quick_exit(int status);
__attribute__((noreturn)) void _Exit(int status);

char *getenv(const char *name);
int system(const char *command);
int mblen(const char *s, size_t n);

void *aligned_alloc(size_t alignment, size_t size);

void *bsearch(const void *key, const void *base, size_t nmemb, size_t size,
              int (*compar)(const void *, const void *));
void qsort(void *base, size_t nmemb, size_t size,
           int (*compar)(const void *, const void *));

int atoi(const char *s);
long atol(const char *s);
long long atoll(const char *s);
double atof(const char *s);
int abs(int j);
long labs(long j);
long long llabs(long long j);

__attribute__((noreturn)) void exit(int status);
__attribute__((noreturn)) void abort();

char *getcwd(char *cwd, int size);

void free(void *ptr);

__attribute__((alloc_size(1), malloc(free))) void *malloc(size_t size);
__attribute__((alloc_size(1, 2), malloc(free))) void *calloc(size_t count, size_t nmemb);
void *realloc(void *ptr, size_t new_size);

#ifdef __cplusplus
}
#endif
