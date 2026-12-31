// Stand-in: the Switch platform headers are not in the public PhysX source.
// Guess: the same as the Unix ones, except isFinite, which the game calls out to nn::cstd for.
#pragma once
#undef PX_PS4
#define PX_PS4 1
#define isFinite isFiniteUnix
#include "foundation/unix/PxUnixIntrinsics.h"
#undef isFinite
#undef PX_PS4
#define PX_PS4 0

namespace nn { namespace cstd {
bool IsNan(float value) throw();
bool IsNan(double value) throw();
bool IsInf(float value) throw();
bool IsInf(double value) throw();
} }

namespace physx { namespace intrinsics {
PX_FORCE_INLINE bool isFinite(float a) { return !(nn::cstd::IsNan(a) || nn::cstd::IsInf(a)); }
PX_FORCE_INLINE bool isFinite(double a) { return !(nn::cstd::IsNan(a) || nn::cstd::IsInf(a)); }
} }
