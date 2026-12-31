// The view of the engine's text library: its copies go field by field. Names are guesses.
#pragma once
#include <cstring>
#include <stdexcept>

struct TextPart {
    TextPart(const char* text) : mText(text), mLength(text ? strlen(text) : 0) {}
    TextPart(const char* text, size_t length) : mText(text), mLength(length) {}
    TextPart(const TextPart& o) : mText(o.mText), mLength(o.mLength) {}
    TextPart part(size_t from, size_t count = size_t(-1)) const;            // 0x25340
    size_t findLast(const TextPart& text) const noexcept;                   // 0x25460
    TextPart middle(size_t from, size_t count) const;
    const char* mText;
    size_t mLength;
};
