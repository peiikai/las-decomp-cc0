#pragma once
// The message files as the game sees them: texts and what stands in them, with an owner that keeps the file in memory. Names are ours.
#include <memory>
#include <unordered_map>
#include <vector>
#include "engine/AssetBase.h"
#include "engine/MessageBinary.h"

namespace engine {

struct NameText {                       // a TextPart with counts of its own
    NameText() = default;
    NameText(const char* text) : mText(text), mLength(text ? strlen(text) : 0) {}
    NameText(const char* text, size_t length) : mText(text), mLength(length) {}
    explicit NameText(const TextPart& text) : mText(text.mText), mLength(text.mLength) {}
    const char* mText;
    size_t mLength;
};

// A text that keeps the memory it stands in.
struct SharedText {                     // size 0x20
    SharedText() : mText(nullptr, 0) {}
    SharedText(std::shared_ptr<const char> file, const char* text) : mFile(file), mText(text) {}
    SharedText(std::shared_ptr<const char> file, const char* text, size_t length) : mFile(file), mText(text, length) {}
    SharedText(const SharedText& other) : mFile(other.mFile), mText(reinterpret_cast<const TextPart&>(other.mText)) {}
    SharedText& operator=(const SharedText& other) = default;
    SharedText(SharedText&& other) : SharedText(MovedFile{other.mFile}, other.mText) {
        other.mFile.reset();
        other.mText = NameText();
    }
    void clear() {
        mFile.reset();
        mText = NameText(nullptr, 0);
    }
    struct MovedFile { std::shared_ptr<const char> mFile; };
    SharedText(MovedFile&& file, const NameText& text) : mFile(std::move(file.mFile)), mText(text) {}
    std::shared_ptr<const char> mFile;
    NameText mText;                     // +0x10
};

SharedText makeText(const char* text, size_t length);       // 0xcc13c0: a copy with an owner of its own

// What a loader gives: the names of the file and all of it in memory.
struct MessageFileData : AssetFileNames {
    SharedText mData;                   // +0x40
};
// One of the .msbt files of a project: an AssetHandle, but its pointers have counts of their own.
struct MessagePair {
    std::shared_ptr<class MessagePending> mPending;
    std::shared_ptr<class MessageAsset> mFile;
};
inline bool operator==(const NameText& a, const NameText& b) {
    if (!b.mText || !a.mText) return a.mText == b.mText;
    if (a.mLength != b.mLength) return false;
    const char* p = a.mText;
    for (const char *q = b.mText, *end = b.mText + b.mLength; q < end;) {
        if (*p++ != *q++) return false;
    }
    return true;
}
// The key of a list by name: made from the text only when an entry is made.
struct NameKey : NameText {
    NameKey(const NameText& text) : NameText(text) {}
};
struct MessageTextHash {
    size_t operator()(const NameText& text) const {
        size_t hash = 0xcbf29ce484222325;
        for (size_t i = 0; i < text.mLength; ++i) hash = (hash ^ uint8_t(text.mText[i])) * 0x100000001b3;
        return hash;
    }
};
// .msbp
class MessageProject : public AssetBase {
public:
    explicit MessageProject(const MessageFileData& data);   // 0x10ac850
    virtual ~MessageProject();          // 0x10ad230
    virtual bool isKind(const AssetType& type) const;
    virtual const AssetType& getType() const;
    virtual const AssetId& getLoaderId() const;
    SharedText getSourceName(int index) const {
        const char* name = mFile->getSourceName(index);
        return name ? SharedText(mData.mFile, name) : SharedText();
    }
    SharedText mData;                   // +0x60: the whole file
    MessageProjectBinary* mFile;        // +0x80
    std::vector<MessagePair> mTexts;    // +0x88: the .msbt files that belong to it
    std::unordered_map<NameKey, int, MessageTextHash> mNumbers;    // +0xa0: their numbers by name
};
// A file that belongs to a project.
class MessageProjectPart : public AssetBase {
public:
    explicit MessageProjectPart(const AssetFileNames& names) : AssetBase(names) {}
    __attribute__((noinline)) virtual ~MessageProjectPart() {}      // 0x10aaa70
    std::weak_ptr<MessageProject> mProject;     // +0x60
};
// .msbt
class MessageTexts : public MessageProjectPart {
public:
    explicit MessageTexts(const MessageFileData& data);
    virtual ~MessageTexts();
    virtual bool isKind(const AssetType& type) const;
    virtual const AssetType& getType() const;
    virtual const AssetId& getLoaderId() const;
    SharedText mData;                   // +0x70: the whole file
    MessageTextBinary* mFile;           // +0x90
};

// .msbf
class MessageFlow : public MessageProjectPart {
public:
    explicit MessageFlow(const MessageFileData& data);
    virtual ~MessageFlow();
    virtual bool isKind(const AssetType& type) const;
    virtual const AssetType& getType() const;
    virtual const AssetId& getLoaderId() const;
    SharedText mData;                   // +0x70: the whole file
    MessageFlowBinary* mFile;           // +0x90
};

SharedText getTagGroupName(const MessageProject& project, unsigned short group);
SharedText getTagName(const MessageProject& project, unsigned short group, unsigned short tag);

// A tag of the project by its group and number, 0xffff for none, and one of its parameters.
struct MessageTagRef {                  // size 0x18
    int getParamCount() const;
    std::shared_ptr<MessageProject> mProject;
    unsigned short mGroup, mTag;
};
struct MessageTagParamRef {             // size 0x18
    MessageTagParamRef(const MessageTagRef& tag, unsigned short param);
    std::shared_ptr<MessageProject> mProject;
    unsigned short mGroup, mTag, mParam;
};

MessageTagParamRef makeTagParamRef(const MessageTagRef& tag, unsigned short param);

// One entry of a list in the project, -1 for none.
struct MessageStyleRef {
    MessageStyleRef(const std::shared_ptr<MessageProject>& project, int index);
    std::shared_ptr<MessageProject> mProject;
    int mIndex;
};
struct MessageFontRef {
    MessageFontRef(const std::shared_ptr<MessageProject>& project, int index) : mProject(project), mIndex(index) {
        if (!mProject) mIndex = -1;
        else if (index < 0) mIndex = -1;
    }
    std::shared_ptr<MessageProject> mProject;
    int mIndex;
};
// One text of a file.
struct MessageRef {
    MessageRef(const std::shared_ptr<MessageTexts>& texts, int index);
    std::shared_ptr<MessageTexts> mTexts;
    int mIndex;
};

MessageRef findText(MessageTexts* texts, NameText label);
MessageStyleRef makeStyleRef(MessageProject* project, int index);
MessageStyleRef getStyle(const MessageRef& text);
MessageFontRef getFont(const MessageStyleRef& style);

}  // namespace engine
