// The declarations of <locale.h> that libc++ needs; the values are those of musl, which the console's library is based on.
#pragma once
#include <stddef.h>
#include <wchar.h>
#ifdef __cplusplus
extern "C" {
#endif
#ifndef __DEFINED_locale_t
#define __DEFINED_locale_t
typedef struct __locale_struct* locale_t;
#endif
enum { LC_CTYPE, LC_NUMERIC, LC_TIME, LC_COLLATE, LC_MONETARY, LC_MESSAGES, LC_ALL };
enum { LC_CTYPE_MASK = 1, LC_NUMERIC_MASK = 2, LC_TIME_MASK = 4, LC_COLLATE_MASK = 8, LC_MONETARY_MASK = 16, LC_MESSAGES_MASK = 32, LC_ALL_MASK = 0x7fffffff };
struct lconv;
char* setlocale(int, const char*);
struct lconv* localeconv(void);
locale_t newlocale(int, const char*, locale_t);
void freelocale(locale_t);
locale_t uselocale(locale_t);
locale_t duplocale(locale_t);
int isascii(int);
int isdigit_l(int, locale_t);
int isxdigit_l(int, locale_t);
size_t wcsnrtombs(char*, const wchar_t**, size_t, size_t, mbstate_t*);
size_t mbsnrtowcs(wchar_t*, const char**, size_t, size_t, mbstate_t*);
float strtof_l(const char*, char**, locale_t);
double strtod_l(const char*, char**, locale_t);
long double strtold_l(const char*, char**, locale_t);
int vasprintf(char**, const char*, __builtin_va_list);
#ifdef __cplusplus
}
#endif
