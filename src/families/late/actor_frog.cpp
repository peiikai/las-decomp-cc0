// Set-up of NpcRichardsFrog. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

// ---- one number for each function
namespace field {
TEXT(66, "Npc", "NpcRichardsFrog")
struct Frog66 : Self<66> {
    std::shared_ptr<Held<66>> mPart;                                // 0x2a8
    char _2b8[8];
    ui::Steps<Frog66, 2> mSteps;                                    // 0x2c0
    void setUp();
    void enterIdle(int); void updateIdle(); void enterMove(int); void updateMove();
};
// family 0x0a28900 _ZN5field6Frog665setUpEv
USED void Frog66::setUp() {
    std::shared_ptr<Init<66>> init = addDeferredInit<66>(this, Name("DeferredInit", 12));
    mPart = addHere<66, Comp<66>>(this, Text<66>::partName());
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<66>>::Ending> loading = Place<66>::loading(mPart.get());
    After<Loaded<66>>::endOf(loading, Ready<66>{init});
    mSteps.setOwner(this);
    mSteps.set(0, "Idle", &Frog66::enterIdle, &Frog66::updateIdle, nullptr);
    mSteps.set(1, "Move", &Frog66::enterMove, &Frog66::updateMove, nullptr);
    mSteps.begin(0);
}
}
