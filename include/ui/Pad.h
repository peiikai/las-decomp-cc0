// The controllers. The names of the classes are guesses.
#pragma once
#include "actor/PlayerManager.h"
struct Buttons { unsigned mNow, mBefore; };
struct PadSource {
    virtual ~PadSource();
    virtual const Buttons& buttons() const;             // 0x10
};
struct Repeater { bool _0, mIsOn; char _02[0xe]; };     // a direction or button that repeats while it is held
struct Pad {
    int _00, _04, mStyle, _0c;                          // 0x08
    PadSource* mSource;                                 // 0x10
    char _18[0x98];
    Repeater mRepeaters[24];                            // 0xb0
    char _230[4];
    bool mIsLocked;                                     // 0x234
    bool pressed(unsigned mask) const;
    bool held(unsigned mask) const;
    bool repeats(int a) const;
    bool left() const;                                  // m111, m171: which direction is which is a guess
    bool right() const;                                 // m0f1, m181
    bool up() const;                                    // m121, m1a1
    bool down() const;                                  // m101, m191
};
struct Pads {
    std::shared_ptr<Pad> mMain;                         // 0x00
    std::shared_ptr<Pad> main() const { return mMain; }
};
namespace ui { std::shared_ptr<Pads> pads(); }
