#pragma once
// Text with a fixed capacity, stored in place. Names are ours.
#include <string.h>
#include <stdexcept>
#include "lib/text_part.h"

namespace engine {

template <size_t N>
struct FixedString {
    FixedString() : mText(), mLength(0) {}
    FixedString(const char* text) : mText(), mLength(0) { assign(text); }

    FixedString(const TextPart& text) : mText(), mLength(0) { assign(text.mText, text.mLength); }
    bool operator==(const FixedString& other) const {
        if (mLength != other.mLength) return false;
        const char* a = mText;
        const char* b = other.mText;
        while (b < other.mText + other.mLength) if (*a++ != *b++) return false;
        return true;
    }

    void assign(const char* text, size_t count) {
        size_t length = text ? count : 0;
        if (length >= N) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, text, length);
        mText[mLength] = '\0';
    }
    void assign(const char* text) {
        size_t length = 0;
        if (text) {
            length = strlen(text);
            if (length >= N) throw std::length_error("Length error.");
        }
        mLength = length;
        if (length) memcpy(mText, text, length);
        mText[mLength] = '\0';
    }
    void assign(const TextPart& text) {                             // no test for null here
        size_t length = text.mLength;
        if (length >= N) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, text.mText, length);
        mText[mLength] = '\0';
    }

    char mText[N];
    size_t mLength;
};

}  // namespace engine
