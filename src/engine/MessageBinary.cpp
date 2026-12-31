// build: lto
// The blocks of a message file.
#include "engine/MessageFile.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

inline void* allocateMessage(size_t size) { return sMessageHeap->allocate(size); }

// 0x10a9d60 _ZN6engine13MessageBinary10readBlocksEv
USED void MessageBinary::readBlocks() {
    const MessageHeader* header = reinterpret_cast<const MessageHeader*>(mFile);
    mEncoding = header->mEncoding;
    mBlockCount = header->mBlockCount;
    if (mBlockCount) {
        size_t size = mBlockCount * sizeof(MessageBlock);
        mBlocks = static_cast<MessageBlock*>(allocateMessage(size));
    } else {
        mBlocks = nullptr;
    }
    mFileSize = reinterpret_cast<const MessageHeader*>(mFile)->mFileSize;
    size_t start = sizeof(MessageHeader) + 10;      // each block starts with 16 bytes: name, size, kind
    for (int i = 0; i < mBlockCount; ++i) {
        MessageBlock& block = mBlocks[i];
        block.mData = mFile + start + 0x10;
        block.mName[0] = mFile[start];
        size_t at = start + 1;
        block.mName[1] = mFile[at++];
        block.mName[2] = mFile[at++];
        block.mName[3] = mFile[at];
        block.mSize = *reinterpret_cast<const uint32_t*>(mFile + at + 1);
        block.mKind = *reinterpret_cast<const uint16_t*>(mFile + at + 5);
        start = (start + 0x10 + block.mSize + 15) & ~size_t(15);
    }
}

int MessageBinary::findBlock(const char* name) const {
    for (int i = 0; i < mBlockCount; ++i) {
        const MessageBlock& block = mBlocks[i];
        if (block.mName[0] == name[0] && block.mName[1] == name[1] && block.mName[2] == name[2] && block.mName[3] == name[3]) return i;
    }
    return -1;
}

const char* MessageTextBinary::getText(int index) const {
    if (mTexts == -1) return nullptr;
    const uint32_t* table = reinterpret_cast<const uint32_t*>(getData(mTexts));         // the count, then the places
    if (int(table[0]) <= index) return nullptr;
    return reinterpret_cast<const char*>(table) + table[int(unsigned(index) + 1)];
}
static const int sTerminator[3] = {-1, -2, -4};     // the zero at the end, by encoding
int MessageTextBinary::getTextSize(int index) const {
    if (mTexts == -1) return -1;
    const uint32_t* table = reinterpret_cast<const uint32_t*>(getData(mTexts));
    if (int(table[0]) <= index) return -1;
    if (size_t(mEncoding) > 2) return -1;
    const uint32_t* end = int(table[0]) > int(unsigned(index) + 1) ? &table[int(unsigned(index) + 2)] : &mBlocks[mTexts].mSize;
    int zero = sTerminator[mEncoding];
    int last = *end;
    int first = table[int(unsigned(index) + 1)];
    return last + zero - first;
}

MessageStyleRef::MessageStyleRef(const std::shared_ptr<MessageProject>& project, int index) : mProject(project), mIndex(index) {
    if (!mProject) mIndex = -1;
    else if (index < 0 || mProject->mFile->getStyleCount() <= index) mIndex = -1;
}


bool copyLabel(const MessageBlock* blocks, int block, int index, char* to) {
    const unsigned char* data = reinterpret_cast<const unsigned char*>(blocks[block].mData);
    uint32_t place = 4 + 8 * *reinterpret_cast<const uint32_t*>(data);      // behind the table of the hash values
    while (place < blocks[block].mSize) {
        size_t length = data[place];
        if (*reinterpret_cast<const int*>(data + (place + length + 1)) == index) {
            const unsigned char* from = data + (place + 1);
            for (int i = 0; i < int(length); ++i) to[i] = from[i];
            to[length] = 0;
            return true;
        }
        place = place + uint32_t(length) + 5;
    }
    return false;
}

static size_t getLength(const char* text) {
    size_t length = -1;
    do ++length;
    while (*text++);
    return length;
}
static uint32_t getHash(const char* text, uint32_t count) {
    uint32_t next = 0, hash;
    unsigned char letter;
    do {
        letter = *text++;
        hash = next;
        next = hash * 0x492 + letter;
    } while (letter);
    return hash % count;
}
int MessageTextBinary::findText(const char* label) const {
    if (mLabels == -1) return -1;
    size_t length = getLength(label);
    const char* data = getData(mLabels);
    const uint32_t* table = reinterpret_cast<const uint32_t*>(data);        // the count, then how many labels and where for each hash value
    int bucket = getHash(label, table[0]);
    int list = bucket * 2 + 1;
    uint32_t count = table[list];
    uint32_t place = table[list + 1];
    if (count == 0) return -1;
    for (uint32_t i = 0;;) {
        uint32_t size = static_cast<unsigned char>(data[place]);
        if (int(size) == int(length) && isSame(label, data, place, int(length))) {
            int index = *reinterpret_cast<const int*>(data + (size_t(place) + 1 + size));
            return index < 0 ? -1 : index;
        }
        if (++i >= count) return -1;
        place += size + 5;
    }
    return -1;
}

MessageRef::MessageRef(const std::shared_ptr<MessageTexts>& texts, int index) : mTexts(texts), mIndex(index) {
    if (index < 0 || !mTexts->mFile->hasText(index)) {
        mTexts.reset();
        mIndex = -1;
    }
}

}  // namespace engine
