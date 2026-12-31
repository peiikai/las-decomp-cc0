#pragma once
#include <stddef.h>

namespace ore {

// Pointer + length string used by the event-flow library.
struct StringView {
    StringView() {}  // left uninitialised: used as an output buffer
    template <size_t N>
    constexpr StringView(const char (&s)[N]) : mData(s), mLength(N - 1) {}

    constexpr StringView(const char* data, size_t length) : mData(data), mLength(length) {}

    const char* data() const { return mData; }
    size_t size() const { return mLength; }
    bool empty() const { return mLength == 0; }

    const char* mData;
    size_t mLength;
};

}  // namespace ore
