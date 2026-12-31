// A door that opens from one side runs its event for both doors of the pair. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/FlowRun.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace run {
struct DoorModel24 { virtual ~DoorModel24(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void setMode(int mode) noexcept; };
struct Door24 : Watched<24> {
    void partnerInto(NOESCAPE std::shared_ptr<Door24>* out);
    MAKER std::shared_ptr<Door24> partner() { std::shared_ptr<Door24> made; partnerInto(&made); return made; }      // 0x0c240b0
    MAKER std::shared_ptr<Playing<24>> open();
    bool hasFile() const { return mFile.get() != nullptr; }
    char _44[0x2c8 - 0x44];
    DoorModel24* mModel;                                            // 0x2c8
    void* _2d0;
    std::shared_ptr<Talker<24>> mTalker;                            // 0x2d8
    char _2e8[0x10];
    std::shared_ptr<File<24>> mFile;                                // 0x2f8
    std::shared_ptr<Flow<24>> mFlow;                                // 0x308
};
struct Then24 { Door24* mSelf; std::shared_ptr<Door24> mPartner; void operator()(Tag<24>) const; };
// family 0x0c23ab0 _ZN3run6Door244openEv
MAKER std::shared_ptr<Playing<24>> Door24::open() {
    if (!hasFile()) return nullptr;
    std::shared_ptr<Door24> other = partner();
    if (!isGood<Watched<24>>(other)) return nullptr;
    const std::shared_ptr<File<24>>& file = mFile;
    mModel->setMode(0);
    other->mModel->setMode(0);
    mFlow = makeFlow<24>(file, Name("OnewayDoorOpen", 14));
    mFlow->load();
    mFlow->add(mTalker);
    mFlow->add(std::shared_ptr<Talker<24>>(other->mTalker));
    std::shared_ptr<Playing<24>> playing = Flows<24>::instance().play(mFlow);
    if (!playing) return nullptr;
    After<Tag<24>>::end(playing, Then24{this, other});
    return playing;
}
USED void other24(Door24* a, Door24* b, Flow<24>* f, const std::shared_ptr<Talker<24>>& t) { a->open(); b->open(); f->add(t); }
}
