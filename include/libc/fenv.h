#pragma once
typedef unsigned fenv_t; typedef unsigned fexcept_t;
#define FE_ALL_EXCEPT 31
#define FE_TONEAREST 0
#define FE_DFL_ENV ((const fenv_t*)-1)
#ifdef __cplusplus
extern "C" {
#endif
int feclearexcept(int); int fegetenv(fenv_t*); int fesetenv(const fenv_t*); int fesetround(int); int fegetround(void); int feholdexcept(fenv_t*);
#ifdef __cplusplus
}
#endif
