#pragma once
typedef unsigned long size_t;
typedef long ptrdiff_t;
#ifndef __cplusplus
typedef unsigned int wchar_t;
#endif
#ifndef __cplusplus
typedef long double max_align_t;
#endif
#ifdef __cplusplus
typedef decltype(nullptr) nullptr_t;
#endif
#undef NULL
#define NULL __null
#define offsetof(t, m) __builtin_offsetof(t, m)
