// build: lto types.cpp
// The small state classes that every enemy class has its own copy of (about 104 enemy classes, code near 0x7c0000).
// A state holds a step object and forwards to it; what the step does is in per-class code or in shared code further on.
// All names are guesses.
#include "lib/actor.h"
#include "lib/states.h"

#include <vector>

#define KEEP __attribute__((used))

void prepareEnd(Context& context);               // 0xfac040

namespace per {
// What a state does its work with. N tells the kinds apart; the functions behind them differ between copies.
template <int N> struct Step {
    void start(Context& c);
    bool run(Context& c);
    bool isBlocked(Context& c);
    bool isBusy() const;
    void leave(Context& c);
};

template <int N> struct State {
    virtual void enter(Context& c);
    void* mOwner;                                // 0x8
    Step<N> mStep;                               // 0x10
    char _11[0x3f];
    Step<N>* mNext;                              // 0x50

    void enterOnce(Context& c);
    void update(Context& c);
    void updateThenPrepare(Context& c);
    void updateUnlessBlocked(Context& c);
    void updateUnlessBusy(Context& c);
    void updateThenLeave(Context& c);
    void updateThenLeaveNext(Context& c);
};
// The same code calls either of two functions, so each needs its own line:
    // family 0x017b0b0 _ZN3per5StateILi1EE9enterOnceER7Context
    // family 0x017add0 _ZN3per10SmallStateILi1EE9enterOnceER7Context
template <int N> KEEP void State<N>::enter(Context& c) { mStep.start(c); finishStep(c); }                                   // 0x17aad0
template <int N> KEEP void State<N>::enterOnce(Context& c) { mStep.start(c); finishIfDone(c); }
template <int N> KEEP void State<N>::update(Context& c) { if (!mStep.run(c)) finishAll(c); }                                // 0x17b530
template <int N> KEEP void State<N>::updateThenPrepare(Context& c) { if (!mStep.run(c)) { prepareEnd(c); finishAll(c); } }  // 0x17b250
template <int N> KEEP void State<N>::updateUnlessBlocked(Context& c) { if (!mStep.isBlocked(c) && !mStep.isBusy()) finishAll(c); }   // 0x17b400
template <int N> KEEP void State<N>::updateUnlessBusy(Context& c) { if (!mStep.isBlocked(c) && !mStep.isBusy()) finishAll(c); }     // 0x17b6e0
template <int N> KEEP void State<N>::updateThenLeave(Context& c) { if (!mStep.run(c)) { mStep.leave(c); finishAll(c); } }   // 0x17b800
template <int N> KEEP void State<N>::updateThenLeaveNext(Context& c) { if (!mStep.run(c)) { mNext->leave(c); finishAll(c); } }   // 0x17ab00
template struct State<1>;

// The same without the owner.
template <int N> struct SmallState {
    virtual void enter(Context& c);
    Step<N> mStep;                               // 0x8
    void enterOnce(Context& c);
    void update(Context& c);
};
template <int N> KEEP void SmallState<N>::enter(Context& c) { mStep.start(c); finishStep(c); }                              // 0x15cca0
template <int N> KEEP void SmallState<N>::enterOnce(Context& c) { mStep.start(c); finishIfDone(c); }
template <int N> KEEP void SmallState<N>::update(Context& c) { if (!mStep.run(c)) finishAll(c); }                           // 0x15ccd0
template struct SmallState<1>;
}

// A state that is over at once (0x17b360).
struct EndState { virtual void enter(Context& c); };
KEEP void EndState::enter(Context& c) { prepareEnd(c); finishIfDone(c); }

// The state machine that several states share (its update is at 0x7d4570).
struct SharedMachine {
    virtual ~SharedMachine();
    int mFrames; unsigned char mFlag; unsigned char mState;      // 0x8, 0xc, 0xd
    void update();
};
// Runs the machine until it reaches state 4 and counts up to a limit (0x17b050).
struct MachineState {
    virtual void update(Context& c);
    char _8[0x18];
    SharedMachine mMachine;                      // 0x20
    char _30[0x2f4];
    int mCount, mLimit;                          // 0x324, 0x328
};
KEEP void MachineState::update(Context& c) {
    if (mCount < mLimit) ++mCount;
    mMachine.update();
    if (mMachine.mState == 4) finishAll(c);
}

// Two equal parts that are started together (0x15b690).
struct TwoParts {
    struct Part { void start(TwoParts* owner); char _0[0x308]; };
    char _0[0xb88];
    Part mFirst, mSecond;                        // 0xb88, 0xe90
    void start();
};
KEEP void TwoParts::start() { mFirst.start(this); mSecond.start(this); }

// 0x186b40
struct PairState { void* _0; std::shared_ptr<Actor> mActor, mTarget; KEEP ~PairState() = default; };
KEEP void destroy(PairState* p) { p->~PairState(); }

// The actor's own flag decides (0x17ad10).
struct WaitState {
    virtual ~WaitState();
    void* _8;
    std::shared_ptr<Actor> mActor;               // 0x10
    bool isWaiting() const { return isAlive(mActor) && !mActor->mIsDone; }
    KEEP void update(Context& c) { if (isWaiting()) return; finishAll(c); }
};
KEEP void use(WaitState& s, Context& c) { s.update(c); }

// What owns a state sees only this part of it.
struct Interface {
    virtual ~Interface() = default;
    void* _8;
};
struct SmallInterface { virtual ~SmallInterface() = default; };

namespace per {
// The part of a state that does the work; its destructor is a function of its own.
template <int N> struct Work {
    virtual ~Work();
    void* _8;
};

// The working part is a second base class, so there is another deleting destructor that starts from it.
template <int N> struct WorkState : Interface, Work<N> {};                                  // 0x17aff0, 0x17b490
template <int N> struct SmallWorkState : SmallInterface, Work<N> {};                        // 0x17b0f0

template <int N> struct WorkOnly : Work<N> {};                                              // 0x86d0
template <int N> struct Large : Work<N> { char _10[0x138]; };
template <int N> struct LargeState : Large<N>, Interface {};                                // 0x179b30: the second part is at 0x148

// With enough members the destructor is not inlined into the deleting ones.
template <int N> struct BigWork : Work<N> {
    ~BigWork() override {}
    std::shared_ptr<Actor> mA, mB, mC, mD, mE, mF;
};
template <int N> struct BigState : Interface, BigWork<N> {};                                // 0x17b5b0

template <class T> void* made() { return new T; }
KEEP void* (*const gMakers[])() = {made<BigState<1>>, made<WorkState<1>>, made<SmallWorkState<1>>, made<WorkOnly<1>>, made<LargeState<1>>};
}

// Two working parts that add members of their own. The destructor is the same for all enemy classes.
struct Chase : per::Work<2> {
    ~Chase() override {}
    char _10[0x128];
    std::shared_ptr<Object> mTarget;             // 0x138
    std::function<void(Actor&)> mOnEnd;          // 0x150
};
struct ChaseState : Interface, Chase {};         // 0x15b2a0

// The same class where the callback was nearly always empty; N separates the counts of Attack below as well (0x187320, 0x187480, 0x187520).
template <int N> struct Partner;
template <int N> struct RareChase : per::Work<2> {
    ~RareChase() override {}
    char _10[0x128];
    std::shared_ptr<Partner<N>> mTarget;         // 0x138
    std::function<void(Partner<N>&)> mOnEnd;     // 0x150
};
template <int N> struct RareChaseState : Interface, RareChase<N> {};

struct Attack : per::Work<2> {
    ~Attack() override {}
    char _10[0x130];
    std::function<void(Actor*)> mOnHit;          // 0x140
    std::function<bool(Actor*)> mOnEnd;          // 0x170
};
struct AttackState : Interface, Attack {};       // 0x15b210

template <int N> struct RareAttack : per::Work<2> {               // 0x186ee0, 0x187020, 0x1870b0
    ~RareAttack() override {}
    char _10[0x130];
    std::function<void(Partner<N>*)> mOnHit;     // 0x140
    std::function<bool(Partner<N>*)> mOnEnd;     // 0x170
};
template <int N> struct RareAttackState : Interface, RareAttack<N> {};
// Never destroyed in the profiling session, so the deleting destructors call the complete one (0x17b5b0).
// It stands for many different classes, each with a complete destructor of its own, hence `per`.
namespace per {
template <int N> struct KeptState : Interface, per::Work<2> {
    ~KeptState() override {}
    char _20[0x130];
    std::function<void(Partner<N>*)> mOnHit;     // 0x150
    std::function<bool(Partner<N>*)> mOnEnd;     // 0x180
};
}

// A working part without virtual functions. The complete destructor (0x17a930) and the deleting one (0x17aa00) come from two
// types here: in the game the same code has different profile counts in each, and counts can only be given for a type.
template <int N> struct Other;
template <int N> struct Idle {
    std::shared_ptr<Other<N>> mActor;            // 0x10 in the state
    std::shared_ptr<Other<N>> mTarget;           // 0x20
    std::function<void(Other<N>&)> mOnEnd;       // 0x30
};
template <int N> struct IdleState : Interface, Idle<N> {};

// Follows a list of points (0x17ae00, 0x17abf0, 0x17aef0). N only separates the profile counts, as above.
template <int N> struct Point;
template <int N> struct Path {
    virtual ~Path() {}
    std::shared_ptr<Other<N>> mActor;            // 0x8
    std::vector<std::shared_ptr<Point<N>>> mPoints; // 0x18
};
template <int N> struct PathState : SmallInterface, Path<N> {};
template <> struct PathState<3> : SmallInterface, Path<3> { ~PathState() override {} };      // written out: only then it has a count of its own (0x17e250)

template <class T> void* made() { return new T; }
KEEP void* (*const gMakers[])() = {made<PathState<1>>, made<PathState<2>>, made<PathState<3>>, made<AttackState>, made<ChaseState>, made<RareAttackState<1>>, made<per::KeptState<2>>, made<RareChaseState<1>>, made<IdleState<1>>, made<IdleState<2>>};

// Matched against the game (one address of each family):
// family 0x017aad0 _ZN3per5StateILi1EE5enterER7Context
// family 0x001dd70 _ZN3per9KeptStateILi2EED0Ev
// family 0x017ae00 _ZThn8_N9PathStateILi1EED1Ev
// family 0x017abf0 _ZN9PathStateILi1EED0Ev
// family 0x017aef0 _ZThn8_N9PathStateILi1EED0Ev
// family 0x015cca0 _ZN3per10SmallStateILi1EE5enterER7Context
// family 0x017a930 _ZN9IdleStateILi1EED2Ev
// family 0x017aa00 _ZN9IdleStateILi2EED0Ev
// family 0x017aff0 _ZN3per8BigStateILi1EED0Ev
// family 0x017ad10 _Z3useR9WaitStateR7Context
// family 0x00f5820 _ZN9PairStateD2Ev
// family 0x015b2a0 _ZN10ChaseStateD2Ev
// family 0x015b210 _ZN11AttackStateD2Ev
// family 0x015ccd0 _ZN3per10SmallStateILi1EE6updateER7Context
// family 0x017b530 _ZN3per5StateILi1EE6updateER7Context
// family 0x017b490 _ZThn16_N3per8BigStateILi1EED0Ev
// family 0x017b050 _ZN12MachineState6updateER7Context
// family 0x017b800 _ZN3per5StateILi1EE15updateThenLeaveER7Context
// family 0x017b6e0 _ZN3per5StateILi1EE16updateUnlessBusyER7Context
// family 0x017b400 _ZN3per5StateILi1EE19updateUnlessBlockedER7Context
// family 0x017ab00 _ZN3per5StateILi1EE19updateThenLeaveNextER7Context
// family 0x017b250 _ZN3per5StateILi1EE17updateThenPrepareER7Context
// family 0x017b5b0 _ZThn16_N3per9KeptStateILi2EED0Ev
// family 0x015b690 _ZN8TwoParts5startEv
// family 0x01413c0 _ZN3per14SmallWorkStateILi1EED0Ev
// family 0x0187320 _ZN14RareChaseStateILi1EED0Ev
// family 0x0187520 _ZThn16_N14RareChaseStateILi1EED0Ev
// family 0x017b360 _ZN8EndState5enterER7Context
// family 0x0187480 _ZThn16_N14RareChaseStateILi1EED1Ev
// family 0x0186ee0 _ZN15RareAttackStateILi1EED0Ev
// family 0x01870b0 _ZThn16_N15RareAttackStateILi1EED0Ev
// family 0x00d59d0 _ZThn328_N3per10LargeStateILi1EED0Ev
// family 0x0187020 _ZThn16_N15RareAttackStateILi1EED1Ev
// family 0x015b470 _ZN4PathILi2EED2Ev
// family 0x015b570 _ZN4PathILi1EED0Ev
// family 0x07c7220 _ZN9RareChaseILi1EED0Ev
// family 0x07c7180 _ZN9RareChaseILi1EED2Ev
// family 0x07c88c0 _ZN10RareAttackILi1EED0Ev
// family 0x07c8830 _ZN10RareAttackILi1EED2Ev
// family 0x017e250 _ZN9PathStateILi3EED2Ev
