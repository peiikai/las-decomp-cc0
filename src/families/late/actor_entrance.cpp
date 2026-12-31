// Set-up of the entrances of dungeons. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

namespace field {
template <int N> struct Shown : Any<N> { Shown(const NodeArg<Owner<N>>& node, const char* model); char _2e0[0x50]; };      // its constructor stayed a function

}
// ---- one number for each function
namespace field {
struct Shutter71 : Self<71> {                                       // the entrance of a dungeon
    char _2a8[8];
    ui::Steps<Shutter71, 3> mSteps;                                 // 0x2b0
    char _3b0[0x30];
    std::shared_ptr<Shown<71>> mPart;                               // 0x3e0
    void setUp();
    void updateWait(); void updateOpen(); void updateEnd();
};
// family 0x0b16c10 _ZN5field9Shutter715setUpEv
USED void Shutter71::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", nullptr, &Shutter71::updateWait, nullptr);
    mSteps.set(1, "Open", nullptr, &Shutter71::updateOpen, nullptr);
    mSteps.set(2, "End", nullptr, &Shutter71::updateEnd, nullptr);
    std::shared_ptr<Self<71>> self = selfOf<Self<71>>(weak_from());
    std::shared_ptr<Init<71>> init = addDeferredInit<71>(this, Name("DeferredInit", 12));
    if (mKind == 0xda) mPart = addHere<71, Shown<71>>(this, Name("Obj", 3), "ObjTailCaveShutter");
    else if (mKind == 0xde) mPart = addHere<71, Shown<71>>(this, Name("Obj", 3), "ObjKeyCavernShutter");
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<71>>::end(Place<71>::loading(mPart.get()), Begin<71>{self, init});
}
}
