#pragma once
#include <stdint.h>
#include <memory>
#include "util/Messages.h"
#include "util/StringView.h"

class EventFlags {
public:
    void set(const ore::StringView& symbol, bool value);  // 0x0dfa7b0
    bool check(const ore::StringView& symbol) const;      // 0x0dfa920

    char _00[0x68];
};

class LevelFlags {
public:
    template <int N>
    explicit LevelFlags(uint8_t (&bits)[N], int count) : mBits(bits), mSize(N), mCount(count) {}
    void set(int index, bool value);  // 0x0104510
    bool check(int index) const noexcept {
        unsigned byte = unsigned(index) >> 3;
        if (int(byte) >= int(mSize)) throw std::out_of_range(cInvalidIndex);
        return ((1 << (index & 7)) & mBits[byte]) != 0;
    }

    std::shared_ptr<void> mOwner;  // 0x00, empty when the bits belong to someone else (guess)
    uint8_t* mBits;                // 0x10
    size_t mSize;                  // 0x18, bytes
    int mCount;                    // 0x20, flags
};
