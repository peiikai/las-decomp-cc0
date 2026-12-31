// build: lto
// The step that makes the second object of a linked part (lib/linked.cpp) from the actor's data and reports that it is done (0x170e90).
#include "lib/actor.h"

#define KEEP __attribute__((used))

struct Source;                                   // the actor's data, kept at 0x60
struct Holder : Object { char _44[0x1c]; Source* mSource; };

struct ActorRef {                                // a chosen object or an actor's own; the type is a guess
    std::shared_ptr<Holder> mObject;
    std::shared_ptr<Object> mActor;
    // 0x03d9f0, not matched: the actor, cast to the type that holds the data
    __attribute__((noinline)) std::shared_ptr<Holder> get() const { return mObject ? mObject : std::static_pointer_cast<Holder>(mActor); }
};

namespace per {
template <int N> struct Result;
struct Data {                                    // a pointer that is empty after a move
    void* mPointer;
    Data(const Data& o) : mPointer(o.mPointer) {}
    Data(Data&& o) : mPointer(o.mPointer) { o.mPointer = nullptr; }
    Data& operator=(Data&& o) { mPointer = o.mPointer; o.mPointer = nullptr; return *this; }
};
template <int N> struct Second { std::shared_ptr<Result<N>> mObject; Data mData; };
struct Input;
}

struct Maker {                                   // what the engine finds in the data
    per::Input* mInput;
    std::function<per::Second<1>(per::Input*)> mMake;        // 0x10 to 0x40
    size_t _40;                                              // 0x40, unknown
    std::function<void(per::Input*)> mOther;                        // 0x50, type unknown
    per::Second<1> operator()() const noexcept { return mMake(mInput); }
};
// 0x10a7fc0, body unknown
__attribute__((noinline)) Maker makerOf(Source* s) { return *(const Maker*)s; }

namespace per {
struct Part { char _0[0x1b0]; Second<1> mSecond; };         // 0x1b0, the same as Linked in lib/linked.cpp
struct Status { char _0[0x58]; bool mIsDone; };
struct Step {
    Part* mPart;
    ActorRef mActor;                             // 0x8
    Status* mStatus;                             // 0x28
    void run();
};
KEEP void Step::run() {
    Part* part = mPart;
    auto actor = mActor.get();
    part->mSecond = makerOf(actor->mSource)();
    mStatus->mIsDone = true;
}
KEEP void others(ActorRef& r, Source* s) { r.get(); makerOf(s); }
}

// Matched against the game


// Matched against the game (one address of each family):
// family 0x0170e90 _ZN3per4Step3runEv
