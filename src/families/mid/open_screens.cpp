// Opens a screen, goes on when it is there, and waits for the sound that plays now. Names are guesses.
// build: lto ../lib/types.cpp
#include <deque>
#include "actor/Factory.h"
#include "actor/std.h"
#include "ui/Later.h"

namespace per {
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Quiet { virtual ~Quiet(); virtual Signal& ended(); };              // Waitable (actor/Ui.h) with run counts of its own
template <int N> struct Sound : virtual Base1, virtual Base2, virtual Quiet<N> {};
template <int N> struct Sounds {                 // the SoundManager of actor/Event.h
    Sounds();                                    // 0x081c100
    static void destroy(Sounds* p);              // 0x081c430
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
    std::deque<std::shared_ptr<Sound<N>>> mPlaying;                  // 0x1a8
    char _1d8[8];
    static std::unique_ptr<Sounds, void (*)(Sounds*)> sInstance;     // 0x1cb24d8
};
template <int N> inline void whenQuiet(std::shared_ptr<Quiet<N>> w, std::function<void()> f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}
template <int N> struct Over { virtual ~Over(); };
template <int N> struct Opening : Over<N> {};     // Screens and Opened of ui/Later.h with run counts of their own
template <int N> struct ScreensOf {
    ScreensOf();                                 // 0x0ecc6e0
    ~ScreensOf();                                // 0x0ec04b0
    static ScreensOf& instance() {
        static ScreensOf screens;                // 0x1c971c0
        return screens;
    }
    MAKER std::shared_ptr<Opening<N>> open(int kind) { std::shared_ptr<Opening<N>> made; openInto(&made, kind); return made; }     // 0x0ed9c00
    void openInto(NOESCAPE std::shared_ptr<Opening<N>>* out, int kind);
    char _0[0x980];
};
template <int N> struct Step;                    // what is still to be done
template <int N> struct Screen;
struct Nothing1 { void operator()() const; }; struct Nothing2 { void operator()(void*) const; }; struct Nothing3 { void operator()() const; };

template <int N> std::shared_ptr<Step<N>> newStep();
template <int N> void addStep(Step<N>* out, Over<N>* w, const std::function<void()>& f);
template <int N> void addNext(std::shared_ptr<Screen<N>>* out, const std::shared_ptr<Step<N>>& first, const std::function<void(Step<N>*)>& f);
// 0x07e57a0, 0x098f580; bodies not written here
template <int N> __attribute__((noinline)) std::shared_ptr<Step<N>> afterwards(std::shared_ptr<Over<N>> w, std::function<void()> f) {
    std::shared_ptr<Step<N>> made = newStep<N>();
    addStep(made.get(), w.get(), f);
    return made;
}
template <int N> __attribute__((noinline)) std::shared_ptr<Screen<N>> next(const std::shared_ptr<Step<N>>& first, std::function<void(Step<N>*)> f) {
    std::shared_ptr<Screen<N>> made;
    addNext(&made, first, f);
    return made;
}
template <int N, int cScreen> __attribute__((noinline)) std::shared_ptr<Screen<N>> openScreen() {
    std::shared_ptr<Step<N>> opened = afterwards<N>(ScreensOf<N>::instance().open(cScreen), Nothing1());
    std::shared_ptr<Screen<N>> made = next<N>(opened, Nothing2());
    whenQuiet<N>(Sounds<N>::instance().current(), Nothing3());
    return made;
}
template <int N, int cScreen> __attribute__((used)) void useScreen(ScreensOf<N>& other, int kind) { openScreen<N, cScreen>(); openScreen<N, cScreen>(); other.open(kind); }
template void useScreen<1, 24>(ScreensOf<1>&, int);
template void useScreen<2, 25>(ScreensOf<2>&, int);
template void useScreen<3, 23>(ScreensOf<3>&, int);
}
// family 0x098ef30 _ZN3per10openScreenILi1ELi24EEENSt3__110shared_ptrINS_6ScreenIXT_EEEEEv
// family 0x0a96640 _ZN3per10openScreenILi2ELi25EEENSt3__110shared_ptrINS_6ScreenIXT_EEEEEv
// family 0x0b3ca20 _ZN3per10openScreenILi3ELi23EEENSt3__110shared_ptrINS_6ScreenIXT_EEEEEv
