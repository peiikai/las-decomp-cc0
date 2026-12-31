// A state of an actor that lets go of what it carries, see births.cpp. Fits only with -O3. Names are guesses.
// level: O3
// build: lto ../lib/types.cpp spots.cpp sounds_stopped.cpp
#include "actor/Birth.h"
#include "unordered_map"
#include "vector"
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
struct Motion77 { V(0) V(1) V(2) V(3) V(4) virtual bool isLooping(); V(6) V(7) virtual bool isOver(bool now); V(9) virtual float frame(); };
struct Layers77 {
    Motion77* first() const { return mCount > 0 ? mItems[0] : nullptr; }
    bool isLooping() const { Motion77* motion = first(); return motion && motion->isLooping(); }
    bool isOver() const { Motion77* motion = first(); return motion && motion->isOver(true); }
    char _0[0x1c8];
    int mCount;                                                     // 0x1c8
    Motion77** mItems;                                              // 0x1d0
};
struct Next77 { char _0[0x20]; int mNumber; };                      // the motion that comes after it, -1: none
struct Queue77 { bool hasNext() const { return mNext && mNext->mNumber != -1; } char _0[0x10]; Next77* mNext; };
struct Motions77 {
    bool hasReached(float frame) const noexcept { Motion77* motion = mLayers->first(); return motion && motion->frame() >= frame; }
    bool isOver() const noexcept {
        if (mLayers->isLooping()) return false;
        if (mQueue->hasNext()) return false;
        return mLayers->isOver();
    }
    void* _0;
    Layers77* mLayers;                                              // 0x08
    char _10[0x68];
    Queue77* mQueue;                                                // 0x78
};
struct SoundPart77 { void stop(int group) noexcept; };
struct Mover77 { V(0) V(1) V(2) virtual bool isDone(); };
struct Dropped77 : Object {};
struct Carried77 : Object {
    V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
    V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47) V(48) virtual std::shared_ptr<Dropped77> letGo();
    char _44[0x1d8 - 0x44]; Mover77* mMover; };                     // 0x1d8
void findInto(NOESCAPE std::shared_ptr<Carried77>* out, Object* of, const std::function<bool(const Object&)>& wanted);     // 0x0163aa0
MAKER std::shared_ptr<Carried77> find(Object* of, const std::function<bool(const Object&)>& wanted) { std::shared_ptr<Carried77> found; findInto(&found, of, wanted); return found; }
struct Flags77 { char _0[0xc0]; unsigned char mTaken; void release(int place) { mTaken &= ~(1 << place); } };
extern Flags77* sFlags77;                                           // 0x1cc1368
inline bool isAlive77(std::shared_ptr<Object> p) { return p && (p->mFlags & Object::cDead) == 0; }
struct Mother77 : Mother<77> { char _290[0x1568 - 0x290]; Motions77* mMotions; char _1570[0x1bb0 - 0x1570]; SoundPart77* mSound; }; // 0x1568, 0x1bb0
struct State77 {
    USED void update();
    char _0[0x170];
    Mother77* mOwner;                                               // 0x170
    char _178[0x28];
    std::weak_ptr<Born<77>> mChild;                                 // 0x1a0
    unsigned char mPlace;                                           // 0x1b0
    bool mIsOver, mHasBorne;                                        // 0x1b1
};
struct AnyObject77 { bool operator()(const Object&) const { return true; } };
// family 0x0d9b150 _ZN5birth7State776updateEv
void State77::update() {
    if (!mHasBorne) {
        if (mOwner->mMotions->hasReached(18.0f)) {
            Birth<77> birth(0xaf, mOwner->mNumber);
            birth.mSpot = mOwner->spot();
            auto born = bear(mOwner->mLevel.lock(), birth);
            if (isAlive77(born)) mChild = born;
            SoundPart77* sound = mOwner->mSound;
            sound->stop(0);
            sound->stop(1);
            mHasBorne = true;
            const int place = mPlace;
            sFlags77->release(place);
        }
    }
    if (!mHasBorne) {
        mIsOver = mOwner->mMotions->isOver();
    } else {
        auto child = mChild.lock();
        if (isAlive77(child)) {
            auto carried = find(child.get(), AnyObject77());
            if (isAlive77(carried)) {
                if (carried->mMover && carried->mMover->isDone()) {
                    carried->letGo();
                    mChild.reset();
                }
            } else {
                mChild.reset();
            }
        } else {
            mIsOver = mOwner->mMotions->isOver();
        }
    }
}
}
