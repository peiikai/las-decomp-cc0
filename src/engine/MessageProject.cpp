// build: lto MessageBinary.cpp
// The project of the message tool (.msbp): colours, styles and tags.
#include "engine/FormattedError.h"
#include "engine/MessageFile.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x10a96a0 _ZN6engine20MessageProjectBinary6createEPKc
USED MessageProjectBinary* MessageProjectBinary::create(const char* file) {
    MessageProjectBinary* p = static_cast<MessageProjectBinary*>(sMessageHeap->allocate(sizeof(MessageProjectBinary)));
    p->mFile = file;
    p->readBlocks();
    p->mColors = p->findBlock("CLR1");
    p->mColorNames = p->findBlock("CLB1");
    p->mAttributes = p->findBlock("ATI2");
    p->mAttributeNames = p->findBlock("ALB1");
    p->mAttributeLists = p->findBlock("ALI2");
    p->mTagGroups = p->findBlock("TGG2");
    p->mTags = p->findBlock("TAG2");
    p->mTagParams = p->findBlock("TGP2");
    p->mTagLists = p->findBlock("TGL2");
    p->mStyles = p->findBlock("SYL3");
    p->mStyleNames = p->findBlock("SLB1");
    p->mSources = p->findBlock("CTI1");
    return p;
}

const MessageTagGroup* MessageProjectBinary::getTagGroup(unsigned short group) const {
    if (mTagGroups == -1) return nullptr;
    const MessagePlaces* list = reinterpret_cast<const MessagePlaces*>(getData(mTagGroups));
    unsigned id = 0;
    for (int i = 0; i < list->mCount && id <= group; ++i) {         // sorted by number
        const MessageTagGroup* p = reinterpret_cast<const MessageTagGroup*>(list->get(i));
        id = p->mId;
        if (id == group) return p;
    }
    return nullptr;
}
const MessageTag* MessageProjectBinary::getTag(unsigned short group, unsigned short tag) const {
    const MessageTagGroup* p = getTagGroup(group);
    if (!p || mTags == -1 || p->mCount <= tag) return nullptr;
    const MessagePlaces* list = reinterpret_cast<const MessagePlaces*>(getData(mTags));
    return reinterpret_cast<const MessageTag*>(list->get(p->mTags[tag]));
}
const MessageTagParam* MessageProjectBinary::getTagParam(unsigned short group, unsigned short tag, unsigned short param) const {
    const MessageTag* p = getTag(group, tag);
    if (!p || mTagParams == -1 || p->mCount <= param) return nullptr;
    const MessagePlaces* list = reinterpret_cast<const MessagePlaces*>(getData(mTagParams));
    return reinterpret_cast<const MessageTagParam*>(list->get(p->mParams[param]));
}
// OPEN 0x10a9c30 _ZNK6engine20MessageProjectBinary14getChoiceCountEttt: one block (`mov w0, wzr; ret`) exists twice in the game
USED unsigned short MessageProjectBinary::getChoiceCount(unsigned short group, unsigned short tag, unsigned short param) const {
    const MessageTagParam* p = getTagParam(group, tag, param);
    if (!p || p->mType != 9) return 0;
    return p->mCount;
}
const char* MessageProjectBinary::getTagGroupName(unsigned short group) const {
    const MessageTagGroup* p = getTagGroup(group);
    return p ? reinterpret_cast<const char*>(&p->mTags[p->mCount]) : nullptr;
}
const char* MessageProjectBinary::getTagName(unsigned short group, unsigned short tag) const {
    const MessageTag* p = getTag(group, tag);
    return p ? reinterpret_cast<const char*>(&p->mParams[p->mCount]) : nullptr;
}

// 0x10a9e80 _ZN6engine15getTagGroupNameERKNS_14MessageProjectEt
__attribute__((noinline)) SharedText getTagGroupName(const MessageProject& project, unsigned short group) {
    const char* text = project.mFile->getTagGroupName(group);
    std::shared_ptr<const char> file = project.mData.mFile;
    return SharedText(file, text);
}
// 0x10aa000 _ZN6engine10getTagNameERKNS_14MessageProjectEtt
__attribute__((noinline)) SharedText getTagName(const MessageProject& project, unsigned short group, unsigned short tag) {
    const char* text = project.mFile->getTagName(group, tag);
    std::shared_ptr<const char> file = project.mData.mFile;
    return SharedText(file, text);
}
// Two users of each, so that they stay functions of their own.
USED void useMessageProject(SharedText* out, const MessageProject& project, unsigned short group, unsigned short tag) {
    out[0] = getTagGroupName(project, group);
    out[1] = getTagGroupName(project, tag);
    out[2] = getTagName(project, group, tag);
    out[3] = getTagName(project, tag, group);
}

int MessageProjectBinary::getStyleFont(int style) const {
    if (mStyles == -1) return -1;
    const MessageStyles* list = reinterpret_cast<const MessageStyles*>(getData(mStyles));
    if (list->mCount <= unsigned(style)) return -1;
    int index = list->mStyles[style].mFont;
    return index == -1 ? -12 : index;
}
int MessageProjectBinary::getStyleColor(int style) const {
    if (mStyles == -1) return -1;
    const MessageStyles* list = reinterpret_cast<const MessageStyles*>(getData(mStyles));
    if (list->mCount <= unsigned(style)) return -1;
    int index = list->mStyles[style].mColor;
    return index == -1 ? -12 : index;
}
// 0x10a95b0 _ZN6engine7getFontERKNS_15MessageStyleRefE
__attribute__((noinline)) MessageFontRef getFont(const MessageStyleRef& style) {
    int index = style.mProject->mFile->getStyleFont(style.mIndex);
    return MessageFontRef(style.mProject, index);
}
USED void useFont(MessageFontRef* out, const MessageStyleRef* const* style) {
    new (&out[0]) MessageFontRef(getFont(*style[0]));
    new (&out[1]) MessageFontRef(getFont(*style[1]));
}
// 0x10a9640 _ZNK6engine20MessageProjectBinary16getStyleColorRgbEi
USED MessageColor MessageProjectBinary::getStyleColorRgb(int style) const { return getColor(getStyleColor(style)); }

// OPEN 0x10af240 _ZNK6engine20MessageProjectBinary8getColorEi: order in which the four bytes of the colour are read
__attribute__((noinline, used)) MessageColor MessageProjectBinary::getColor(int index) const {
    if (mColors != -1) {
        const MessageColors* list = reinterpret_cast<const MessageColors*>(getData(mColors));
        if (int(list->mCount) > index) {
            const MessageColor& color = list->mColors[index];
            return MessageColor{color.r, color.g, color.b, color.a};
        }
    }
    throw makeError(TextPart("指定されたカラーが見つかりません. (colorIndex={0})", 66), index);
}

static unsigned short checkGroup(std::shared_ptr<MessageProject> project, unsigned short group) {
    if (group == 0xffff || !project || !project->mFile->getTagGroup(group)) return 0xffff;
    return group;
}
int MessageTagRef::getParamCount() const {
    if (mGroup == 0) {                  // the tags that every project has
        switch (mTag) {
        case 0: return 2;
        case 1: case 2: case 3: return 1;
        case 4: return 0;
        }
    }
    const MessageTag* tag = mProject->mFile->getTag(mGroup, mTag);
    return tag ? tag->mCount : 0;
}
inline MessageTagParamRef::MessageTagParamRef(const MessageTagRef& tag, unsigned short param)
    : mProject(tag.mProject), mGroup(checkGroup(tag.mProject, tag.mGroup)), mTag(tag.mTag), mParam(param) {
    if (tag.mProject) {
        if (tag.getParamCount() > param) return;
        mProject.reset();
        mGroup = mTag = 0xffff;
    }
    mParam = 0xffff;
}
// OPEN 0x10aa1b0 _ZN6engine15makeTagParamRefERKNS_13MessageTagRefEt: the game keeps a jump table for the tags 1 to 4
__attribute__((noinline)) MessageTagParamRef makeTagParamRef(const MessageTagRef& tag, unsigned short param) { return MessageTagParamRef(tag, param); }
USED void useTagParam(MessageTagParamRef* out, const MessageTagRef* const* tag, unsigned short param) {
    new (&out[0]) MessageTagParamRef(makeTagParamRef(*tag[0], param));
    new (&out[1]) MessageTagParamRef(makeTagParamRef(*tag[1], param));
}

}  // namespace engine
