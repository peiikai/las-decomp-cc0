#pragma once
// The base class that every enemy class has its own copy of, with its ten states. All names are guesses; offsets are the game's.
#include <functional>
#include <memory>
#include <vector>

struct Actor;
struct Context;
struct CreateArg;
struct Buffer; struct Shape; struct Point; struct Resource; struct Effect; struct Sound; struct ModelBase;

#include "nn/Vector3f.h"

// A value with a time limit (-1: none).
struct Limit {
    Limit() { mKind = 0xff; mTime = -1.0f; mIsOn = false; }
    float mTime; bool mIsOn; unsigned char mKind;
};
// The same with an id (-1: none).
struct Handle {
    Handle() { mId = -1; mTime = -1.0f; mCount = 0; }
    float mTime; int mCount, mId;
};
struct Wait { float mTime = -1.0f; int mCount = 0; };

// Creators define these two before this header: there the base class is the real one (actor/Creator.h).
#ifndef ENEMY_BASE
// The shared base class of all enemies.
struct EnemyActor {
    EnemyActor(const CreateArg& arg);                           // 0x01bdb0
    virtual ~EnemyActor();                                      // 0x01da50
    char _8[0x2a8];
};
#define ENEMY_BASE EnemyActor
#define ENEMY_ARG CreateArg
#endif

// Something that is thrown away in steps; the list holds what is left.
struct Piece { void* _0; std::__1::__shared_weak_count* mCount; ~Piece() { if (mCount) mCount->__release_weak(); } };
struct Pieces {
    virtual ~Pieces() {}                                        // 0x15b340
    std::vector<std::unique_ptr<Piece>> mList;                  // 0x8
    size_t _20 = 0;
};
struct Smooth { float mRate = 0.2f, mMin = 0.004f; };

// Moves by its collision body: the working part of five states (0x140 bytes with padding).
struct BodyWork {
    BodyWork() {}
    virtual ~BodyWork();                                        // 0x15ae50
    virtual bool start(Context&);                               // 0x7c6570
    virtual bool run(Context&);                                 // 0x7cf410
    virtual void v20();
    virtual void v28();                                         // 0x7cdea0
    virtual void v30();                                         // 0x7ce2b0

    std::shared_ptr<Buffer> _8;
    std::shared_ptr<Buffer> _18, _28, _38;
    int _48 = 0;
    std::shared_ptr<Shape> _50, _60, _70;
    std::vector<std::shared_ptr<Shape>> _80, _98, _b0;
    std::function<void(Actor&)> mOnHit = [](Actor&) {};         // 0xd0
    Wait _100;
    Limit _108, _110, _118;
    unsigned char mKind = 10;                                   // 0x120
    bool _121 = false, _122 = false, _123 = false;
    unsigned char mFlags = 0;                                   // 0x124
    char _125[3];
    bool _128 = false;
    int _12c = 0;
    int _130 = -1;
};
struct ChaseWork : BodyWork {
    ChaseWork() {}
    ~ChaseWork() override;                                      // vtable 0x1bbb5b0
    std::shared_ptr<Actor> mTarget;                             // 0x138
    std::function<bool(Actor&)> mOnEnd = [](Actor&) { return true; };      // 0x150
    bool _180 = false;
    Limit _184;
};
struct AttackWork : BodyWork {
    AttackWork() {}
    ~AttackWork() override;                                     // vtable 0x1bbb5f8
    std::function<bool(Actor&)> mOnStart = [](Actor&) { return true; };    // 0x140
    std::function<bool(Actor&)> mOnEnd;                         // 0x170
};
struct HitWork : BodyWork { bool _134 = false; };

struct PairWork { std::shared_ptr<Shape> mA; std::shared_ptr<Resource> mB; Limit _20; };
struct LookWork {
    ~LookWork();                                                // 0x15ac10
    std::shared_ptr<Shape> mA;
    std::shared_ptr<Resource> mB;
    std::vector<std::shared_ptr<Shape>> mList;                  // 0x20
    char _38[0x18];
    float _50 = 1.0f, _54 = 1.0f, _58 = 1.0f, _5c = 1.0f;
    char _60[0x10];
    // The game sets the last one first.
    struct Blink { Blink() { _6 = 0xffff; _0 = -1.0f; _4 = 0; } float _0; unsigned short _4, _6; } _70;
    unsigned char _78 = 3;
    std::function<void(Actor&)> _80, _b0;
    bool _e0 = false;
};
struct ThrowWork {
    ~ThrowWork();                                               // 0x15aa30
    std::shared_ptr<Shape> _0;
    std::shared_ptr<Resource> _10;
    std::shared_ptr<Effect> _20;
    std::shared_ptr<Sound> _30, _40;
    int _50 = 0;
    Handle _54;
    Pieces mPieces;                                             // 0x60
    Smooth mSmooth;                                             // 0x88
    int _90 = 0;
    bool _94 = false;
};

// Runs one of several steps of its owner by number.
struct StepsBase {
    virtual ~StepsBase() {}                                     // 0x4f9a0
    virtual int count() const = 0;
    virtual const char* name(int step) const = 0;
    int mFrame = 0;
    bool _c = false;
    unsigned char mStep = 0xff, mLast = 0xff;
    std::function<void(int, const char*)> mOnChange;            // 0x10
};
struct StepNames {
    virtual ~StepNames() {}                                     // 0x088530
    unsigned char mOff[1] = {};                                 // 0x8: a bit for each step that is switched off
    // The game clears only the names from 2 on. Guess: it clears all, and the compiler dropped the two that set() writes again.
    StepNames() { for (int i = 2; i < 5; i++) mNames[i] = nullptr; }
    StepNames(int) : mOff(), mNames() {}                        // all of them cleared: see StepsPart<5> in EnemyCreator.h
    const char* mNames[5];
};
template <class T> struct Steps : StepsBase {
    struct Step { void (T::*enter)(); void (T::*update)(); void (T::*leave)(); };
    int count() const override;                                 // 0x7d10d0
    const char* name(int step) const override;                  // 0x7d10e0
    void change(unsigned char step) noexcept;                            // 0x7d07d0
    void set(int i, const char* name, void (T::*enter)(), void (T::*update)(), void (T::*leave)()) {
        mSteps[i].enter = enter;
        mSteps[i].update = update;
        mNames.mOff[i / 8] &= ~(1 << i % 8);
        mSteps[i].leave = leave;
        mNames.mNames[i] = name;
    }
    T* mOwner;                                                  // 0x40
    Step mSteps[5];                                             // 0x48
    StepNames mNames;                                           // 0x138
};

// Two ids with a time limit; set in the constructor, the ids first.
struct TimedIds { TimedIds() { mSecond = -1; mFirst = -1; mTime = -1.0f; mCount = 0; } float mTime; int mCount; short mFirst, mSecond; };
struct Flags4 { bool a, b, c, d; };
static const Flags4 cFlags = {false, false, true, true};
struct CarryWork {
    CarryWork() {
        mSteps.mOwner = this;
        mSteps.set(0, "None", nullptr, &CarryWork::updateNone, nullptr);
        mSteps.set(1, "Idle", &CarryWork::enterIdle, &CarryWork::updateIdle, &CarryWork::leaveIdle);
        mSteps.set(2, "Lift", &CarryWork::enterLift, &CarryWork::updateLift, &CarryWork::leaveLift);
        mSteps.set(3, "Throw", &CarryWork::enterThrow, &CarryWork::updateThrow, nullptr);
        mSteps.set(4, "Finish", nullptr, &CarryWork::updateFinish, nullptr);
        mSteps.change(0);
    }
    ~CarryWork();                                               // 0x15a570
    void updateNone();                                          // 0x7d0290
    void enterIdle(); void updateIdle(); void leaveIdle();      // 0x7d02a0, 0x7d0370, 0x7d03f0
    void enterLift(); void updateLift(); void leaveLift();      // 0x7d0410, 0x7d0420, 0x7d0490
    void enterThrow(); void updateThrow();                      // 0x7d04b0, 0x7d0590
    void updateFinish();                                        // 0x7d07c0

    char _0[0x10];
    Steps<CarryWork> mSteps;                                    // 0x10
    std::function<void(Actor&)> _180, _1b0, _1e0;
    std::shared_ptr<Shape> _210, _220, _230, _240, _250, _260, _270, _280;
    std::vector<std::unique_ptr<std::shared_ptr<Shape>>> _290;
    std::vector<std::shared_ptr<Shape>> _2a8;
    Pieces mPieces;                                             // 0x2c0
    Smooth mSmooth;                                             // 0x2e8
    nn::util::Vector3f _2f0 = nn::util::Vector3f::ConstantZero;
    bool _300 = false, _301 = false, _302 = false, _303 = false;
    bool _304 = true, _305 = true;
    unsigned char _306 = 4;
     char _zz[9] = {};
    TimedIds _310;
    short _31c = 0;
    Flags4 _31e = cFlags;
    std::function<void(Actor&)> _330;
    int _360 = 0;
    bool _364 = false, _365 = false;
};
struct IdleWork {
    std::shared_ptr<ModelBase> mModel;
    std::shared_ptr<Resource> mResource;
    std::function<bool(Actor&)> mOnEnd = [](Actor&) { return true; };      // 0x20
    Limit _50;
};
struct PathWork {
    virtual ~PathWork() {}                                      // 0x15b470
    std::shared_ptr<Actor> mActor;                              // 0x8
    std::vector<std::shared_ptr<Point>> mPoints;                // 0x18
};

namespace per {
struct State {
    virtual ~State() = default;
    virtual void enter(Context&) = 0;
    virtual void update(Context&) = 0;
    virtual void leave(Context&) = 0;
};
// A state is its working part with these three functions; each enemy class has its own copy.
template <class Work, int N = 0> struct StateOf : State, Work {
    StateOf() {}
    void enter(Context&) override;
    void update(Context&) override;
    void leave(Context&) override;
};
struct Pair : State, PairWork { ~Pair() override; void enter(Context&) override; void update(Context&) override; void leave(Context&) override; };          // 0x15adb0
struct Chase : State, ChaseWork { ~Chase() override; void enter(Context&) override; void update(Context&) override; void leave(Context&) override; };       // 0x15b2a0
struct Attack : State, AttackWork { ~Attack() override; void enter(Context&) override; void update(Context&) override; void leave(Context&) override; };    // 0x15b210

struct Enemy : ENEMY_BASE {
    Enemy(const ENEMY_ARG& arg);
    ~Enemy() override;

    StateOf<BodyWork, 1> mWalk;                                 // 0x2b0
    Chase mChase;                                               // 0x400
    StateOf<BodyWork, 2> mBack;                                 // 0x5a0
    Attack mAttack;                                             // 0x6f0
    StateOf<HitWork> mHit;                                      // 0x8a0
    Pair mPair;                                                 // 0x9f0
    StateOf<LookWork> mLook;                                    // 0xa20
    StateOf<ThrowWork> mThrow;                                  // 0xb20
    StateOf<CarryWork> mCarry;                                  // 0xbc0
    StateOf<PathWork> mPath;                                    // 0xf40
    StateOf<IdleWork> mIdle;                                    // 0xf80
};
}
