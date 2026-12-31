#pragma once
// A thing that stands somewhere in the level and belongs to another one. The constructors are in lib/resident.cpp. Names are guesses; offsets from the game.
#include "lib/phase.h"

namespace per {
struct Guest;
struct Held { std::shared_ptr<Guest> object; const void* place; };

// What a search in the physics scene found, three kinds of it.
struct LineHit { LineHit() noexcept; long _0[5]; };          // 0x1146450
struct SweepHit { SweepHit() noexcept; long _0[3]; int _18; };   // 0x11466b0
struct TouchHit { TouchHit() noexcept; long _0[6]; };        // 0x1146240
struct Line : LineHit { long mFound[10] = {}; bool mIsHit = false; };
struct Sweep : SweepHit { int mFound[16] = {}; bool mIsHit = false; };
struct Touch : TouchHit { long mFound[8] = {}; bool mIsHit = false; alignas(4) bool m74 = true; int m78 = 0, m7c = 0x401; };

struct Settled : Phase {                                     // vtable 0x1c4a060
    Settled(Where place, Held held, std::weak_ptr<Guest> other);
    ~Settled() override;
    std::shared_ptr<Guest> m148;
    std::weak_ptr<Guest> mOther;                             // 0x158
    Held mHeld;                                              // 0x168
    char _180[0x18];
    Line mLine;                                              // 0x198
    Sweep mSweep;                                            // 0x218
    Touch mTouch;                                            // 0x278
    bool m2f8 = false;
};
struct Resident : Settled {                                  // vtable 0x1c49340
    Resident(Where place, Held held, int kind, int state, std::weak_ptr<Guest> other);        // 0x104d610
    ~Resident() override;
    bool m2f9 = false, m2fa = true;
    int mKind, mState;
};
}
