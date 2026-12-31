// Shows or hides parts of the player's model. Names are guesses.
// build: lto parts/player_shown.cpp
// level: O3
#include "actor/std.h"
#include "player/Shown.h"

namespace per {
// family 0x0d8d240 _ZN3per10ShownParts3setEib
// family 0x0d3e1d0 _ZN3per6Player4modeEv
__attribute__((used)) unsigned char Player::mode() noexcept {
    if (mHasMode) return mMode;
    auto scene = sceneOf(PlayerManager::instance().mScene);
    if (scene) {
        if (Rules* rules = scene->mRules) {
            if (rules->kind() == 1) return 1;
            if (rules->kind() == 2) return 2;
        }
    }
    return _1b8c_8 ? 4 : 0;
}

inline int kindOf(std::shared_ptr<Mount> mount) { return mount && !(mount->mFlags & 0x40000000) ? mount->mKind : 0; }
// OPEN: 0x0d8e250 _ZN3per6Player9isOnMountEv
__attribute__((used)) bool Player::isOnMount() noexcept {
    if (!_1b8c_2) return false;
    auto mount = mMount.lock();
    return kindOf(mount) == 0x181;
}

// OPEN: 0x0d3e390 _ZN3per6Player4showENS_5ShownEb
void Player::show(Shown part, bool shown) noexcept {
    switch (part) {
    case cSword:
        if (Items::sInstance->mSwordLevel2) { mShown.set(cSword2, shown); mShown.set(cSword, false); } else { mShown.set(cSword, shown); mShown.set(cSword2, false); }
        if (shown) setSwitch(mEffects->mSwitches, 3, "SwordVisible");
        else setSwitch(mEffects->mSwitches, 3, "SwordInvisible");
        break;
    case cShield:
        if (Items::sInstance->mShieldLevel2) {
            mShown.set(cShield2, shown);
            mShown.set(cShield, false);
        } else {
            mShown.set(cShield, shown);
            mShown.set(cShield2, false);
        }
        if (shown) setSwitch(mEffects->mSwitches, 4, "ShieldVisible");
        else setSwitch(mEffects->mSwitches, 4, "ShieldInvisible");
        break;
    case c5:
        mShown.set(part, shown);
        if (!shown) break;
        part = c7;
        shown = false;
    default:
        mShown.set(part, shown);
    }
}

// OPEN: 0x0d38e70 _ZN3per6Player6updateEv
__attribute__((used)) void Player::update() noexcept {
    if (!_1b8c_1) {
        if (mode() == 2) {
            bool sword = Items::sInstance->mSwordLevel2 ? isShown(cSword2) : isShown(cSword);
            auto& flags = !sword ? mWas.off(0) : mWas.on(0);
            flags.set(1, Items::sInstance->mShieldLevel2 ? isShown(cShield2) : isShown(cShield));
        }
        return;
    }
    if (_1b8c_2) {
        hideWeapons();
        showItems();
        showBottle();
    } else if (mode() == 1) {
        hideWeapons();
        showItems();
        showBottle();
    } else if (mode() == 2) {
        show(cSword, mWas.is(0));
        show(cShield, mWas.is(1));
        showItems();
        showBottle();
    } else if (mode() == 4) {
        hideWeapons();
        showItems();
        show(c5, false);
    } else if (mode() == 3) {
        hideWeapons();
        showItems();
        show(c5, false);
    } else {
        show(cSword, Items::sInstance->mGear.mHasSword);
        show(cShield, Items::sInstance->mGear.mHasShield);
        showItems();
        showBottle();
    }
}
}
