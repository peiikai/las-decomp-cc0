// More of src/families/late/setups.cpp: here only the init object waits for the component. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))

KEPT_POINTER(field::Part<12>)
KEPT_POINTER(field::Part<14>)
KEPT_POINTER(field::Part<15>)

namespace field {
struct Thing10 : Field {
    std::shared_ptr<Part<10>> mPart;
    void setUp();
};
// family 0x0a1a430 _ZN5field7Thing105setUpEv
USED void Thing10::setUp() {
    std::shared_ptr<Init<10>> init = addDeferredInit<10>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<10>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<10>>::end(mPart->mLoading, Ready<10>{init});
}
struct Thing11 : Field {
    std::shared_ptr<Part<11>> mPart;
    void setUp();
};
// family 0x0a25570 _ZN5field7Thing115setUpEv
USED void Thing11::setUp() {
    std::shared_ptr<Init<11>> init = addDeferredInit<11>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<11>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<11>>::end(mPart->mLoading, Ready<11>{init});
}
struct SmallDog : Field {
    std::shared_ptr<PartBase<12>> mPart;
    void setUp();
};
// family 0x0a3a980 _ZN5field8SmallDog5setUpEv
USED void SmallDog::setUp() {
    std::shared_ptr<Init<12>> init = addDeferredInit<12>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<12>>(this, Name("Npc", 3), mKind == 0x14e ? "NpcSmallBowWow" : "NpcRibbonBowWow");
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<12>>::end(mPart->mLoading, Ready<12>{init});
}
struct Thing14 : Field {
    std::shared_ptr<Part<14>> mPart;
    char _2b8[0x320 - 0x2b8];
    bool mIsDone;                                                   // 0x320
    void setUp();
};
// family 0x0c9a0d0 _ZN5field7Thing145setUpEv
USED void Thing14::setUp() {
    if (isDone(mDone, nullptr)) mIsDone = true;
    std::shared_ptr<Init<14>> init = addDeferredInit<14>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<14>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<14>>::end(mPart->mLoading, Ready<14>{init});
}
struct Root : Node {};
struct Thing15 : Field {
    char _2a8[8];
    std::shared_ptr<PartBase<15>> mPart;                            // 0x2b0
    bool _2c0, mIsEndless;                                          // 0x2c1
    void setUp();
};
// family 0x09bcda0 _ZN5field7Thing155setUpEv
USED void Thing15::setUp() {
    if (mOptions[0].isNumber()) mIsEndless = mOptions[0].mValue == 0x7fffffff;
    std::shared_ptr<Init<15>> init = addDeferredInit<15>(this, Name("DeferredInit", 12));
    std::shared_ptr<Root> root = addPart<Root>(this, Name("root", 4));
    mPart = addPart<Part<15>>(this, Name("Npc", 3), root);
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<15>>::end(mPart->mLoading, Ready<15>{init});
}
}
