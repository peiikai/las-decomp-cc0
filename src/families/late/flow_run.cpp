// Starts a flow of an event file: the first step waits a little, then the script runs, and at the end the next flow has its turn.
// Its classes are those of flow_play.cpp. Names are guesses.
// build: lto ../lib/types.cpp
#include <atomic>
#include <deque>
#include <exception>
#include <unordered_map>
#include "actor/Factory.h"
#include "actor/std.h"
#include "engine/Signal.h"
#ifndef NOESCAPE
#define NOESCAPE __attribute__((noescape))                          // the real bodies do not keep the address of the result
#define MAKER __attribute__((noinline)) inline
#endif
#define USED __attribute__((used))
// ---- one number for each function
namespace flows {
struct Tag26 {};                                                    // a type of its own for the callbacks, they ran differently often
typedef std::function<void(Tag26)> Next26;
struct Queue26 {                                                    // one for each thread
    Queue26();                                                      // 0x0fd3490
    ~Queue26();                                                     // 0x0fd3600
    static Queue26& instance() {
        static thread_local Queue26 queue;
        return queue;
    }
    MAKER void add(const Next26& f) { addJob(f); }                  // 0x003cc80, body not written here
    void addJob(const Next26& f);
    bool runOne();                                                  // 0x0fd36a0
    void runAll() { while (runOne()) {} }
    char _0[0x100];
};
struct Context26;
struct Players26 {                                                  // PlayerManager once more, with run counts of its own
    Players26();                                                    // 0x0007370
    static void destroy(Players26* p);                              // 0x001bcf0
    static Players26& instance() {
        if (!sInstance) {
            sInstance.reset(new Players26);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x4a8];
    char _4a8[0x6c0 - 0x4a8];
    Context26* context() { return (Context26*)(_0 + 0x60); }
    static std::unique_ptr<Players26, void (*)(Players26*)> sInstance;      // 0x1c97188
};
struct Speaker26;                                                   // guess: who it is about
struct Signal26 : engine::Signal<void(Tag26)> { Signal26() : Signal(cMode_Once) {} };             // has a table of its own
struct Endable26 { virtual ~Endable26() {} virtual engine::SignalBase<void(Tag26)>::State& ended(); virtual bool hasEnded() const; };
struct Stoppable26 { virtual ~Stoppable26() {} virtual void stop(); virtual bool isStopped() const; };
struct Playing26Base1 { virtual ~Playing26Base1(); }; struct Playing26Base2 { virtual ~Playing26Base2(); };
struct Step26 : virtual Endable26, virtual Stoppable26 {};           // guess: what is still to be done
struct PartBase26 { virtual ~PartBase26(); virtual void v1(); };
struct PartBase26b { virtual ~PartBase26b(); };
struct Part26 : virtual PartBase26, virtual PartBase26b, virtual Endable26, virtual Stoppable26, virtual Step26 {};           // guess: a part of the file that runs
struct First26;                                                     // guess: what is done before the first step
struct Chain26 : Step26 {                                           // TaskChain of open_panel.h: functions that run one after the other
    void start(const std::shared_ptr<First26>& first);               // 0x07e6040
};
typedef std::function<void(Step26*)> StepFunction26;
void chainInto26(NOESCAPE std::shared_ptr<Chain26>* out, const StepFunction26& f);
MAKER std::shared_ptr<Chain26> chainOf26(const StepFunction26& f) { std::shared_ptr<Chain26> made; chainInto26(&made, f); return made; }            // 0x0801c60
std::shared_ptr<First26> waitAtStart26();                           // 0x0821050
struct Script26 { void reset(); };                                  // 0x1090760, guess
struct Context26;                                                   // guess: in PlayerManager at 0x60
struct Speaker26;
void partInto26(NOESCAPE std::shared_ptr<Part26>* out, Script26* script, Context26* context, const std::shared_ptr<Speaker26>& speaker);
MAKER std::shared_ptr<Part26> partOf26(Script26* script, Context26* context, const std::shared_ptr<Speaker26>& speaker) { std::shared_ptr<Part26> made; partInto26(&made, script, context, speaker); return made; }     // 0x1090b10
struct Actors26 { void take(const std::shared_ptr<Script26>& script); char _0[0x28]; };        // 0x1089340, guess
struct Talker26;
struct Actor26 { std::shared_ptr<Talker26> mTalker; std::weak_ptr<Talker26> mKept; };         // guess
struct Flow26 : std::enable_shared_from_this<Flow26> {              // a running flow of an event file
    void goOn();                                                    // 0x081ba80, guess
    void startWith(const std::function<std::shared_ptr<First26>()>& f) { mFirst = f; }
    std::shared_ptr<Step26> start(Context26* context, const std::shared_ptr<Speaker26>& speaker);
    std::shared_ptr<Script26> mScript;                              // 0x10
    char _20[0x20];
    std::shared_ptr<Step26> mRunning;                               // 0x40
    Actors26 mActors;                                               // 0x50
    std::unordered_map<void*, Actor26> mTalkers;                    // 0x78
    char _a0[0x130 - 0xa0];
    void* mWaiting;                                                 // 0x130, guess
    char _138[0x18];
    std::function<std::shared_ptr<First26>()> mFirst;               // 0x150: what is done before the first step
};
struct Playing26 : virtual Endable26, virtual Stoppable26 {         // a flow that is played, size 0x90
    Playing26(const std::shared_ptr<Flow26>& flow, const std::shared_ptr<Speaker26>& speaker) : mFlow(flow), mSpeaker(speaker) {}
    ~Playing26() override;
    engine::SignalBase<void(Tag26)>::State& ended() override;
    bool hasEnded() const override;
    void stop() override;
    void cancel();                                                  // 0x081f2b0
    bool isStopped() const override;
    std::shared_ptr<Step26> run();
    Signal26 mEnded;                                                // 0x08
    std::shared_ptr<Flow26> mFlow;                                  // 0x60
    std::shared_ptr<Speaker26> mSpeaker;                            // 0x70
    bool mIsStopped = false;                                        // 0x80
};
struct Shown26 {                                                    // guess: something that is only on while a flow is played
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
#undef V
    virtual void onActiveChanged();                                 // 0x50
    enum : unsigned { cIsActive = 1, cActive = 0x17, cDead = 0x40000000 };
    bool isActive() const { return (mFlags & (cDead | cActive)) == cActive; }
    void setActive(bool active) noexcept {                          // as in lib/behavior.h
        bool was = isActive();
        if (active) mFlags |= cIsActive;
        else mFlags &= ~cIsActive;
        bool now = isActive();
        if (was != now) onActiveChanged();
    }
    bool isDead() const { return mFlags & cDead; }
    char _8[0x38];
    unsigned mFlags;                                                // 0x40
};
struct Flows26 {                                                    // the same object as SoundManager, 0x1e0 bytes
    Flows26();                                                      // 0x081c100
    static void destroy(Flows26* p);                                // 0x081c430
    static Flows26& instance() {
        if (!sInstance) {
            sInstance.reset(new Flows26);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    static std::unique_ptr<Flows26, void (*)(Flows26*)> sInstance;  // 0x1cb24d8
    char _0[0x28];
    Signal26 mStarted;                                              // 0x28
    Signal26 mAllEnded;                                             // 0x80
    Signal26 m0d8;
    Signal26 mOneEnded;                                             // 0x130
    std::shared_ptr<Shown26> mShown;                                // 0x188
    std::shared_ptr<Shown26> mOther;                                // 0x198
    std::deque<std::shared_ptr<Playing26>> mPlaying;                // 0x1a8
    bool mStopAll;                                                  // 0x1d8
};
struct RunScript26 {
    std::shared_ptr<Flow26> mFlow; Context26* mContext; const std::shared_ptr<Speaker26> mSpeaker;
    void operator()(Step26*) const;
};
struct ScriptOver26 { std::shared_ptr<Flow26> mFlow; void operator()(Tag26) const; };
struct TellOver26 { Playing26* mPlaying; void operator()(Tag26) const; };
inline void whenStepOver26(std::shared_ptr<Endable26> w, Next26 f) {
    if (w) {
        if (!w->ended().mSignal->connect(f)) Queue26::instance().add(f);
    } else {
        Queue26::instance().add(f);
    }
}
inline std::shared_ptr<Step26> afterFirst26(const std::shared_ptr<First26>& first, StepFunction26 f) {
    std::shared_ptr<Chain26> chain = chainOf26(f);
    chain->start(first);
    return chain;
}
inline std::shared_ptr<Step26> Flow26::start(Context26* context, const std::shared_ptr<Speaker26>& speaker) {
    std::shared_ptr<Flow26> self = shared_from_this();
    mScript->reset();
    mActors.take(mScript);
    for (auto& entry : self->mTalkers) {
        entry.second.mTalker = entry.second.mKept.lock();
        if (!entry.second.mTalker) return nullptr;
    }
    if (mFirst) {
        mRunning = afterFirst26(mFirst(), RunScript26{self, context, speaker});
        mFirst = nullptr;
    } else {
        mRunning = partOf26(mScript.get(), context, speaker);
    }
    whenStepOver26(mRunning, ScriptOver26{self});
    return mRunning;
}
// family 0x081fd20 _ZN5flows9Playing263runEv
__attribute__((noinline)) std::shared_ptr<Step26> Playing26::run() {
    Players26& players = Players26::instance();
    Flows26& flows = Flows26::instance();
    if (mIsStopped) {
        mEnded(Tag26());
        return nullptr;
    }
    flows.m0d8(Tag26());
    mFlow->startWith(waitAtStart26);
    std::shared_ptr<Step26> running;
    try {
        running = mFlow->start(players.context(), mSpeaker);
    } catch (const std::exception&) {
        mEnded(Tag26());
        return nullptr;
    }
    whenStepOver26(running, TellOver26{this});
    return running;
}
USED void useRun26(Playing26& p, const StepFunction26& f, const std::shared_ptr<Script26>& s, const std::shared_ptr<Speaker26>& w) { p.run(); p.run(); chainOf26(f); partOf26(s.get(), nullptr, w); }
}
