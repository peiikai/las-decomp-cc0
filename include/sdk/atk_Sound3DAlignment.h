// The vectors of the sound library have to be aligned, and the release build still checks it.
#pragma once
#include "sdk/atk_SoundActor.h"
namespace nn {
namespace diag { namespace detail { [[noreturn]] void AbortImpl(const char* condition, const char* function, const char* file, int line); } }   // 0x1432670
namespace atk { inline void CheckAlignment(const Vector3f* v) { if ((reinterpret_cast<u64>(v) & 15) != 0) { diag::detail::AbortImpl("", "", "", 0); } } }
}
