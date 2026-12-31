// Functions kept under a name. The names are guesses; offsets are from the game. Include "actor/std.h" first.
#pragma once
#include <string.h>
#include <functional>
#include <stdexcept>
#include <vector>
#include "actor/Factory.h"

// Text with a fixed capacity, made from a name (engine/FixedString.h has the version for plain text).
#define INL inline __attribute__((always_inline))
template <size_t N> struct FixedName {
    FixedName(const Name& name) : mText(), mLength(0) { assign(name.data(), name.size()); }
    INL FixedName(const FixedName& o) noexcept : mText(), mLength(0) { assign(o.mText, o.mLength); }
    INL void assign(const char* text, size_t length) {
        size_t n = text ? length : 0;
        if (n >= N) throw std::length_error("Length error.");
        mLength = n;
        if (n) memcpy(mText, text, n);
        mText[mLength] = '\0';
    }
    const char* c_str() const { return mText; }

    char mText[N];                      // 0x00
    size_t mLength;                     // N
};

template <class Function> struct CallbackList {
    struct Item {                       // 0x80 bytes
        INL Item(std::pair<Name, Function>&& o) : first(o.first), second(std::move(o.second)) {}
        INL Item(Item&& o) noexcept : first(o.first), second(std::move(o.second)) {}
        FixedName<64> first;            // 0x00
        Function second;                // 0x50
    };
    void set(const Name& name, const Function& f);
    std::vector<Item> mItems;           // 0x00
};

INL bool isSame(const Name& a, const char* text) {
    const char *p = a.data(), *q = text;
    if (!p) return !q;
    if (!q) return false;
    if (a.size() != strlen(q)) return false;
    for (const char* end = q + a.size(); q < end;)
        if (*p++ != *q++) return false;
    return true;
}

template <class Function> __attribute__((noinline)) void CallbackList<Function>::set(const Name& name, const Function& f) {
    for (Item& i : mItems)
        if (isSame(name, i.first.c_str())) {
            i.second = f;
            return;
        }
    mItems.push_back(std::make_pair(name, f));
}
