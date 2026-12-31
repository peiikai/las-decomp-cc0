#pragma once
// The dictionary of the SDK's resource files (engine/ResDic.h) with types of its own: when actors look up a bone by its name, the
// run counts are others than those of the engine. Names are guesses.
#include <cstdint>
#include <cstring>

namespace per {
struct BoneName {
    BoneName(const char* text) : mText(text), mLength(text ? std::strlen(text) : 0) {}
    BoneName(const char* text, size_t length) : mText(text), mLength(length) {}
    int compare(const BoneName& other) const {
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
struct BoneText {
    BoneName get() const { return BoneName(mText, mLength); }
    uint16_t mLength;
    char mText[2];
};
class BoneDictionary {
public:
    struct Entry {              // size 0x10
        static size_t getBit(const BoneName& key, int position) {
            int i = position >> 3;
            if (size_t(i) < key.mLength) return key.mText[key.mLength - i - 1] >> (position & 7) & 1;
            return 0;
        }
        int mPosition;
        uint16_t mChildren[2];
        const BoneText* mKey;
    };
    int find(const BoneName& key) const {         // -1: not there
        const Entry* entry = findEntry(key);
        if (entry->mKey->get().compare(key) == 0) return getIndex(entry);
        return -1;
    }
    const Entry* findEntry(const BoneName& key) const noexcept;
    int getIndex(const Entry* entry) const noexcept;
    uint8_t mSignature[4];
    int mCount;
    Entry mEntries[2];          // +0x08: the first one is the root
};
}
