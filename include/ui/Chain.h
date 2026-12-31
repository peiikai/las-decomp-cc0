// A chain of steps: each step is a function that is called when the one before is over. Everything has a number (N), because the callers in
// the game have run counts of their own. Include "actor/std.h" and "actor/Factory.h" first. Names are guesses.
#pragma once
#include <deque>
#include "engine/Signal.h"
#include "ui/After.h"
namespace chain {
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Quiet : After<Tag<N>>::Ending {};
template <int N> struct Sound : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending {};
template <int N> struct Sounds {                                    // the SoundManager of actor/Event.h
    Sounds();                                                       // 0x081c100
    static void destroy(Sounds* p);                                 // 0x081c430
    static Sounds& instance() {
        if (!sInstance) {
            sInstance.reset(new Sounds);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    std::shared_ptr<Sound<N>> current() const {
        if (mPlaying.empty()) return {};
        return mPlaying.front();
    }
    char _0[0x1a8];
    std::deque<std::shared_ptr<Sound<N>>> mPlaying;                 // 0x1a8
    char _1d8[8];
    static std::unique_ptr<Sounds, void (*)(Sounds*)> sInstance;    // 0x1cb24d8
};
template <int N> struct Opened : After<Tag<N>>::Ending {};
template <int N> struct OpenedScreen : Opened<N> {};
template <int N> struct ScreensOf {
    ScreensOf();                                                    // 0x0ecc6e0
    ~ScreensOf();                                                   // 0x0ec04b0
    static ScreensOf& instance() {
        static ScreensOf screens;                                   // 0x1c971c0
        return screens;
    }
    MAKER std::shared_ptr<OpenedScreen<N>> open(int kind) { std::shared_ptr<OpenedScreen<N>> made; openInto(&made, kind); return made; }       // 0x0ed9c00
    void openInto(NOESCAPE std::shared_ptr<OpenedScreen<N>>* out, int kind);
    char _0[0x980];
};
template <int N> struct First;                                      // what the chain waits for first
template <int N> std::shared_ptr<First<N>> newFirst();
template <int N> void setFirst(First<N>* out, Opened<N>* w, const std::function<void()>& f);
template <int N> MAKER std::shared_ptr<First<N>> afterwards(std::shared_ptr<Opened<N>> w, std::function<void()> f) {                  // 0x07e57a0, body not written here
    std::shared_ptr<First<N>> made = newFirst<N>();
    setFirst(made.get(), w.get(), f);
    return made;
}
template <int N, class F> inline std::shared_ptr<First<N>> openScreen(int kind, F f) { return afterwards<N>(ScreensOf<N>::instance().open(kind), f); }
template <int N> using Step = std::function<void(Tag<N>)>;
template <int N> struct Steps {
    MAKER void push(Step<N>&& f) { mQueue.push_back(std::move(f)); }                                       // 0x07e57e0
    std::deque<Step<N>> mQueue;
};
template <int N> struct Over : engine::Signal<void(Tag<N>)> {       // engine/Signal.h, thread_signals_over.cpp
    Over() : engine::Signal<void(Tag<N>)>(engine::Signal<void(Tag<N>)>::cMode_Once), mOver(false) {}
    unsigned connect(const std::function<void(Tag<N>)>& slot);
    bool mOver;                                                     // 0x58
};
template <int N> struct Links {
    virtual ~Links() {}
    virtual void v2(); virtual void v3();
};
template <int N> struct Chain : Links<N>, std::enable_shared_from_this<Chain<N>>, virtual After<Tag<N>>::Ending {
    template <class... F> explicit Chain(Step<N> f, F... rest) { add(f, rest...); }                       // with one step: 0x098f910
    void add() {}
    template <class... F> void add(Step<N> f, F... rest) {
        mSteps.push(std::move(f));
        add(rest...);
    }
    void setNow(const std::shared_ptr<First<N>>& wait);
    MAKER void set(NOESCAPE const std::shared_ptr<First<N>>& wait) { setNow(wait); }                       // 0x07e6040
    typename After<Tag<N>>::EndSignal& ended() override;
    bool isOver() override;
    Steps<N> mSteps;                                                // 0x18
    std::shared_ptr<First<N>> mNow;                                 // 0x48
    Over<N> mOver;                                                  // 0x58
};
template <int N, class... F> inline std::shared_ptr<Links<N>> next(const std::shared_ptr<First<N>>& first, Step<N> f, F... rest) {
    std::shared_ptr<Chain<N>> made = std::make_shared<Chain<N>>(f, rest...);
    made->set(first);
    return made;
}
}
