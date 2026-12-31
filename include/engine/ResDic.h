#ifndef ENGINE_RESDIC_H
#define ENGINE_RESDIC_H
// Dictionary in the SDK's resource files (nn::util::ResDic): a Patricia tree of names. Reconstructed from its inlined copies.
#include <cstdint>
#include <cstring>

namespace nn { namespace util {
struct StringView {
    StringView(const char* text) : mText(text), mLength(text ? std::strlen(text) : 0) {}
    StringView(const char* text, size_t length) : mText(text), mLength(length) {}
    int compare(const StringView& other) const {
        size_t length = other.mLength < mLength ? other.mLength : mLength;
        int result = length ? std::memcmp(mText, other.mText, length) : 0;
        if (result == 0) {
            if (mLength > other.mLength) result = 1;
            else if (mLength < other.mLength) result = -1;
        }
        return result;
    }
    const char* mText;
    size_t mLength;
};
struct ResString {
    StringView get() const { return StringView(mText, mLength); }
    uint16_t mLength;
    char mText[2];
};
class ResDic {
public:
    struct Entry {              // size 0x10
        static size_t getBit(const StringView& key, int position) {
            int i = position >> 3;
            if (size_t(i) < key.mLength) return key.mText[key.mLength - i - 1] >> (position & 7) & 1;
            return 0;
        }
        int mPosition;
        uint16_t mChildren[2];
        const ResString* mKey;
    };
    int find(const StringView& key) const {         // -1: not there
        const Entry* entry = findEntry(key);
        if (entry->mKey->get().compare(key) == 0) return getIndex(entry);
        return -1;
    }
    const Entry* findEntry(const StringView& key) const noexcept;
    int getIndex(const Entry* entry) const noexcept;
    uint8_t mSignature[4];
    int mCount;
    Entry mEntries[2];          // +0x08: the first one is the root
};
}}  // namespace nn::util
#endif
