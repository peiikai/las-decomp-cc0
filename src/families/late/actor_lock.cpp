// Set-up of the keyholes of the dungeons. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

namespace field {
template <int N> struct Shown : Any<N> { Shown(const NodeArg<Owner<N>>& node, const char* model); char _2e0[0x10]; };      // its constructor stayed a function

}
// ---- one number for each function
namespace field {
struct Lock70 : Self<70> {                                          // the keyholes of the dungeons
    char _2a8[8];
    ui::Steps<Lock70, 3> mSteps;                                    // 0x2b0
    char _3b0[0x30];
    std::shared_ptr<Shown<70>> mPart;                               // 0x3e0
    void setUp();
    void updateWait(); void updateUnlock(); void updateEnd();
};
// family 0x0b0f8b0 _ZN5field6Lock705setUpEv
USED void Lock70::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", nullptr, &Lock70::updateWait, nullptr);
    mSteps.set(1, "Unlock", nullptr, &Lock70::updateUnlock, nullptr);
    mSteps.set(2, "End", nullptr, &Lock70::updateEnd, nullptr);
    std::shared_ptr<Self<70>> self = selfOf<Self<70>>(weak_from());
    std::shared_ptr<Init<70>> init = addDeferredInit<70>(this, Name("DeferredInit", 12));
    switch (mKind) {                                                // `addPart` is made once for each length of the name
    case 0xd9: mPart = addPart<Shown<70>>(this, Name("Obj", 3), "ObjTailLockStatue"); break;
    case 0xdc: mPart = addHere<70, Shown<70>>(this, Name("Obj", 3), "ObjSlimeLockStatue"); break;
    case 0xe3: mPart = addPart<Shown<70>>(this, Name("Obj", 3), "ObjEaglesLockRock"); break;
    case 0xe1: mPart = addPart<Shown<70>>(this, Name("Obj", 3), "ObjFaceLockStatue"); break;
    case 0xdf: mPart = addPart<Shown<70>>(this, Name("Obj", 3), "ObjAnglersKeyhole"); break;
    default: break;
    }
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<70>>::end(Place<70>::loading(mPart.get()), Begin<70>{self, init});
}
}
