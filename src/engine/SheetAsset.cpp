// build: lto
// A file with a head of its own (number of its kind 3 or 4), kept with the memory it stands in. What it holds is not known yet; names are ours.
#include "engine/MessageFile.h"
#include <stdexcept>

namespace engine {
struct SheetHead {
    uint32_t mVersion;
    int _4;
    uint32_t mEntries;                  // +0x08: from here to a number and what it counts
};
struct SheetFile {                      // size 0x38
    explicit SheetFile(const SharedText& text);
    SharedText mText;
    const SheetHead* mHead;             // +0x20
    const int* mEntries;                // +0x28
    int mCount;                         // +0x30
};
// 0x10af8c0 _ZN6engine9SheetFileC2ERKNS_10SharedTextE
__attribute__((used)) SheetFile::SheetFile(const SharedText& text) : mText(text), mHead(nullptr), mEntries(nullptr), mCount(0) {
    mHead = reinterpret_cast<const SheetHead*>(mText.mText.mText);
    if (mHead->mVersion < 3 || mHead->mVersion > 4) throw std::runtime_error("未サポートのフォーマットです");
    mEntries = reinterpret_cast<const int*>(reinterpret_cast<const char*>(mHead) + mHead->mEntries);
    mCount = *mEntries;
}
}  // namespace engine
