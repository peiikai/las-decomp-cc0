// Objects of the field with a direction and a set of steps (include/actor/SetUp.h). Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#include "nn/Vector3f.h"
#define USED __attribute__((used))

KEPT_POINTER(field::Self<45>)
KEPT_POINTER(field::Part<45>)
KEPT_POINTER(field::Self<46>)
KEPT_POINTER(field::Part<46>)

typedef nn::util::Vector3f Vector3f;
struct __attribute__((visibility("default"))) Units { static const Vector3f cZ; };                         // nn::util::Vector3f::ConstantUnitZ
void setFlag(field::Done* what, long index, bool on);               // 0x00231b0

namespace field {
struct Done { char _0[0x78]; unsigned char mKinds[4]; };             // 4: not used
const Vector3f& directionOf(int which) noexcept;                    // 0x0a70e70
struct Placed : Object { char _44[0x260 - 0x44]; Vector3f mPosition; };

struct Shutter45 : Self<45> {
    char _2a8[8];
    ui::Steps<Shutter45, 3> mSteps;                                 // 0x2b0
    std::shared_ptr<Part<45>> mPart;                                // 0x3b0
    char _3c0[0x30];
    Vector3f mFrom, mTo, mPlace;                                    // 0x3f0, 0x400, 0x410
    const Vector3f& position() const { return static_cast<const Placed*>(static_cast<const Object*>(this))->mPosition; }
    void setUp();
    void enterStop(int); void updateStop(); void enterClose(int); void updateClose(); void enterOpen(int); void updateOpen();
};
// family 0x0a6f6a0 _ZN5field9Shutter455setUpEv
USED void Shutter45::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Stop", &Shutter45::enterStop, &Shutter45::updateStop, nullptr);
    mSteps.set(1, "Close", &Shutter45::enterClose, &Shutter45::updateClose, nullptr);
    mSteps.set(2, "Open", &Shutter45::enterOpen, &Shutter45::updateOpen, nullptr);
    if (!mOptions[0].isNumber() || (unsigned char)mOptions[0].mValue >= 4) {
        destroy(this);
        return;
    }
    mFrom = directionOf(mOptions[0].mValue);
    if (mOptions[1].isNumber()) {
        if ((unsigned char)mOptions[1].mValue >= 4) {
            destroy(this);
            return;
        }
        mTo = directionOf(mOptions[1].mValue);
    }
    mPlace.mValue = position().mValue + mFrom.mValue * 1.5f;
    std::shared_ptr<Self<45>> self = selfOf<Self<45>>(weak_from());
    std::shared_ptr<Init<45>> init = addDeferredInit<45>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<45>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<45>>::end(mPart->mLoading, Begin<45>{self, init});
}

struct Lever46 : Self<46> {
    char _2a8[8];
    ui::Steps<Lever46, 3> mSteps;                                   // 0x2b0
    std::shared_ptr<Part<46>> mPart;                                // 0x3b0
    char _3c0[0x10];
    Vector3f mDirection, mEnd;                                      // 0x3d0, 0x3e0
    bool mIsPulled;                                                 // 0x3f0
    Vector3f mStart;                                                // 0x400
    const Vector3f& position() const { return static_cast<const Placed*>(static_cast<const Object*>(this))->mPosition; }
    void setUp();
    void enterFree(int); void updateFree(); void enterGrip(int); void updateGrip(); void enterPull(int); void updatePull();
};
// family 0x0bf7850 _ZN5field7Lever465setUpEv
USED void Lever46::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Free", &Lever46::enterFree, &Lever46::updateFree, nullptr);
    mSteps.set(1, "Grip", &Lever46::enterGrip, &Lever46::updateGrip, nullptr);
    mSteps.set(2, "Pull", &Lever46::enterPull, &Lever46::updatePull, nullptr);
    mDirection = Units::cZ;
    mEnd.mValue = mDirection.mValue * 4.5f + position().mValue;
    mStart = position();
    if (mDone && mDone->mKinds[0] != 4) setFlag(mDone, 0, false);
    if (mDone && mDone->mKinds[1] != 4) setFlag(mDone, 1, false);
    mIsPulled = false;
    std::shared_ptr<Self<46>> self = selfOf<Self<46>>(weak_from());
    std::shared_ptr<Init<46>> init = addDeferredInit<46>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<46>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<46>>::end(mPart->mLoading, Begin<46>{self, init});
}
}
