// What the creators with one caller share (families/actor/creators*.cpp).
#pragma once
#ifndef CREATE_APART
#define CREATE_INLINE           // create() has one caller for each class here
#endif
#include "actor/World.h"
#include "nn/Vector3f.h"
#include <functional>
#include <memory>
#include <vector>
#include <stddef.h>

namespace per {
union Value { int mInt; float mFloat; bool mBool; long mBits; };  // guess: the settings of one thing, by number
struct alignas(16) LevelSettings { char _0[0x10]; int _10; Value mValues[2]; char _28[0x188]; std::weak_ptr<Object> _1b0; LevelSettings(const Param*) noexcept; ~LevelSettings(); };      // 0x0031100
struct LevelArg {
    NodeArg<World> node;
    LevelSettings settings;                                     // 0x30
    ~LevelArg();                                                // 0x00319f0
};
template <class T> std::shared_ptr<T> make(const Param* param, const NodeArg<World>& node) {
    LevelArg arg{node, LevelSettings(param)};
    return std::make_shared<T>(arg);
}

// The base class of most things in a level (its constructor is 0x001bdb0). Size: where the members of the class on top start.
template <int Size = 0x2a8> struct alignas(16) Resident : Middle {
    Resident(const LevelArg& arg);
    ~Resident() override;
    char _44[0xa0 - 0x44];
    unsigned short mKind;                                       // 0xa0: which of the kinds that share a class (guess)
    unsigned short mKinds;                                      // 0xa2
    unsigned short mTraits;                                     // 0xa4
    char _a6[Size - 0xa6];
};
static_assert(offsetof(Resident<>, mTraits) == 0xa4, "");
// Another base class on top of it, with a constructor of its own (0x00664f0).
template <int Size> struct alignas(16) Resident2 : Middle {
    Resident2(const LevelArg& arg);
    ~Resident2() override;
    char _44[0xa4 - 0x44];
    unsigned short mTraits;                                     // 0xa4
    char _a6[Size - 0xa6];
};

struct Thing;                                                   // whatever a member points to

// Parts that many classes embed.
// Runs one of N steps by number; the names are kept next to it. Each owner has its own copy (EnemyStates.h has the one of the enemies).
struct StepsHead {
    StepsHead() {}
    virtual ~StepsHead() {}
    int mFrame = 0;
    bool _c = false;
    unsigned char mStep = 0xff, mLast = 0xff;
    std::function<void(int, const char*)> mOnChange;            // 0x10
};
template <int N> struct NamesPart {
    NamesPart() {}
    virtual ~NamesPart();
    unsigned char mOff[(N + 7) / 8] = {};                       // 0x8
    const char* mNames[N] = {};                                 // 0x10
};
template <int N> struct StepsPart : StepsHead {
    StepsPart() {}
    ~StepsPart() override;
    struct Step { void (StepsPart::*enter)(); void (StepsPart::*update)(); void (StepsPart::*leave)(); };
    void* mOwner = nullptr;                                     // 0x40
    Step mSteps[N];                                             // 0x48
    NamesPart<N> mNames;
};
// A list with a table of its own (0x1b60848).
struct ListHead { ListHead() {} virtual ~ListHead() {} std::vector<Thing*> mList; };
struct ListPart : ListHead { ListPart() {} ~ListPart() override; };
// The same as Handle and Limit in EnemyStates.h: something with a time limit (-1: none).
struct HandlePart { HandlePart() { mId = -1; mTime = -1.0f; mCount = 0; } float mTime; int mCount, mId; };
struct LimitPart { LimitPart() { mKind = 0xff; mTime = -1.0f; mIsOn = false; } float mTime; bool mIsOn; unsigned char mKind; };
// Turns to a direction; the table is 0x1bbb548. The angle is in 1/2^32 of a full turn.
struct Turn {
    Turn(int angle, float rate, bool on) : mAngle(angle), mRate(rate), mIsOn(on) {}
    virtual ~Turn();
    nn::util::Vector3f mDirection = nn::util::Vector3f::ConstantZero;       // 0x10
    long _20 = 0;
    float _28 = 0.5f, _2c = 0;
    int _30 = 0, mAngle;
    float mRate;                                                // 0x38
    bool mIsOn;                                                 // 0x3c
};
}

template <class T> __attribute__((used)) std::shared_ptr<Object> createOnly(const std::shared_ptr<World>& world, const per::Param* param) {
    return Factory<T>::instance().create(param, world, Name(per::nameOf(param).name));
}
