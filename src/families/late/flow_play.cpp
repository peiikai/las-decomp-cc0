// Plays a running flow of an event file: puts it at the end of the ones that wait, starts it if it is alone, and goes on when it is over.
// The classes are the ones of ui/FlowRun.h, here with their members. Names are guesses.
// build: lto ../lib/types.cpp
#include <atomic>
#include <deque>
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
struct Tag24 {};                                                    // a type of its own for the callbacks, they ran differently often
typedef std::function<void(Tag24)> Next24;
struct Queue24 {                                                    // one for each thread
    Queue24();                                                      // 0x0fd3490
    ~Queue24();                                                     // 0x0fd3600
    static Queue24& instance() {
        static thread_local Queue24 queue;
        return queue;
    }
    MAKER void add(const Next24& f) { addJob(f); }                  // 0x003cc80, body not written here
    void addJob(const Next24& f);
    bool runOne();                                                  // 0x0fd36a0
    void runAll() { while (runOne()) {} }
    char _0[0x100];
};
struct Player24 { char _0[0x3f8]; unsigned char mState; };          // guess
struct Link24;
void playerInto24(NOESCAPE std::shared_ptr<Player24>* out, Link24* link);
MAKER std::shared_ptr<Player24> playerOf24(Link24* link) { std::shared_ptr<Player24> made; playerInto24(&made, link); return made; }     // 0x001b730
struct Players24 {                                                  // PlayerManager once more, with run counts of its own
    Players24();                                                    // 0x0007370
    static void destroy(Players24* p);                              // 0x001bcf0
    static Players24& instance() {
        if (!sInstance) {
            sInstance.reset(new Players24);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x4a8];
    Link24* mPlayer;                                                // 0x4a8, guess
    char _4b0[0x6c0 - 0x4b0];
    static std::unique_ptr<Players24, void (*)(Players24*)> sInstance;      // 0x1c97188
};
struct Speaker24;                                                   // guess: who it is about
struct Signal24 : engine::Signal<void(Tag24)> { Signal24() : Signal(cMode_Once) {} };             // has a table of its own
struct Flow24 {                                                     // a running flow of an event file
    void goOn();                                                    // 0x081ba80, guess
    char _0[0x130];
    void* mWaiting;                                                 // 0x130, guess
};
struct Endable24 { virtual ~Endable24() {} virtual engine::SignalBase<void(Tag24)>::State& ended(); virtual bool hasEnded() const; };
struct Stoppable24 { virtual ~Stoppable24() {} virtual void stop(); virtual bool isStopped() const; };
struct Playing24 : virtual Endable24, virtual Stoppable24 {         // a flow that is played, size 0x90
    Playing24(const std::shared_ptr<Flow24>& flow, const std::shared_ptr<Speaker24>& speaker) : mFlow(flow), mSpeaker(speaker) {}
    ~Playing24() override;
    engine::SignalBase<void(Tag24)>::State& ended() override;
    bool hasEnded() const override;
    void stop() override;
    void cancel();                                                  // 0x081f2b0
    bool isStopped() const override;
    void runInto(NOESCAPE std::shared_ptr<Endable24>* out);
    MAKER std::shared_ptr<Endable24> run() { std::shared_ptr<Endable24> made; runInto(&made); return made; }                   // 0x081fd20
    Signal24 mEnded;                                                // 0x08
    std::shared_ptr<Flow24> mFlow;                                  // 0x60
    std::shared_ptr<Speaker24> mSpeaker;                            // 0x70
    bool mIsStopped = false;                                        // 0x80
};
inline void whenOver24(std::shared_ptr<Playing24> w, Next24 f) {
    if (w) {
        if (!w->ended().mSignal->connect(f)) Queue24::instance().add(f);
    } else {
        Queue24::instance().add(f);
    }
}
struct Shown24 {                                                    // guess: something that is only on while a flow is played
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
inline bool isGood24(std::shared_ptr<Shown24> p) { return p && !p->isDead(); }
extern float gStepLength24;                                         // 0x1cacc88, guess
struct Flows24 {                                                    // the same object as SoundManager, 0x1e0 bytes
    std::shared_ptr<Playing24> play(const std::shared_ptr<Flow24>& flow, const std::shared_ptr<Speaker24>& speaker);
    void cancelAll() {
        for (std::shared_ptr<Playing24>& playing : mPlaying) playing->cancel();
        mStopAll = false;
    }
    void over(const std::shared_ptr<Playing24>& ended);
    char _0[0x28];
    Signal24 mStarted;                                              // 0x28
    Signal24 mAllEnded;                                             // 0x80
    Signal24 m0d8;
    Signal24 mOneEnded;                                             // 0x130
    std::shared_ptr<Shown24> mShown;                                // 0x188
    std::shared_ptr<Shown24> mOther;                                // 0x198
    std::deque<std::shared_ptr<Playing24>> mPlaying;                // 0x1a8
    bool mStopAll;                                                  // 0x1d8
};
struct Over24 {                                                     // the next one's turn
    Flows24* mFlows;
    std::shared_ptr<Playing24> mPlaying;
    void operator()(Tag24) const;                                        // 0x0820bc0
};
// family 0x0820bc0 _ZNSt3__110__function6__funcIN5flows6Over24ENS_9allocatorIS3_EEFvNS2_5Tag24EEEclEOS6_
inline void Flows24::over(const std::shared_ptr<Playing24>& ended) {
    std::shared_ptr<Flow24> flow = ended->mFlow;
    mOneEnded(Tag24());
    mPlaying.pop_front();
    if (!ended->mIsStopped && flow->mWaiting) flow->goOn();
    if (mStopAll) {
        cancelAll();
        Queue24::instance().runAll();
    }
    if (mPlaying.empty()) {
        gStepLength24 = 0.5f;
        if (isGood24(mShown)) mShown->setActive(false);
        if (isGood24(mOther)) mOther->setActive(false);
        mAllEnded(Tag24());
    } else {
        mPlaying.front()->run();
    }
}
inline void Over24::operator()(Tag24) const { mFlows->over(mPlaying); }
// family 0x081f310 _ZN5flows7Flows244playERKNSt3__110shared_ptrINS_6Flow24EEERKNS2_INS_9Speaker24EEE
__attribute__((noinline)) std::shared_ptr<Playing24> Flows24::play(const std::shared_ptr<Flow24>& flow, const std::shared_ptr<Speaker24>& speaker) {
    std::shared_ptr<Player24> player = playerOf24(Players24::instance().mPlayer);
    if (!player || player->mState != 1) return {};
    std::shared_ptr<Playing24> made = std::make_shared<Playing24>(flow, speaker);
    mPlaying.push_back(made);
    if (mPlaying.size() <= 1) {
        mStarted(Tag24());
        made->run();
    }
    whenOver24(made, Over24{this, made});
    return made;
}
USED void usePlay24(Flows24& s, const std::shared_ptr<Flow24>& f, const std::shared_ptr<Speaker24>& w, Players24& p) { s.play(f, w); s.play(f, w); playerOf24(p.mPlayer); w.get(); f.get(); s.mPlaying.front()->run(); s.mPlaying.push_back(s.mPlaying.front()); s.mPlaying.push_back(s.mPlaying.front()); }
}
