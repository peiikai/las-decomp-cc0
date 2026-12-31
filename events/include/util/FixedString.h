#pragma once
#include <stddef.h>
#include <string.h>
#include <stdexcept>
#include "util/StringView.h"

// A text in a buffer of its own. Names are guesses.
template <size_t N>
struct FixedString {
    FixedString() {
        mSize = 0;
        memset(mText, 0, N);
    }
    FixedString(const char* text) : mText(), mSize(0) { assign(text, __builtin_strlen(text)); }
    FixedString(const FixedString& other) noexcept : mText(), mSize(0) { assign(other.mText, other.mSize); }
    void assign(const char* text, size_t size) {
        if (size >= N) throw std::length_error("Length error.");
        mSize = size;
        if (size != 0) memcpy(mText, text, size);
        mText[mSize] = 0;
    }
    void assign(const ore::StringView& text) {
        size_t size = text.size();
        if (size >= N) throw std::length_error("Length error.");
        mSize = size;
        if (size != 0) memcpy(mText, text.data(), size);
        mText[mSize] = 0;
    }
    FixedString& operator=(const ore::StringView& text) {
        assign(text);
        return *this;
    }
    bool empty() const { return mSize == 0; }
    void clear() {
        mText[0] = 0;
        mSize = 0;
    }
    operator ore::StringView() const { return ore::StringView(mText, mSize, ore::StringView::cChecked); }

    char mText[N];
    size_t mSize;
};

