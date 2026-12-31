#pragma once
// Phases of an actor that last until something is over: the constructors, which are in lib/phases.cpp. Names are guesses; offsets from the game.
#include "lib/phase.h"
#include "engine/Signal.h"

namespace per {
struct Tempo;
struct Timed final : Phase {                                 // vtable 0x1b5e578, destructor 0x127690
    Timed(Where place, unsigned sound, const Tempo* tempo);
    ~Timed() override;
    const Tempo* mTempo;                                     // 0x148
    void* m150 = nullptr;
    unsigned mSound;                                         // 0x158: the number of a sound?
    int m15c = 0;
    bool m160 = true;
};
struct Waited : Phase {                                      // vtable 0x1b5e7e8
    Waited(Where place, float length);
    ~Waited() override;
    engine::Signal<void(Waited*)> mOnEnd;                    // 0x148
    float mLength;                                           // 0x1a0
    int mTime = 0;
};
struct Reached : Phase {                                     // vtable 0x1b5bc70
    Reached(Where place, unsigned char kind, float a, float b, float c, float d);
    ~Reached() override;
    engine::Signal<void(Reached*)> mOnEnd;                   // 0x148
    unsigned char mKind;                                     // 0x1a0
    float mB, mD, mA, mC;                                    // 0x1a4
    float mNearest = 1.0f / 0.0f, mFirst = 1.0f / 0.0f, mLast = 1.0f / 0.0f, mTime = 0;       // 0x1b4
    bool m1c4 = false;
};

struct Speaker; template <int N> struct Voice; struct Told;
struct Talk : Behavior {                                     // vtable 0x1c26068
    Talk(const Place& place, std::shared_ptr<Speaker> speaker);
    ~Talk() override;
    std::shared_ptr<Voice<0>> m58;
    std::shared_ptr<Voice<1>> m68;
    std::shared_ptr<Speaker> mSpeaker;                       // 0x78
    std::shared_ptr<Voice<2>> m88;
    int m98 = 0;
    std::function<void(Told*)> ma0;
    std::function<void(Told*)> md0;
};
}
