#include <stddef.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>

static struct tm tm_buf;

struct tm *gmtime(const time_t *timer) {
  if (!timer) {
    return NULL;
  }
  time_t t = *timer;
  // Simple approximation - just set seconds
  tm_buf.tm_sec = t % 60;
  t /= 60;
  tm_buf.tm_min = t % 60;
  t /= 60;
  tm_buf.tm_hour = t % 24;
  // Very rough defaults for other fields
  tm_buf.tm_mday = 1;
  tm_buf.tm_mon = 0;
  tm_buf.tm_year = 70;
  tm_buf.tm_wday = 0;
  tm_buf.tm_yday = 0;
  tm_buf.tm_isdst = 0;
  return &tm_buf;
}

struct tm *localtime(const time_t *timer) { return gmtime(timer); }

double difftime(time_t time1, time_t time0) {
  return (double)time1 - (double)time0;
}

char *asctime(const struct tm *tm) {
  static const char *days[] = {"Sun", "Mon", "Tue", "Wed",
                               "Thu", "Fri", "Sat"};
  static const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                 "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  static char buffer[26];

  int wday = tm->tm_wday;
  int mon = tm->tm_mon;

  if (wday < 0 || wday > 6) {
    wday = 0;
  }
  if (mon < 0 || mon > 11) {
    mon = 0;
  }

  snprintf(buffer, sizeof(buffer), "%s %s %2d %02d:%02d:%02d %04d\n",
           days[wday], months[mon], tm->tm_mday, tm->tm_hour, tm->tm_min,
           tm->tm_sec, tm->tm_year + 1900);

  return buffer;
}

char *ctime(const time_t *timer) {
  if (timer == NULL) {
    return NULL;
  }

  time_t t = *timer;

  return asctime(localtime(&t));
}

int timespec_get(struct timespec *ts, int base) {
  if (ts == NULL || base != TIME_UTC) {
    return 0;
  }

  struct timeval tv;

  if (gettimeofday(&tv, NULL) < 0) {
    return 0;
  }

  ts->tv_sec = tv.tv_sec;
  ts->tv_nsec = (long int)tv.tv_usec * 1000;

  return base;
}

time_t mktime(struct tm *tm) {
  if (!tm) {
    return (time_t)-1;
  }
  // Very rough calculation
  time_t t = 0;
  t += tm->tm_sec;
  t += tm->tm_min * 60;
  t += tm->tm_hour * 3600;
  t += tm->tm_mday * 86400;
  t += tm->tm_mon * 30 * 86400;
  t += (tm->tm_year - 70) * 365 * 86400;
  return t;
}
