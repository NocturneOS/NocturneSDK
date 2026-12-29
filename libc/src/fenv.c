#include <errno.h>
#include <fenv.h>

int fegetround(void) { return FE_TONEAREST; }

int fesetround(int round) {
  if (round != FE_TONEAREST) {
    errno = EINVAL;
    return -1;
  }

  return 0;
}

int feclearexcept(int excepts) {
  (void)excepts;
  return 0;
}

int fetestexcept(int excepts) {
  (void)excepts;
  return 0;
}

int feraiseexcept(int excepts) {
  (void)excepts;
  return 0;
}
