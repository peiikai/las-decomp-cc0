#pragma once
// A model that a behavior shows and moves by the names of its motions; what happens to it is told to a dozen functions. Constructors: lib/puppet.cpp.
// All names are guesses; offsets from the game.
#include "lib/behavior.h"
#include "engine/Signal.h"
#include <functional>

namespace per {
// Text of at most 31 letters, or none.
struct PuppetName {
    PuppetName(const NameRef& name) : mText(), mLength(0) { assign(name.text, name.text ? name.length : 0); }
    void assign(const char* text, size_t length) {
        if (length >= sizeof mText) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, text, length);
        mText[mLength] = '\0';
    }
    char mText[32];
    size_t mLength;
};
template <int N> struct Noted;                                   // the arguments of functions that this code only sets up
struct Stage; struct Pose; struct Bones;                        // what it is shown with, what a motion gives back
struct alignas(16) Turned { long m[3] = {}; };

struct Being : BaseObject { ~Being() override; };             // guess: a class between, as in actor/World.h; its pointers have counts of their own
struct User : Being { void v1() override; ~User() override; };
struct Visitor : Being { void v1() override; ~Visitor() override; };

struct Puppet : Behavior {                                       // vtable 0x1b5c208, size 0x520
    // U: whoever uses it. The callers have pointers with counts of their own, so the class is left open.
    template <class U> Puppet(const Place& place, const NameRef& model, const NameRef& motion, const std::shared_ptr<Stage>& stage, const std::shared_ptr<U>& user);     // 0xf3f20
    ~Puppet() override;                                          // 0xf1d50
    std::function<Pose(NameRef, float)> mPlay;                   // 0x60
    std::function<void(NameRef, float, bool, float)> mBlend;     // 0x90
    std::function<void(Noted<0>)> mc0;
    std::function<void(Noted<1>)> mf0;
    std::function<void(Noted<2>)> m120;
    std::function<void(Noted<3>)> m150;
    std::function<void(Noted<4>)> m180;
    std::function<void(Noted<5>)> m1b0;
    std::function<void(Noted<6>)> m1e0;
    std::function<void(Noted<2>)> m210;
    std::function<void(Noted<7>)> m240;
    std::function<void(Noted<8>)> m270;
    std::function<void(Noted<9>)> m2a0;
    Turned m2d0, m2f0;
    long m310[9] = {};
    PuppetName mModel, mMotion;                                  // 0x358, 0x380
    engine::Signal<void(Puppet*)> mOnEnd;                        // 0x3a8
    std::function<void(Noted<10>)> m400;
    std::function<void(Noted<11>)> m430;
    std::function<void(Noted<12>)> m460;
    bool m490 = true;
    std::function<Bones(NameRef)> mFind;                         // 0x4a0
    std::function<void(Noted<13>)> m4d0;
    float m500 = 0, mSpeed = 1;
    bool m508;                                                   // not set
    bool m509 = false, m50a = false, m50b = false, m50c = false, m50d = false;
    long m510 = 0;
};
}
