// A stream that writes into a fixed buffer and ends the text there. Names are guesses.
#pragma once
#include "actor/std.h"
#pragma GCC visibility pop
#include <istream>
#include <streambuf>
#pragma GCC visibility push(hidden)

struct ArrayBuffer : std::streambuf {
    ArrayBuffer(char* text, size_t size) : mIsOpen(true) {
        char* end = text + size;
        *--end = '\0';
        setp(text, end);
        setg(text, text, end);
    }
    size_t size() const { return pptr() - pbase(); }
    bool mIsOpen;                                       // 0x40
};
struct ArrayStream final : std::iostream {
    ArrayStream(char* text, size_t size) : std::iostream(nullptr), mBuffer(text, size) { init(&mBuffer); }        // 0x23f80
    ~ArrayStream() override { init(nullptr); }          // 0x24090
    ArrayBuffer mBuffer;                                // 0x18
};
