// build: lto MessageBinary.cpp MessageLabel.cpp
// The texts of a file (.msbt), found by their label or number.
#include "engine/MessageFile.h"

#define USED __attribute__((used))      // called from other files

void copyString(const char* from, size_t length, char* to, size_t size);      // 0x1aa40

namespace engine {
// OPEN 0x10aa460 _ZN6engine8getLabelEPKNS_12MessageBlockEii: `place + 1` of the copy loop is computed for each half of the loop
__attribute__((noinline)) SharedText getLabel(const MessageBlock* blocks, int block, int index) {
    char name[0x100];
    if (!copyLabel(blocks, block, index, name)) return SharedText();
    SharedText made = makeText(name, strlen(name));
    return SharedText(std::move(made));
}
USED void useLabel(SharedText* out, const MessageBlock* blocks, int block, int index) {
    new (out) SharedText(getLabel(blocks, block, index));
    new (out + 1) SharedText(getLabel(blocks, block, index + 1));
}

int MessageTextBinary::getStyle(int text) const {
    if (mStyles == -1) return -1;
    int style = reinterpret_cast<const int*>(getData(mStyles))[text];
    return style < 0 ? -1 : style;
}

// 0x10af530 _ZN6engine12makeStyleRefEPNS_14MessageProjectEi
__attribute__((noinline)) MessageStyleRef makeStyleRef(MessageProject* project, int index) {
    std::shared_ptr<MessageProject> self(project->shared_from_this(), project);
    return MessageStyleRef(self, index);
}

// 0x10aa800 _ZN6engine8getStyleERKNS_10MessageRefE
__attribute__((noinline)) MessageStyleRef getStyle(const MessageRef& text) {
    std::shared_ptr<MessageProject> project = text.mTexts->mProject.lock();
    return makeStyleRef(project.get(), text.mTexts->mFile->getStyle(text.mIndex));
}

// 0x10aa670 _ZN6engine7getTextERKNS_12MessageTextsEi
__attribute__((noinline)) SharedText getText(const MessageTexts& texts, int index) {
    const char* text = texts.mFile->getText(index);
    int size = texts.mFile->getTextSize(index);
    if (!text || size < 0) return SharedText();
    std::shared_ptr<const char> file = texts.mData.mFile;
    return SharedText(file, text, size);
}
// 0x10aa920 _ZN6engine12getAttributeERKNS_12MessageTextsEi
__attribute__((noinline)) SharedText getAttribute(const MessageTexts& texts, int index) {
    const MessageTextBinary* file = texts.mFile;
    const MessageAttributes* list = reinterpret_cast<const MessageAttributes*>(file->mBlocks[file->mAttributes].mData);
    size_t size = list->mSize;
    const char* data = list->mData + list->mSize * index;
    std::shared_ptr<const char> owner = texts.mData.mFile;
    return SharedText(owner, data, size);
}

// 0x10ab010 _ZN6engine8findTextEPNS_12MessageTextsENS_8NameTextE
__attribute__((noinline)) MessageRef findText(MessageTexts* texts, NameText label) {
    char name[0x100];
    copyString(label.mText, label.mLength, name, sizeof(name));
    int index = texts->mFile->findText(name);
    std::shared_ptr<MessageTexts> self(texts->shared_from_this(), texts);
    return MessageRef(self, index);
}
USED void useFind(MessageRef* out, MessageTexts* texts, const NameText* label) {
    new (&out[0]) MessageRef(findText(texts, label[0]));
    new (&out[1]) MessageRef(findText(texts, label[1]));
}

USED void useTexts(SharedText* out, MessageStyleRef* style, const MessageTexts& texts, const MessageRef* const* text, int index) {
    new (&style[0]) MessageStyleRef(getStyle(*text[0]));
    new (&style[1]) MessageStyleRef(getStyle(*text[1]));
    out[0] = getText(texts, index);
    out[1] = getText(texts, index + 1);
    out[2] = getAttribute(texts, index);
    out[3] = getAttribute(texts, index + 1);
}

}  // namespace engine
