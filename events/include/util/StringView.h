#pragma once
#include <stddef.h>
#include <string.h>
#include <stdexcept>
#include "util/Messages.h"

namespace ore {

// Pointer + length string used by the event-flow library.
struct StringView {
    StringView() : mData(nullptr), mLength(0) {}
    constexpr StringView(const StringView& s) : mData(s.mData), mLength(s.mLength) {}
    constexpr StringView(const char* data, size_t length) : mData(data), mLength(length) {}
    // Without a text the length is 0.
    enum Checked { cChecked };
    StringView(const char* data, size_t length, Checked) : mData(data), mLength(data ? length : 0) {}
    constexpr StringView(const char* s) : mData(s), mLength(s != nullptr ? __builtin_strlen(s) : 0) {}

    // The whole text of a std::string.
    template <class String, class = decltype(static_cast<const String*>(nullptr)->c_str())>
    StringView(const String& s) : mData(s.data()), mLength(s.size()) {}

    const char* data() const { return mData; }
    size_t size() const { return mLength; }
    bool empty() const { return mLength == 0; }

    const char* mData;
    size_t mLength;
};

inline bool operator==(const StringView& a, const StringView& b) {
    if (b.empty() && a.empty()) return true;
    if (a.data() == nullptr || b.data() == nullptr) return a.data() == nullptr && b.data() == nullptr;
    if (a.size() != b.size()) return false;
    const char* p = a.data();
    const char* q = b.data();
    const char* end = q + b.size();
    while (q < end) {
        if (*p++ != *q++) return false;
    }
    return true;
}

// The comparison of the hash maps: like ==, but without the test for two empty texts.
inline bool isSameKey(const StringView& a, const StringView& b) {
    if (b.data() == nullptr || a.data() == nullptr) return b.data() == nullptr && a.data() == nullptr;
    if (a.size() != b.size()) return false;
    const char* p = a.data();
    const char* q = b.data();
    const char* end = q + b.size();
    while (q < end) {
        if (*p++ != *q++) return false;
    }
    return true;
}

// Copies as much of the text as fits into a buffer and ends it with a zero.
inline void copyString(const StringView& s, char* buffer, size_t size) {
    if (buffer == nullptr) throw std::invalid_argument(cInvalidBuffer);
    if (s.data() == nullptr) throw std::domain_error(cNullReference);
    size_t length = s.size() <= size - 1 ? s.size() : size - 1;
    if (length != 0) memcpy(buffer, s.data(), length);
    buffer[length] = 0;
}

// FNV-1a, 64 bits.
inline size_t hashFnv1a(const StringView& s) {
    size_t hash = 0xcbf29ce484222325;
    for (size_t i = 0; i < s.size(); ++i) hash = (hash ^ static_cast<unsigned char>(s.data()[i])) * 0x100000001b3;
    return hash;
}

// For maps with a text as the key.
struct StringViewHash {
    size_t operator()(const StringView& s) const noexcept { return hashFnv1a(s); }
};
struct StringViewEqual {
    bool operator()(const StringView& a, const StringView& b) const noexcept { return isSameKey(a, b); }
};

}  // namespace ore
