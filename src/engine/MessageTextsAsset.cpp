// build: lto MessageBinary.cpp
// A file of texts (.msbt) as an asset.
#include "engine/MessageFile.h"

#define USED __attribute__((used))

namespace engine {
inline MessageTextBinary* MessageTextBinary::create(const char* file) {
    MessageTextBinary* p = static_cast<MessageTextBinary*>(sMessageHeap->allocate(sizeof(MessageTextBinary)));
    p->mFile = file;
    p->readBlocks();
    p->mLabels = p->findBlock("LBL1");
    p->mTexts = p->findBlock("TXT2");
    p->mAttributes = p->findBlock("ATR1");
    p->mUnknown2c = p->findBlock("ATO1");
    p->mStyles = p->findBlock("TSY1");
    return p;
}
MessageTexts::MessageTexts(const MessageFileData& data) : MessageProjectPart(data), mData(data.mData), mFile(nullptr) {
    mFile = MessageTextBinary::create(mData.mText.mText);
}
MessageTexts::~MessageTexts() {}
// Makes the file (AssetLoader::make; MessageFileData is the first half of the AssetNames).
struct MessageTextsLoader {
    std::shared_ptr<AssetBase> make(const MessageFileData& data) const;
};
// 0x10ab2d0 _ZNK6engine18MessageTextsLoader4makeERKNS_15MessageFileDataE
USED std::shared_ptr<AssetBase> MessageTextsLoader::make(const MessageFileData& data) const { return std::make_shared<MessageTexts>(data); }

MessageFlow::MessageFlow(const MessageFileData& data) : MessageProjectPart(data), mData(data.mData), mFile(nullptr) {
    mFile = MessageFlowBinary::create(mData.mText.mText);
}
MessageFlow::~MessageFlow() {}
USED void makeFlow(MessageFlow* out, const MessageFileData& data) { new (out) MessageFlow(data); }
}  // namespace engine
