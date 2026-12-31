// Which parts of the player's model are shown: sword, shield and so on. Names are guesses; offsets are from the game.
// Include "actor/std.h" first.
#pragma once
#include <unordered_map>
#include <vector>
#include "actor/PlayerManager.h"
#include "actor/place_of.h"
#include "lib/vec.h"

#include <atomic>
namespace per {
struct PlayerModel {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void showBone(int bone, bool shown) ;                  // 0xa0
};
struct ShownParts {
    struct Part { std::vector<short> mBones; bool mIsShown; };
    void set(int part, bool shown) noexcept;                      // 0x0d8d240
    bool isShown(int part) const;

    void showBone(int bone, bool shown) noexcept { mModel->showBone(bone, shown); }

    void* _0;
    std::shared_ptr<PlayerModel> mModel;                            // 0x08
    std::unordered_map<int, Part> mParts;                           // 0x18
};

struct Rules { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual unsigned char kind(); };                                // 0x48: 1 and 2 change what is shown
struct Scene { char _0[0x208]; Rules* mRules; };
void beforeScene();
void sceneInto(__attribute__((noescape)) std::shared_ptr<Scene>* out, void* holder);
__attribute__((noinline)) inline std::shared_ptr<Scene> sceneOf(void* holder) { std::shared_ptr<Scene> made; beforeScene(); sceneInto(&made, holder); return made; }        // 0x001b730
__attribute__((used)) inline void otherScene(std::shared_ptr<Scene>* out, void* holder) { *out = sceneOf(holder); }
struct Items { char _0[0x9c]; unsigned char mSwordLevel2 : 1, mShieldLevel2 : 1, _9c : 6; char _9d[0xb]; struct { unsigned mHasSword : 1, mHasShield : 1, _2 : 30; } mGear; struct { unsigned mHasBottle : 1, _1 : 31; } mUsed;       // 0x9c, 0xa8, 0xac
    static Items* sInstance; };                                     // 0x1cc1368
void setSwitch(void* effects, int number, const char* name) noexcept;        // 0x0e3e8b0: only two letters of a name count more than once
struct Mount { char _0[0x40]; unsigned mFlags; char _44[0x5c]; unsigned short mKind; };
struct ShortFlags {
    bool is(int bit) const { return mBits >> bit & 1; }
    ShortFlags& on(int i) noexcept;
    ShortFlags& off(int i) noexcept;
    ShortFlags& set(int i, bool value) {
        if (value) return on(i);
        return off(i);
    }
    volatile unsigned short mBits;
};
struct Effects { char _0[0x68]; void* mSwitches; };

bool isUnderWater(const placed::Place& at, float* depth) noexcept;   // 0x013c850: what it asks is a guess

enum Shown : unsigned char { cSword, cShield, c2, c3, c4, c5, c6, c7, cSword2, cShield2 };
struct Player {
    unsigned char mode() noexcept;                                  // 0x0d3e1d0
    bool isOnMount() noexcept;                                      // 0x0d8e250
    void show(Shown part, bool shown) noexcept;                     // 0x0d3e390

    void update() noexcept;                                         // 0x0d38e70
    __attribute__((always_inline)) void showItems() noexcept {
        show(c2, false); show(c3, false); show(c4, false); show(c6, false); show(c7, true);
    }
    __attribute__((always_inline)) void hideWeapons() noexcept { show(cSword, false); show(cShield, false); }
    bool isShown(Shown part) const { return mShown.isShown(part); }
    const placed::Place& place() const noexcept { return placeOf(mBody); }
    bool holdsBottle() const noexcept;
    __attribute__((always_inline)) bool isInWater() const noexcept {
        float x = place().mV[0], y = place().mV[1] + 0.725;
        V4F at = place().mV;
        float z = at[2];
        V2F low{x, y}, high{z, 0};
        placed::Place to{__builtin_shufflevector(low, high, 0, 1, 2, 3)};
        return isUnderWater(to, nullptr);
    }
    __attribute__((always_inline)) bool usesBottle() noexcept {
        if (isOnMount()) return false;
        if (_1b39) return isInWater();
        return holdsBottle();
    }
    __attribute__((always_inline)) void showBottle() noexcept { if (usesBottle()) show(c5, Items::sInstance->mUsed.mHasBottle); else show(c5, false); }

    char _0[0x80];
    void* mBody;                                                    // 0x80
    char _88[0x498 - 0x88];
    ShownParts mShown;                                              // 0x498
    char _4d8[0x1700 - 0x4d8];
    unsigned _1700_0 : 6, _1700_6 : 4, _1700_10 : 22;                                                 // 0x1700
    char _1704[0x1784 - 0x1704];
    bool _1784, _1785, _1786;
    char _1787[0x19b0 - 0x1787];
    std::weak_ptr<Mount> mMount;                                    // 0x19b0
    char _19c0[0x1b39 - 0x19c0];
    bool _1b39;
    char _1b3a[0x1b8c - 0x1b3a];
    unsigned _1b8c_0 : 1, _1b8c_1 : 1, _1b8c_2 : 1, _1b8c_3 : 1, mHasMode : 1, _1b8c_5 : 3, _1b8c_8 : 1, _1b8c_9 : 23;
    unsigned short _1b90;
    ShortFlags mWas;       // 0x1b92
    char _1b94[0x1e88 - 0x1b94];
    Effects* mEffects;                                              // 0x1e88
    char _1e90[0x19];
    unsigned char mMode;                                            // 0x1ea9
};
}
