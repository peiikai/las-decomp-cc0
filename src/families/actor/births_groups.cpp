// Actors that ask for another object while the game runs, see actor/Birth.h. One number for each function; names are guesses.
// level: O3
// build: lto ../lib/types.cpp spots.cpp shown_groups.cpp
#include "actor/Birth.h"
#include "util/Random.h"
#pragma GCC visibility pop
#include <functional>
#include <math.h>
#include <list>
#include <array>
#include <vector>
#include <unordered_map>
#pragma GCC visibility push(hidden)
#define USED __attribute__((used))
#define V(n) virtual void v##n();
namespace birth {
struct Level55;
struct Living55 : Object {};
template <> struct Born<55> : Living55 {};
struct Ground55 { char _0[0x1b8]; std::shared_ptr<Level<55>> mLevel; };
struct Stage55 : Object { char _44[0x1e4]; Ground55* mGround; std::shared_ptr<Level<55>> level() const { if (!mGround) return nullptr; return mGround->mLevel; } };       // 0x228
void stageInto55(NOESCAPE std::shared_ptr<Stage55>* out, Level55* level);
MAKER std::shared_ptr<Stage55> stageOf55(Level55* level) { std::shared_ptr<Stage55> made; stageInto55(&made, level); return made; }        // 0x001b730
struct Shapes55 { V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) virtual void show(int index, bool isOn); };
struct Group55 { std::vector<short> mShapes; bool mIsOn; };         // guess: shapes that are shown and hidden together
struct Groups55 {
    Group55* find(int number);                                       // another source file
    void hide(int number) noexcept {
        Group55* group = find(number);
        if (!group) return;
        group->mIsOn = false;
        for (int index : group->mShapes) if (index != -1) mShapes->show(index, false);
    }
    void* _0; Shapes55* mShapes; void* _10; std::unordered_map<int, Group55> mGroups;
};
struct Look55 { char _0[0x10]; Groups55* mGroups; };
struct Mother55 : Mother<55> { char _290[0x1920]; Look55* mLook; };  // 0x1bb0
struct Marks55 { void close(int place) { mOpen &= ~(1 << place); } char _0[0xc0]; unsigned char mOpen; };             // guess: one bit for each place
extern Marks55* gMarks55;                                           // 0x1cc1368
inline bool isAlive55(std::shared_ptr<Living55> born) { return born && (born->mFlags & Object::cDead) == 0; }
struct Lid55 {                                                      // guess: opens once and lets something out
    USED void open(Mother55* mother);
    char _0[8]; std::weak_ptr<Born<55>> mBorn; unsigned char mPlace; bool _19a : 1, mIsOpen : 1;
};
// family 0x0dea780 _ZN5birth5Lid554openEPNS_8Mother55E
void Lid55::open(Mother55* mother) {
    auto stage = stageOf55(*(Level55**)((char*)&Players::instance() + 0x4a8));
    if (!stage) return;
    Birth<55> birth(0xaf, mother->mNumber);
    birth.mSpot = mother->spot();
    auto born = bear(stage->level(), birth);
    if (isAlive55(born)) mBorn = born;
    mIsOpen = true;
    Look55* look = mother->mLook;
    for (int i = 0; i < 2; ++i) look->mGroups->hide(i);
    int place = mPlace;
    gMarks55->close(place);
}
}
