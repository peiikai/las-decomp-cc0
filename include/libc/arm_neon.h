#pragma once
// The compiler's own header. The build of the game does not search its folder; the older compilers of PhysX find theirs themselves.
#if __clang_major__ == 7
#include "../../toolchains/7.0.0/lib/clang/7.0.0/include/arm_neon.h"
#else
#include_next <arm_neon.h>
#endif
