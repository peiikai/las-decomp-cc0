// The name of a level: a text with a buffer of its own. One of its functions is in another file (inlined at link time). Names are guesses.
#pragma once
#include <stddef.h>
namespace maps {
inline bool isSame(const char* text, const char* from, const char* to) {
    while (from < to) if (*text++ != *from++) return false;
    return true;
}
struct LevelName {
    template <size_t N> bool is(const char (&text)[N]) const { return mLength == N - 1 && isSame(mText, text, text + N - 1); }
    template <size_t N> bool startsWith(const char (&text)[N]) const { return mLength >= N - 1 && isSame(mText, text, text + N - 1); }
    bool equals(const char* text, size_t length) const;
    char mText[0x40]; size_t mLength;
};
}
