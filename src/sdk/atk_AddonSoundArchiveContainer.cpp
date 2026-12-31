// nn::atk::detail::AddonSoundArchiveContainer: one added sound archive with its name. The names follow the public library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchiveManager.h"
namespace nn { namespace atk { namespace detail {
namespace {
inline int Strnlen(const char* s, int count) { int length = 0; while (count-- > 0 && *s != '\0') { s++; length++; } return length; }
inline int Strncmp(const char* a, const char* b, int count) { if (count <= 0) { return 0; } char c, d; do { c = *a++; d = *b++; } while (c != '\0' && c == d && --count > 0); return c - d; }
}
// 0x10e75c0 _ZNK2nn3atk6detail26AddonSoundArchiveContainer10IsSameNameEPKc
bool AddonSoundArchiveContainer::IsSameName(const char* other) const { if (Strnlen(other, NameLength) == NameLength) { return false; } return Strncmp(other, name, NameLength) == 0; }
} } }
