#pragma once
// An error with a text that is put together from a pattern like "... (colorIndex={0})". Names are ours.
#include <stdexcept>
#include "engine/FixedString.h"
#include "lib/array_stream.h"
#include "lib/format.h"
#include "lib/text_part.h"

namespace engine {

void writePattern(Writer& out, const char* text, size_t length, const int& value);        // 0x85d80

template <class T> __attribute__((noinline)) void formatText(FixedString<512>& out, const TextPart& pattern, const T& value) {        // 0x10af370
    ArrayStream stream(out.mText, sizeof(out.mText));
    Writer writer{&stream};
    writePattern(writer, pattern.mText, pattern.mLength, value);
    out.mLength = stream.mBuffer.size();
}
template <class T> __attribute__((noinline)) std::runtime_error makeError(const TextPart& pattern, const T& value) {                  // 0x10af310
    FixedString<512> text{};
    formatText(text, pattern, value);
    return std::runtime_error(text.mText);
}

}  // namespace engine
