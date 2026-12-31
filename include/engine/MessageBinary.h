#pragma once
// Reads the files of Nintendo's message tool: .msbt (texts), .msbf (order of the texts) and .msbp (project: colours, styles, tags).
// A file is a list of blocks, each with a name of four letters. Written from the game's code, no public source. All names are ours,
// except for the names of the blocks.
#include <stddef.h>
#include <stdint.h>

namespace engine {

struct MessageHeap {                    // instance 0x1ccf5c0, given by the game at start
    virtual ~MessageHeap();
    virtual void* allocate(size_t size);
    virtual void free(void* p);
};

struct __attribute__((packed)) MessageHeader {      // start of a file
    char mMagic[8];
    uint16_t mByteOrder;
    char _a[2];
    uint8_t mEncoding;                  // 0 UTF-8, 1 UTF-16, 2 UTF-32
    uint8_t mVersion;
    uint16_t mBlockCount;
    char _10[2];
    uint32_t mFileSize;
};

struct MessageBlock {                   // size 0x18
    const char* mData;
    char mName[4];
    uint32_t mSize;
    uint16_t mKind;
};

struct MessageBinary {                  // size 0x20
    const char* mFile;
    size_t mFileSize;
    int8_t mEncoding;
    uint16_t mBlockCount;
    MessageBlock* mBlocks;

    void readBlocks();
    int findBlock(const char* name) const;
};

struct MessageColor { uint8_t r, g, b, a; };

// The blocks of a project. Numbers from a block are places in the data of the block that they lead to.
struct MessagePlaces {                  // a table of 32 bit places that starts with its length
    const char* get(int index) const { return reinterpret_cast<const char*>(this) + mPlaces[index]; }
    uint16_t mCount;
    uint32_t mPlaces[1];
};
struct MessageTagGroup {                // TGG2
    uint16_t mId, mCount, mTags[1];     // the name follows
};
struct MessageTag { uint16_t mCount, mParams[1]; };                 // TAG2, the name follows
struct MessageTagParam { uint8_t mType; uint16_t mCount; };         // TGP2: 9 = one of several names
struct MessageStyle { int mWidth, mLines, mFont, mColor; };         // SYL3
struct MessageStyles { uint32_t mCount; MessageStyle mStyles[1]; };
struct MessageColors { uint32_t mCount; MessageColor mColors[1]; }; // CLR1

struct MessageSources { int mCount; uint32_t mPlaces[1]; };          // CTI1: the names of the .msbt files

struct MessageProjectBinary : MessageBinary {       // .msbp, size 0x50
    int mColorNames;                    // CLB1
    int mColors;                        // CLR1
    int mAttributeNames;                // ALB1
    int mAttributes;                    // ATI2
    int mAttributeLists;                // ALI2
    int mTagGroups;                     // TGG2
    int mTags;                          // TAG2
    int mTagParams;                     // TGP2
    int mTagLists;                      // TGL2
    int mStyles;                        // SYL3
    int mStyleNames;                    // SLB1
    int mSources;                       // CTI1

    static MessageProjectBinary* create(const char* file);
    const char* getData(int block) const { return mBlocks[block].mData; }
    const MessageTagGroup* getTagGroup(unsigned short group) const;
    const MessageTag* getTag(unsigned short group, unsigned short tag) const;
    const MessageTagParam* getTagParam(unsigned short group, unsigned short tag, unsigned short param) const;
    const char* getTagGroupName(unsigned short group) const;
    const char* getTagName(unsigned short group, unsigned short tag) const;
    unsigned short getChoiceCount(unsigned short group, unsigned short tag, unsigned short param) const;
    int getStyleCount() const { return mStyles == -1 ? 0 : reinterpret_cast<const MessageStyles*>(getData(mStyles))->mCount; }
    int getStyleFont(int style) const;
    int getStyleColor(int style) const;
    MessageColor getStyleColorRgb(int style) const;
    MessageColor getColor(int index) const;
    const MessageSources* getSources() const { return reinterpret_cast<const MessageSources*>(getData(mSources)); }
    int getSourceCount() const { return mSources == -1 ? -1 : getSources()->mCount; }
    const char* getSourceName(int index) const {
        if (mSources == -1) return nullptr;
        const MessageSources* sources = getSources();
        return index < sources->mCount ? reinterpret_cast<const char*>(sources) + sources->mPlaces[index] : nullptr;
    }
};

struct MessageTextTable { uint32_t mCount; uint32_t mPlaces[1]; };          // TXT2: places of the texts
struct MessageAttributes { uint32_t mCount, mSize; char mData[1]; };        // ATR1: the same size for each text
struct MessageTextBinary : MessageBinary {          // .msbt, size 0x38
    static MessageTextBinary* create(const char* file);
    const char* getData(int block) const { return mBlocks[block].mData; }
    int getStyle(int text) const;
    const char* getText(int index) const;
    int getTextSize(int index) const;
    int getTextCount() const { return mTexts == -1 ? 0 : reinterpret_cast<const MessageTextTable*>(getData(mTexts))->mCount; }
    bool hasText(int index) const { return mTexts != -1 && int(reinterpret_cast<const MessageTextTable*>(getData(mTexts))->mCount) > index; }
    int findText(const char* label) const;
    int mLabels;                        // LBL1
    int mTexts;                         // TXT2
    int mAttributes;                    // ATR1
    int mUnknown2c;                     // ATO1
    int mStyles;                        // TSY1
};

struct MessageFlowBinary : MessageBinary {          // .msbf, size 0x30
    int mNodes;                         // FLW3
    int mNames;                         // FEN1
    int mReferences;                    // REF1

    static MessageFlowBinary* create(const char* file);
};

// Copies the label with the number `index` of a label block and ends it with a zero.
bool copyLabel(const MessageBlock* blocks, int block, int index, char* to);
bool isSame(const char* label, const char* data, size_t place, int length);
extern MessageHeap* sMessageHeap;       // 0x1ccf5c0

}  // namespace engine
