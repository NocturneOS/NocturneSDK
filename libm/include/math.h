#pragma once

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if FLT_EVAL_METHOD == 0
typedef float float_t;
typedef double double_t;
#elif FLT_EVAL_METHOD == 1
typedef double float_t;
typedef double double_t;
#elif FLT_EVAL_METHOD == 2
typedef long double float_t;
typedef long double double_t;
#else
typedef float float_t;
typedef double double_t;
#endif

#define HUGE_VAL (__builtin_huge_val())
#define HUGE_VALF (__builtin_huge_valf())
#define HUGE_VALL (__builtin_huge_vall())

#define MATH_ERRNO 1
#define MATH_ERREXCEPT 2
#define math_errhandling (MATH_ERRNO | MATH_ERREXCEPT)

#define M_E 2.7182818284590452354         /* e */
#define M_LOG2E 1.4426950408889634074     /* log_2 e */
#define M_LOG10E 0.43429448190325182765   /* log_10 e */
#define M_LN2 0.69314718055994530942      /* log_e 2 */
#define M_LN10 2.30258509299404568402     /* log_e 10 */
#define M_PI 3.14159265358979323846       /* pi */
#define M_PI_2 1.57079632679489661923     /* pi/2 */
#define M_PI_4 0.78539816339744830962     /* pi/4 */
#define M_1_PI 0.31830988618379067154     /* 1/pi */
#define M_2_PI 0.63661977236758134308     /* 2/pi */
#define M_2_SQRTPI 1.12837916709551257390 /* 2/sqrt(pi) */
#define M_SQRT2 1.41421356237309504880    /* sqrt(2) */
#define M_SQRT1_2 0.70710678118654752440  /* 1/sqrt(2) */

#define ABS(a) ((a) >= 0 ? (a) : -(a))

#define MIN(a, b)                                                              \
  ({                                                                           \
    __typeof__(a) _a = (a);                                                    \
    __typeof__(b) _b = (b);                                                    \
    _a < _b ? _a : _b;                                                         \
  })

#define MAX(a, b)                                                              \
  ({                                                                           \
    __typeof__(a) _a = (a);                                                    \
    __typeof__(b) _b = (b);                                                    \
    _a > _b ? _a : _b;                                                         \
  })

#ifndef NAN
#define NAN (__builtin_nanf(""))
#endif
#ifndef INFINITY
#define INFINITY (__builtin_inff())
#endif

union intfloat32 {
  uint32_t i;
  float f;
};

union intfloat64 {
  uint64_t i;
  double f;
};

static inline float int2float(uint32_t i) {
  union intfloat32 v;
  v.i = i;
  return v.f;
}

static inline double int2double(uint64_t i) {
  union intfloat64 v;
  v.i = i;
  return v.f;
}

static inline bool is_nan(float value) {
  union intfloat32 value_union;
  value_union.f = value;

  int exponent = (value_union.i >> 23) & 0xFF;
  int fraction = value_union.i & 0x7FFFFF;

  return exponent == 0xFF && fraction != 0;
}

static inline bool is_inf(float value) {
  union intfloat32 value_union;
  value_union.f = value;

  unsigned int exponent = (value_union.i >> 23) & 0xFF;
  unsigned int fraction = value_union.i & 0x7FFFFF;

  return (exponent == 0xFF) && (fraction == 0);
}

static inline double floor(double x) {
  int intPart = (int)x;

  return intPart - (x < 0 && x != intPart);
}

static inline double ceil(double x) {
  int intPart = (int)x;

  return intPart + (x > 0 && x != intPart);
}

static inline float floorf(float x) {
  int intPart = (int)x;

  return (float)(intPart - (x < 0 && x != intPart));
}

static inline float ceilf(float x) {
  int intPart = (int)x;

  return (float)(intPart + (x > 0 && x != intPart));
}

static inline double fabs(double x) { return (x < 0) ? -x : x; }
static inline float fabsf(float x) { return (x < 0) ? -x : x; }

#define FP_NAN 0
#define FP_INFINITE 1
#define FP_ZERO 2
#define FP_SUBNORMAL 3
#define FP_NORMAL 4

static inline int fpclassify(double x) {
    if (is_nan((float)x)) {
        return FP_NAN;
    }
    if (is_inf((float)x)) {
        return FP_INFINITE;
    }
    if (x == 0.0) {
        return FP_ZERO;
    }
    return FP_NORMAL;
}

static inline int fpclassifyf(float x) {
    if (is_nan(x)) {
        return FP_NAN;
    }
    if (is_inf(x)) {
        return FP_INFINITE;
    }
    if (x == 0.0f) {
        return FP_ZERO;
    }
    return FP_NORMAL;
}

#define ASIN_STEPS 6000
#define ATAN_STEPS 6000

size_t fac(size_t x);

double deg2rad(double degrees);
double rad2deg(double radians);

double sin(double x);
double cos(double x);
double tan(double x);

double pow(double base, double exponent);

double trapezoidal_rule(double (*f)(double), double a, double b,
                        unsigned int steps);

double log(double x);
float logf(float x);
double log10(double x);
float log10f(float x);
double log2(double x);
float log2f(float x);
double exp(double x);

double asin(double x);
double acos(double x);
double atan(double x);
double atan2(double y, double x);

float atan2f(float y, float x);

double sinh(double x);
double cosh(double x);
double tanh(double x);

float sinhf(float x);
float coshf(float x);
float tanhf(float x);

double sqrt(double x);
float sqrtf(float x);
double cbrt(double x);
double modf(double value, double *intPart);
float modff(float value, float *intPart);
double frexp(double x, int *exp);
float frexpf(float x, int *exp);
double fmod(double x, double y);
float fmodf(float x, float y);

double copysign(double x, double y);
float copysignf(float x, float y);

double scalbn(double x, int n);
float scalbnf(float x, int n);

double fmax(double x, double y);
float fmaxf(float x, float y);

double fmin(double x, double y);
float fminf(float x, float y);

double ldexp(double x, int exp);
float ldexpf(float x, int exp);

/* Missing C99 double variants. */
double acosh(double x);
double asinh(double x);
double atanh(double x);
double erf(double x);
double erfc(double x);
double exp2(double x);
double expm1(double x);
double fdim(double x, double y);
double fma(double x, double y, double z);
double hypot(double x, double y);
int ilogb(double x);
double lgamma(double x);
long long llrint(double x);
long long llround(double x);
double log1p(double x);
double logb(double x);
long lrint(double x);
long lround(double x);
double nan(const char *tagp);
double nearbyint(double x);
double nextafter(double x, double y);
double nexttoward(double x, long double y);
double remainder(double x, double y);
double remquo(double x, double y, int *quo);
double rint(double x);
double round(double x);
double scalbln(double x, long n);
double tgamma(double x);
double trunc(double x);

/* Single-precision variants. */
float acosf(float x);
float acoshf(float x);
float asinf(float x);
float asinhf(float x);
float atanf(float x);
float atanhf(float x);
float cbrtf(float x);
float cosf(float x);
float erfcf(float x);
float erff(float x);
float exp2f(float x);
float expf(float x);
float expm1f(float x);
float fdimf(float x, float y);
float fmaf(float x, float y, float z);
float hypotf(float x, float y);
int ilogbf(float x);
float lgammaf(float x);
long long llrintf(float x);
long long llroundf(float x);
float log1pf(float x);
float logbf(float x);
long lrintf(float x);
long lroundf(float x);
float nanf(const char *tagp);
float nearbyintf(float x);
float nextafterf(float x, float y);
float nexttowardf(float x, long double y);
float powf(float x, float y);
float remainderf(float x, float y);
float remquof(float x, float y, int *quo);
float rintf(float x);
float roundf(float x);
float scalblnf(float x, long n);
float sinf(float x);
float tanf(float x);
float tgammaf(float x);
float truncf(float x);

/* Long-double variants. */
long double acosl(long double x);
long double acoshl(long double x);
long double asinl(long double x);
long double asinhl(long double x);
long double atanl(long double x);
long double atan2l(long double y, long double x);
long double atanhl(long double x);
long double cbrtl(long double x);
long double ceill(long double x);
long double copysignl(long double x, long double y);
long double cosl(long double x);
long double coshl(long double x);
long double erfl(long double x);
long double erfcl(long double x);
long double expl(long double x);
long double exp2l(long double x);
long double expm1l(long double x);
long double fabsl(long double x);
long double fdiml(long double x, long double y);
long double floorl(long double x);
long double fmal(long double x, long double y, long double z);
long double fmaxl(long double x, long double y);
long double fminl(long double x, long double y);
long double fmodl(long double x, long double y);
long double frexpl(long double x, int *exp);
long double hypotl(long double x, long double y);
int ilogbl(long double x);
long double ldexpl(long double x, int exp);
long double lgammal(long double x);
long long llrintl(long double x);
long long llroundl(long double x);
long double logl(long double x);
long double log10l(long double x);
long double log1pl(long double x);
long double log2l(long double x);
long double logbl(long double x);
long lrintl(long double x);
long lroundl(long double x);
long double modfl(long double x, long double *intPart);
long double nanl(const char *tagp);
long double nearbyintl(long double x);
long double nextafterl(long double x, long double y);
long double nexttowardl(long double x, long double y);
long double powl(long double x, long double y);
long double remainderl(long double x, long double y);
long double remquol(long double x, long double y, int *quo);
long double rintl(long double x);
long double roundl(long double x);
long double scalblnl(long double x, long n);
long double scalbnl(long double x, int n);
long double sinl(long double x);
long double sinhl(long double x);
long double sqrtl(long double x);
long double tanl(long double x);
long double tanhl(long double x);
long double tgammal(long double x);
long double truncl(long double x);

#ifdef __cplusplus
}
#endif
