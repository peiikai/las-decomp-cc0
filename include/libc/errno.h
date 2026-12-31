#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
int* __errno_location(void);
#define errno (*__errno_location())
#define EPERM 1
#define EINTR 4
#define ERANGE 34
#define EDOM 33
#define EDEADLK 35
#define EILSEQ 84
#ifdef __cplusplus
}
#endif
