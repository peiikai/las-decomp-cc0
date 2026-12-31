// A text of its own for a label that was put together; linked with the files that ask for it.
#include "engine/MessageFile.h"

namespace engine {
// The game's 0xcc13c0, which src/families/actor/shared_deleters.cpp writes with the place of the result as an argument.
__attribute__((noinline)) SharedText makeText(const char* text, size_t length) {
    std::shared_ptr<char> copy(new char[length + 1], std::default_delete<char[]>());
    std::char_traits<char>::copy(copy.get(), text, length);
    copy.get()[length] = 0;
    return SharedText(copy, copy.get(), length);
}

// Compares a label with the one at `place` of a label block, whose first byte is its length.
bool isSame(const char* a, const char* b, size_t place, int length) {
    for (int i = 0; i < length; ++i)
        if (a[i] != b[place + 1 + i]) return false;
    return true;
}
}  // namespace engine
