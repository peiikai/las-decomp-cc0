// Reading event/common.evhb. All names are guesses.
#include <cstdint>
#include <stdexcept>

namespace event {

// Data in memory with its size.
struct BinaryReader {
    void require(size_t offset, size_t size) const {
        if (offset + size > mSize) throw std::out_of_range("BinaryReader: データの末尾を超えてアクセスしようとしています。");
    }

    char* mData;   // 0x00
    size_t mSize;  // 0x08
};

// What the file holds: a head and the names of the actors.
struct HierarchyData {
    static constexpr uint32_t cMagic = 0x42485645;  // EVHB
    struct Head {
        uint32_t mMagic;
        uint32_t _04;
        uint32_t mCount;  // 0x08
        uint32_t _0c;
    };
    struct Entry {
        union {
            uint64_t mOffset;  // in the file
            const char* mName;
        };
        uint32_t mLength;
        uint32_t mParent;
    };

    void resolve(const BinaryReader& reader);  // 0x0824310

    char _00[0x80];
    Head* mHead;  // 0x80
};

// Makes pointers of the offsets.
// 0x0824310 _ZN5event13HierarchyData7resolveERKNS_12BinaryReaderE
void HierarchyData::resolve(const BinaryReader& reader) {
    if (mHead->mMagic == cMagic) return;
    reader.require(sizeof(Head), mHead->mCount * sizeof(Entry));
    Entry* entries = reinterpret_cast<Entry*>(reader.mData + sizeof(Head));
    for (uint32_t i = 0; i < mHead->mCount; ++i) {
        Entry& entry = entries[i];
        reader.require(entry.mOffset, entry.mLength);
        entry.mName = reader.mData + entry.mOffset;
    }
}

}  // namespace event
