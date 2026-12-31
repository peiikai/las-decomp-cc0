#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef long time_t; typedef long clock_t; struct timespec { time_t tv_sec; long tv_nsec; };
struct tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; long tm_gmtoff; const char* tm_zone; };
#define CLOCKS_PER_SEC 1000000L
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1
clock_t clock(void); double difftime(time_t, time_t); time_t mktime(struct tm*); time_t time(time_t*); char* asctime(const struct tm*); char* ctime(const time_t*); struct tm* gmtime(const time_t*); struct tm* localtime(const time_t*); size_t strftime(char*, size_t, const char*, const struct tm*);
#ifdef __cplusplus
}
#endif
