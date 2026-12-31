// Objects that ask for others from their states, and what goes with them, see births.cpp. One number for each function; names are guesses.
// build: lto ../lib/types.cpp spots.cpp births_nest.cpp
#include "actor/Birth.h"
#include "util/Random.h"
#pragma GCC visibility pop
#include <functional>
#include <math.h>
#include <list>
#include <array>
#include <vector>
#pragma GCC visibility push(hidden)
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
struct Living52 : Object {};
struct Look52 { char _0[0x2b8]; const float* mStretch; };
struct Rock52 : Living52 { char _44[0x49c]; Look52* mLook; char _4e8[0x28]; Effect<52>* mShown; char _518[0x134]; float mHigh; char _650[7]; bool _657, _658; };
extern const float kStretch52[2];                                   // 0x16ef6e0: 1, 1
inline bool isAlive52(std::shared_ptr<Living52> child) { return child && (child->mFlags & Object::cDead) == 0; }
struct Mother52 : Mother<52> { USED void bearRock(); char _290[0x1248]; std::weak_ptr<Rock52> mRock; };
// family 0x01daba0 _ZN5birth8Mother528bearRockEv
void Mother52::bearRock() {
    if (isAlive52(mRock.lock())) return;
    const Vector3f& at = position();
    const Quaternion& turn = spot().mTurn;
    Spot place{at, turn, Vector3f::ConstantOne};
    Birth<52> birth(0x1f9, mNumber);
    birth.mSpot = place;
    birth.mOptions.mAt[0].set(Option::cFloat, bitsOf(0.0f));
    birth.mOptions.mAt[1].set(Option::cFloat, bitsOf(0.3f));
    birth.mOptions.mAt[2].set(Option::cFloat, bitsOf(0.45f));
    birth.mOptions.mAt[3] = 0x8706389au;
    birth.mOptions.mAt[4] = 0x810634dau;
    birth.mOptions.mAt[5] = 0x24u;
    birth.mOptions.mAt[6].set(Option::cFloat, bitsOf(2.0f));
    birth.mOptions.mAt[7].set(Option::cFloat, bitsOf(0.15f));
    mRock = childOf<Rock52>(bear(mLevel.lock(), birth));
    auto rock = mRock.lock();
    if (isAlive52(rock)) {
        rock->mLook->mStretch = kStretch52;
        rock->mHigh = 20.0f;
        rock->mShown->disable(1);
        rock->_657 = rock->_658 = true;
    }
}
}
namespace birth {
struct Crowd66 {                                                    // guess: gives out numbered places to the enemies
    struct Places { virtual ~Places(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void leave(unsigned number); };
    Crowd66();                                                      // 0x081c100
    static void destroy(Crowd66* c);                                // 0x081c430
    static Crowd66& instance() {
        if (!sInstance) {
            sInstance.reset(new Crowd66);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0xe8];
    Places* mFirst;                                                 // 0x0e8
    char _f0[0x50];
    Places* mSecond;                                                // 0x140
    char _148[0x98];
    static std::unique_ptr<Crowd66, void (*)(Crowd66*)> sInstance;  // 0x1cb24d8
};
struct Living66 {                                                   // what enemies and other characters share; the constructor is 0x00f89d30 (guess)
    virtual ~Living66();                                            // 0x0fa7970
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void stop();
    char _8[0xb4];
};
struct State66 { virtual ~State66(); };
struct Check66 { virtual ~Check66(); };
struct Enemy66 : Living66 {
    void v2() override;
    USED ~Enemy66() override;
    Options mOptions;                                                // 0x0bc
    std::vector<std::unique_ptr<State66>> mStates;                  // 0x100
    std::vector<std::unique_ptr<Check66>> mChecks;                  // 0x118
    Links mLinks;                                                   // 0x130
    Links2 mLinks2;                                                 // 0x1b0
    std::shared_ptr<Part<66>> _230;
    std::shared_ptr<Mate<66>> _240;
    char _250[0x44];
    unsigned mFirstPlace, mSecondPlace;                             // 0x294
};
// family 0x001da50 _ZN5birth7Enemy66D2Ev
Enemy66::~Enemy66() {
    Crowd66& crowd = Crowd66::instance();
    if (mFirstPlace) { crowd.mFirst->leave(mFirstPlace); mFirstPlace = 0; }
    if (mSecondPlace) { crowd.mSecond->leave(mSecondPlace); mSecondPlace = 0; }
    stop();
}
}
namespace birth {
inline float randomIn68(float low, float high) { return gRandom.nextFloat() * (high - low) + low; }
inline int randomFromTo68(int low, int high) { return low + gRandom.next() % (high - low + 1); }
struct Mother68;
struct Child68 : Object { char _44[0x404]; std::weak_ptr<Mother68> mMother; };             // 0x448
struct Door68 { char _0[8]; bool mIsOpen; char _9[3]; };
struct Mother68 : Mother<68> {
    int alive();
    void bearOne();
    bool isOpen() const;
    char _290[0xd0];
    std::vector<Door68> mDoors;                                     // 0x360
    int mMostAlive;                                                 // 0x378
    int mShortest, mLongest;                                        // 0x37c
    char _384[4];
    std::vector<std::weak_ptr<Child68>> mChildren;                  // 0x388
    int mWait;                                                      // 0x3a0
};
inline void Mother68::bearOne() {
    const Vector3f& at = mSpot.mAt;
    const Vector3f& size = mSpot.mSize;
    Spot spot{Vector3f(randomIn68(at.GetX() - size.GetX() * 0.5f + 0.05f, at.GetX() + size.GetX() * 0.5f - 0.05f), at.GetY() + size.GetY() * 0.5f - 0.05f, at.GetZ() - size.GetZ() * 0.5f + 0.05f), Quaternion::ConstantIdentity, Vector3f::ConstantOne};
    Birth<68> birth(0xea, mNumber);
    birth.mLinks.at<68>(0) = mGiven[0];
    birth.setSpot(spot);
    auto child = childOf<Child68>(bear(mLevel.lock(), birth));
    mChildren.push_back(std::weak_ptr<Child68>(child));
    child->mMother = std::weak_ptr<Mother68>(dynamicPointerCast<Mother68>(shared_from_this()));
}
struct State68 { virtual ~State68(); };
struct Waiting68 {                                                  // guess: a state of the mother
    USED std::unique_ptr<State68> next();
    void* _0;
    Mother68* mMother;
};
// family 0x006e770 _ZN5birth9Waiting684nextEv
std::unique_ptr<State68> Waiting68::next() {
    Mother68& mother = *mMother;
    if (!mother.canUpdate()) return nullptr;
    if (mother.alive() >= mother.mMostAlive) return nullptr;
    const bool canLeave = mother.isOpen();
    if (--mother.mWait > 0 || !canLeave) return nullptr;
    mother.bearOne();
    mother.mWait = randomFromTo68(mother.mShortest, mother.mLongest);
    return nullptr;
}
}
