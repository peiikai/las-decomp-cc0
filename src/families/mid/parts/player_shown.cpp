// The second source of player_shown.cpp: inlined at the link.
#include "actor/std.h"
#include "player/Shown.h"

namespace per {

__attribute__((used)) void ShownParts::set(int part, bool shown) noexcept {
    auto it = mParts.find(part);
    if (it == mParts.end()) return;
    it->second.mIsShown = shown;
    for (int bone : it->second.mBones)
        if (bone != -1) mModel->showBone(bone, shown);
}

bool ShownParts::isShown(int part) const {
    auto it = mParts.find(part);
    if (it == mParts.end()) return false;
    return it->second.mBones[0] != -1 && it->second.mIsShown;
}

bool Player::holdsBottle() const noexcept { return _1784 && _1700_6 == 7 && _1786 && Items::sInstance->mUsed.mHasBottle; }

__attribute__((used)) ShortFlags& ShortFlags::on(int i) noexcept { mBits |= 1 << i; return *this; }
__attribute__((used)) ShortFlags& ShortFlags::off(int i) noexcept { mBits &= ~(1 << i); return *this; }

// Stand-in for the other callers in the game (80): with them the compiler leaves some calls of set() in show() alone.
__attribute__((used)) void otherCallers(Player& player, Shown part, bool shown) {
#define TWICE(x) x; x
#define MANY(x) TWICE(TWICE(TWICE(TWICE(x))))
    MANY(player.show(cShield, false)); MANY(player.show(cSword, false));
    MANY(player.show(cShield, false)); MANY(player.show(cSword, true));
    TWICE(TWICE(player.show(cShield, true))); TWICE(TWICE(player.show(cSword, false)));
    player.show(part, shown);
}
}
