// Objects of the field: the forms with a weak pointer to themselves, and those that do more than wait (include/actor/SetUp.h). Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))

KEPT_POINTER(field::Self<16>)
KEPT_POINTER(field::Part<16>)
KEPT_POINTER(field::Self<40>)
KEPT_POINTER(field::Part<40>)
KEPT_POINTER(field::Self<42>)
KEPT_POINTER(field::Part<42>)
KEPT_POINTER(field::Self<43>)
KEPT_POINTER(field::Part<43>)

namespace field {
template <int N> struct BeginWeak { std::weak_ptr<Self<N>> mSelf; std::shared_ptr<Init<N>> mInit; void operator()(Loaded<N>) const; };

struct Guard16 : Self<16> {                                         // a skeletal guard
    std::shared_ptr<PartBase<16>> mPart;                            // 0x2a8
    void setUp();
};
// family 0x0a38620 _ZN5field7Guard165setUpEv
USED void Guard16::setUp() {
    std::shared_ptr<Self<16>> self = selfOf<Self<16>>(weak_from());
    std::shared_ptr<Init<16>> init = addDeferredInit<16>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<16>>(this, Name("Npc", 3), mKind == 0x16d ? "NpcSkeletalGuardRed" : "NpcSkeletalGuardBlue");
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<16>>::end(mPart->mLoading, Begin<16>{self, init});
}

struct Lid13 : Self<13> {
    char _2a8[0x8];
    ui::Steps<Lid13, 2> mSteps;                                     // 0x2b0
    std::shared_ptr<Part<13>> mPart;                                // 0x380
    void setUp();
    void prepare() noexcept;                                        // 0x0c40c50
    void enterOpen(int); void updateOpen(); void enterClose(int); void updateClose();
};
// family 0x0c3f6b0 _ZN5field5Lid135setUpEv
USED void Lid13::setUp() {
    std::shared_ptr<Init<13>> init = addDeferredInit<13>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<13>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<13>>::Ending> loading = mPart->mLoading;
    After<Loaded<13>>::endOf(loading, Ready<13>{init});
    prepare();
    mSteps.setOwner(this);
    mSteps.set(0, "Open", &Lid13::enterOpen, &Lid13::updateOpen, nullptr);
    mSteps.set(1, "Close", &Lid13::enterClose, &Lid13::updateClose, nullptr);
}

struct Flying40 : Self<40> {
    std::shared_ptr<Part<40>> mPart;                                // 0x2a8
    char _2b8[0x18];
    ui::Steps<Flying40, 3> mSteps;                                  // 0x2d0
    void setUp();
    void enterIdle(int); void updateIdle(); void enterFly(int); void updateFly(); void enterEvent(int); void updateEvent();
};
// family 0x0980d60 _ZN5field8Flying405setUpEv
USED void Flying40::setUp() {
    std::weak_ptr<Self<40>> self = selfOf<Self<40>>(weak_from());
    std::shared_ptr<Init<40>> init = addDeferredInit<40>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<40>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<40>>::Ending> loading = mPart->mLoading;
    After<Loaded<40>>::endOf(loading, BeginWeak<40>{self, init});
    mSteps.setOwner(this);
    mSteps.set(0, "Idle", &Flying40::enterIdle, &Flying40::updateIdle, nullptr);
    mSteps.set(1, "Fly", &Flying40::enterFly, &Flying40::updateFly, nullptr);
    mSteps.set(2, "Event", &Flying40::enterEvent, &Flying40::updateEvent, nullptr);
    mSteps.begin(0);
}

struct Thing41 : Self<41> {
    std::shared_ptr<PartBase<41>> mPart;                            // 0x2a8
    struct Go { std::shared_ptr<Init<41>> mInit; std::weak_ptr<Self<41>> mSelf; void operator()(Loaded<41>) const; };
    void setUp();
};
// family 0x09918c0 _ZN5field7Thing415setUpEv
USED void Thing41::setUp() {
    std::shared_ptr<Init<41>> init = addDeferredInit<41>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<41>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<41>>::Ending> loading = mPart->mLoading;
    std::weak_ptr<Self<41>> self = selfOf<Self<41>>(weak_from());
    After<Loaded<41>>::endOf(loading, Go{init, self});
}

struct Thing42 : Self<42> {
    std::shared_ptr<PartBase<42>> mPart;                            // 0x2a8
    struct Go { const std::weak_ptr<Self<42>> mSelf; std::shared_ptr<Init<42>> mInit; void operator()(Loaded<42>) const; };
    void setUp();
};
// family 0x09f8090 _ZN5field7Thing425setUpEv
USED void Thing42::setUp() {
    std::shared_ptr<Init<42>> init = addDeferredInit<42>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<42>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    const std::weak_ptr<Self<42>> self = selfOf<Self<42>>(weak_from());
    After<Loaded<42>>::end(mPart->mLoading, Go{self, init});
}

struct Gripped43 : Self<43> {
    std::shared_ptr<Part<43>> mPart;                                // 0x2a8
    char _2b8[0x38];
    ui::Steps<Gripped43, 6> mSteps;                                 // 0x2f0
    struct Go { Gripped43* mThis; std::weak_ptr<Self<43>> mSelf; std::shared_ptr<Init<43>> mInit; void operator()(Loaded<43>) const; };
    void setUp();
    void enterNone(int); void updateNone(); void enterIdle(int); void updateIdle(); void enterGripped(int); void updateGripped();
    void enterFall(int); void updateFall(); void enterLand(int); void updateLand(); void enterEnd(int); void updateEnd();
};
// family 0x09b5880 _ZN5field9Gripped435setUpEv
USED void Gripped43::setUp() {
    std::shared_ptr<Init<43>> init = addDeferredInit<43>(this, Name("DeferredInit", 12));
    mSteps.setOwner(this);
    mSteps.set(0, "None", &Gripped43::enterNone, &Gripped43::updateNone, nullptr);
    mSteps.set(1, "Idle", &Gripped43::enterIdle, &Gripped43::updateIdle, nullptr);
    mSteps.set(2, "Gripped", &Gripped43::enterGripped, &Gripped43::updateGripped, nullptr);
    mSteps.set(3, "Fall", &Gripped43::enterFall, &Gripped43::updateFall, nullptr);
    mSteps.set(4, "Land", &Gripped43::enterLand, &Gripped43::updateLand, nullptr);
    mSteps.set(5, "End", &Gripped43::enterEnd, &Gripped43::updateEnd, nullptr);
    mSteps.begin(0);
    mPart = addPart<Part<43>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    std::weak_ptr<Self<43>> self = selfOf<Self<43>>(weak_from());
    After<Loaded<43>>::end(mPart->mLoading, Go{this, self, init});
}
}
