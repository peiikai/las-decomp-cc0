#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { unsigned a, b; } mbstate_t; typedef unsigned wint_t; struct tm;
#define WEOF 0xffffffffu
wchar_t* wcschr(const wchar_t*, wchar_t); wchar_t* wcsrchr(const wchar_t*, wchar_t); wchar_t* wcspbrk(const wchar_t*, const wchar_t*); wchar_t* wcsstr(const wchar_t*, const wchar_t*);
int fwprintf(FILE*, const wchar_t*, ...); int fwscanf(FILE*, const wchar_t*, ...); int swprintf(wchar_t*, size_t, const wchar_t*, ...); int vfwprintf(FILE*, const wchar_t*, va_list); int vswprintf(wchar_t*, size_t, const wchar_t*, va_list); int swscanf(const wchar_t*, const wchar_t*, ...); int vfwscanf(FILE*, const wchar_t*, va_list); int vswscanf(const wchar_t*, const wchar_t*, va_list);
wint_t fgetwc(FILE*); wchar_t* fgetws(wchar_t*, int, FILE*); wint_t fputwc(wchar_t, FILE*); int fputws(const wchar_t*, FILE*); int fwide(FILE*, int); wint_t getwc(FILE*); wint_t putwc(wchar_t, FILE*); wint_t ungetwc(wint_t, FILE*);
double wcstod(const wchar_t*, wchar_t**); float wcstof(const wchar_t*, wchar_t**); long double wcstold(const wchar_t*, wchar_t**); long wcstol(const wchar_t*, wchar_t**, int); long long wcstoll(const wchar_t*, wchar_t**, int); unsigned long wcstoul(const wchar_t*, wchar_t**, int); unsigned long long wcstoull(const wchar_t*, wchar_t**, int);
wchar_t* wcscpy(wchar_t*, const wchar_t*); wchar_t* wcsncpy(wchar_t*, const wchar_t*, size_t); wchar_t* wcscat(wchar_t*, const wchar_t*); wchar_t* wcsncat(wchar_t*, const wchar_t*, size_t); int wcscmp(const wchar_t*, const wchar_t*); int wcscoll(const wchar_t*, const wchar_t*); int wcsncmp(const wchar_t*, const wchar_t*, size_t); size_t wcsxfrm(wchar_t*, const wchar_t*, size_t);
size_t wcscspn(const wchar_t*, const wchar_t*); size_t wcsspn(const wchar_t*, const wchar_t*); wchar_t* wcstok(wchar_t*, const wchar_t*, wchar_t**); size_t wcsftime(wchar_t*, size_t, const wchar_t*, const struct tm*); wint_t btowc(int); int wctob(wint_t); int mbsinit(const mbstate_t*); size_t mbrlen(const char*, size_t, mbstate_t*); size_t mbrtowc(wchar_t*, const char*, size_t, mbstate_t*); size_t wcrtomb(char*, wchar_t, mbstate_t*); size_t mbsrtowcs(wchar_t*, const char**, size_t, mbstate_t*); size_t wcsrtombs(char*, const wchar_t**, size_t, mbstate_t*);
wint_t getwchar(void); int vwscanf(const wchar_t*, va_list); int wscanf(const wchar_t*, ...); wint_t putwchar(wchar_t); int vwprintf(const wchar_t*, va_list); int wprintf(const wchar_t*, ...);
size_t wcslen(const wchar_t*); wchar_t* wmemcpy(wchar_t*, const wchar_t*, size_t); wchar_t* wmemmove(wchar_t*, const wchar_t*, size_t); wchar_t* wmemset(wchar_t*, wchar_t, size_t); int wmemcmp(const wchar_t*, const wchar_t*, size_t); wchar_t* wmemchr(const wchar_t*, wchar_t, size_t);
#ifdef __cplusplus
}
#endif
