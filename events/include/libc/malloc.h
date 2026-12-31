#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#define alloca(x) __builtin_alloca(x)
#ifdef __cplusplus
extern "C" void* memalign(size_t, size_t);
#endif
