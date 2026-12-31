// build: lto format_number.cpp
// Parts of a text: without the spaces around it, and searching from the end. Names are guesses.
#include "lib/format.h"
#include "lib/text_part.h"
#include <cctype>

__attribute__((noinline)) TextPart trimStart(const TextPart& text) noexcept {
    const char* start = text.mText;
    if (!start) return TextPart(nullptr, 0);
    const char* at = start;
    for (const char* end = start + text.mLength; at < end && isspace((unsigned char)*at); at++) {}
    return text.part(at - start);
}

__attribute__((noinline)) TextPart trimEnd(const TextPart& text) noexcept {
    const char* start = text.mText;
    if (!start) return TextPart(nullptr, 0);
    const char* at = start + text.mLength - 1;
    while (at >= start && isspace((unsigned char)*at)) at--;
    return text.part(0, at + 1 - start);
}

__attribute__((noinline)) TextPart trim(const TextPart& text) { return trimEnd(trimStart(text)); }

__attribute__((noinline)) size_t TextPart::findLast(const TextPart& text) const noexcept {
    if (!text.mText) throw std::domain_error("null 参照です.");
    if (text.mLength == 0 || text.mLength > mLength || !mText) return size_t(-1);
    size_t i = mLength - text.mLength + 1;
    while (i-- > 0) {
        const char *a = mText + i, *b = text.mText, *end = b + text.mLength;
        do {
            if (b >= end) return i;
        } while (*a++ == *b++);
    }
    return size_t(-1);
}

// Some users.
__attribute__((used)) TextPart trimBoth(const TextPart& a, const TextPart& b) { return trim(a).mLength ? trim(b) : a; }
__attribute__((used)) size_t findAny(const TextPart& a, const TextPart& b, const TextPart& c) { return a.findLast(b) + a.findLast(c); }
// family 0x0025540 _Z9trimStartRK8TextPart
// family 0x0025420 _Z4trimRK8TextPart
// family 0x00255d0 _Z7trimEndRK8TextPart
// OPEN (how the start of the search is computed): 0x0025460 _ZNK8TextPart8findLastERKS_
