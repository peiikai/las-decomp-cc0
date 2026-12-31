// build: lto
// Lists of parts of a scene that are asked in turn whether they still do something. Names are ours.
#include <list>
#include <memory>

#define USED __attribute__((used))

namespace engine {
struct PartHeader { int mKind; unsigned mCount; };
struct PartFile {                       // a file and its first bytes, 0x10d6800
    PartFile(const class ScenePart& part);
    std::shared_ptr<const void> mFile;
    const PartHeader* mHeader;          // +0x10
};
class PartItem {
public:
    virtual void unknown0();
    virtual void unknown1();
    virtual void unknown2();
    virtual void unknown3();
    virtual void unknown4();
    virtual void unknown5();
    virtual void unknown6();
    virtual void unknown7();
    virtual void unknown8();
    virtual void unknown9();
    virtual void unknown10();
    virtual void unknown11();
    virtual bool isBusy() const;        // +0x60
};
class ScenePart {
public:
    bool isBusy() const;
    char _0[0x10];
    PartItem** mItems;                  // +0x10
};
class PartList {
public:
    bool isBusy() const;
    char _0[0x10];
    std::list<std::shared_ptr<ScenePart>> mParts;       // +0x10
};
class PartLists {
public:
    bool isBusy() const;
    char _0[0x10];
    std::list<std::shared_ptr<PartList>> mLists;        // +0x10
};
// OPEN 0x10d76a0 _ZNK6engine9ScenePart6isBusyEv: the address of the count stays in a register in the game (64 words)
USED __attribute__((noinline)) bool ScenePart::isBusy() const {
    const PartFile file(*this);
    const PartHeader* header = file.mHeader;
    if (!header) return false;
    for (size_t i = 0; i < header->mCount; i++) if (mItems[i] && mItems[i]->isBusy()) return true;
    return false;
}
// 0x10d2460 _ZNK6engine8PartList6isBusyEv
USED __attribute__((noinline)) bool PartList::isBusy() const {
    for (std::shared_ptr<ScenePart> part : mParts) if (part->isBusy()) return true;
    return false;
}
// 0x10d6710 _ZNK6engine9PartLists6isBusyEv
USED bool PartLists::isBusy() const {
    for (std::shared_ptr<PartList> list : mLists) if (list->isBusy()) return true;
    return false;
}
}  // namespace engine
