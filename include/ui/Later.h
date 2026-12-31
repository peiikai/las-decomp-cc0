// Going on when something is over: a second form of `whenEnded` (actor/Ui.h) with other branch counts, and the fades. Names are guesses.
// Include "actor/std.h" first.
#pragma once
#include "actor/Ui.h"
#define NOESCAPE __attribute__((noescape))                          // the real bodies do not keep the address of the result
#define MAKER __attribute__((noinline)) inline

// The classes of actor/Ui.h once more: the callbacks that go through these functions have other branch counts than `std::function<void()>`.
struct Over {};                                                     // not in the game: makes the callback a type of its own
typedef std::function<void(Over)> Next;
struct Endings { virtual ~Endings(); virtual void v2(); virtual void v3(); virtual int add(const Next& f); };
struct EndSignal { void* _0; Endings* mListeners; };
struct Ending { virtual ~Ending(); virtual EndSignal& ended(); virtual bool isOver(); };
struct NextQueue {                                                  // the same object as `LaterQueue`, one for each thread
    NextQueue();                                                    // 0x0fd3490
    ~NextQueue();                                                   // 0x0fd3600
    static NextQueue& instance() {
        static thread_local NextQueue queue;
        return queue;
    }
    MAKER void add(const Next& f) { addJob(f); }                    // 0x003cc80, body not written here
    void addJob(const Next& f);
    char _0[0x100];
};
inline void afterEnd(std::shared_ptr<Ending> w, Next f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) NextQueue::instance().add(f);
    } else {
        NextQueue::instance().add(f);
    }
}

struct Fade1 { virtual ~Fade1(); };
struct Fade2 { virtual ~Fade2(); };
struct Fade : virtual Fade1, virtual Fade2, virtual Ending {        // guess: the picture goes dark or comes back
    static std::shared_ptr<Fade> sCurrent;                          // 0x1cc1818
};
void fadeOutInto(NOESCAPE std::shared_ptr<Fade>* out, unsigned char kind, bool flag);
void fadeOutInto(NOESCAPE std::shared_ptr<Fade>* out, unsigned char kind);
void fadeInInto(NOESCAPE std::shared_ptr<Fade>* out, unsigned char kind, bool flag);
// 0x0e005f0, 0x0e02400, 0x0dfcdc0; bodies not written here
MAKER std::shared_ptr<Fade> fadeOut(unsigned char kind, bool flag) { std::shared_ptr<Fade> made; fadeOutInto(&made, kind, flag); return made; }
MAKER std::shared_ptr<Fade> fadeOut(unsigned char kind) { std::shared_ptr<Fade> made; fadeOutInto(&made, kind); return made; }
MAKER std::shared_ptr<Fade> fadeIn(unsigned char kind, bool flag) { std::shared_ptr<Fade> made; fadeInInto(&made, kind, flag); return made; }

struct Opened : Ending {};                                          // a screen that was opened
struct UiLayer {                                                    // guess: one layer of the user interface
    virtual bool isKindOf(const Type& t) const;                     // 0x00
    virtual ~UiLayer();                                             // 0x08, 0x10
    virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40();
    virtual void v48(); virtual void v50(); virtual void v58();
    virtual int id();                                               // 0x60
    static const Type& type() { return TypeOf<UiLayer>::get(); }    // 0x1cadf70
};
struct Screens {                                                    // the same object as `UiManager` and `ui::Manager`
    Screens();                                                      // 0x0ecc6e0
    ~Screens();                                                     // 0x0ec04b0
    static Screens& instance() {
        static Screens screens;                                     // 0x1c971c0
        return screens;
    }
    MAKER std::shared_ptr<Opened> open(int kind) { std::shared_ptr<Opened> made; openInto(&made, kind); return made; }     // 0x0ed9c00
    void openInto(NOESCAPE std::shared_ptr<Opened>* out, int kind);
    char _0[0x950];
    std::list<std::shared_ptr<UiLayer>> mLayers;                    // 0x950
    char _pad[0x980 - 0x968];
};
// The destructor of the pointer to a layer is written in another file: while this one is compiled it is only a call, and it is
// inlined at link time at the earliest. That is what the game's code looks like.
#define LAYER_POINTER(T) namespace std { inline namespace __1 { template <> shared_ptr<T>::~shared_ptr(); } }
#define LAYER_POINTER_BODY(T, HOW) namespace std { inline namespace __1 { template <> HOW shared_ptr<T>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); } } }
struct UiMutex {                                                    // guess: what the threads share
    UiMutex();                                                      // 0x10db7f0
    ~UiMutex();                                                     // 0x10db210
    static UiMutex& instance() {
        static UiMutex shared;                                      // 0x1cad7b0
        return shared;
    }
    char _0[0x6f8];
    std::recursive_mutex mMutex;                                    // 0x6f8
};
// A layer that nobody else can use for as long as this exists.
template <class T> struct Locked {
    __attribute__((always_inline)) Locked(const std::shared_ptr<T>& layer) : mLock(UiMutex::instance().mMutex), mLayer(layer) {}
    __attribute__((always_inline)) Locked() : mLock(UiMutex::instance().mMutex) {}
    Locked(Locked&&) = default;
    virtual ~Locked() {}
    explicit operator bool() const { return bool(mLayer); }
    std::shared_ptr<T> get() const { return mLayer; }
    std::unique_lock<std::recursive_mutex> mLock;                   // 0x08
    std::shared_ptr<T> mLayer;                                      // 0x18
};
template <class T> T* layerCast(UiLayer* p, const Type& t) {        // the game does not check for T itself
    return p && p->isKindOf(t) ? static_cast<T*>(p) : nullptr;
}
template <class T> std::shared_ptr<T> layerCast(const std::shared_ptr<UiLayer>& p) {
    T* layer = layerCast<T>(p.get(), UiLayer::type());
    return layer ? std::shared_ptr<T>(p, layer) : std::shared_ptr<T>();
}
template <class T> MAKER Locked<T> lockLayer(Screens& screens, int kind) {    // one copy for each class of layer
    for (const auto& layer : screens.mLayers)
        if (layer->id() == kind) return Locked<T>(layerCast<T>(layer));
    return Locked<T>();
}


struct FadeColour;                                                  // guess
struct FadeColours {                                                // guess: what the fades need, made at first use
    std::shared_ptr<FadeColour> mMain;                              // 0x00
    std::shared_ptr<FadeColour> mSlots[4];                          // 0x10
    unsigned char _50 = 0; bool _51 = false, _52 = false;
    static FadeColours* sInstance;                                  // 0x1cc2c48
    static FadeColours& instance() {
        if (!sInstance) sInstance = new FadeColours;
        return *sInstance;
    }
};
struct FadeBuffer;                                                  // guess: 0x14400 bytes per fade
struct FadeKinds { char _0[0x6580]; std::shared_ptr<char> mBuffers[8]; static FadeKinds sInstance; };       // guess, 0x1cbb1e0
void copyFadeColour(FadeColour* from, char* to);                    // 0x0fd5380
__attribute__((noinline)) inline void setFadeColour(signed char kind, const std::shared_ptr<FadeColour>& colour) {      // 0x0e07520
    if (!colour) return;
    std::shared_ptr<char>& buffer = FadeKinds::sInstance.mBuffers[kind];
    if (!buffer) buffer = std::shared_ptr<char>(new char[0x14400]);
    copyFadeColour(colour.get(), buffer.get());
}
void fadeBackInto(NOESCAPE std::shared_ptr<Ending>* out);
MAKER std::shared_ptr<Ending> fadeBack() { std::shared_ptr<Ending> made; fadeBackInto(&made); return made; }        // 0x0e56780

struct SoundName { const char* mText; size_t mLength; };
void playSound(const SoundName& name, void* handle, float volume, float speed);        // 0x00a57e0
struct Sounds {
    Sounds();                                                       // 0x009d3b0
    ~Sounds();                                                      // 0x009d220
    static Sounds& instance() {
        static Sounds sounds;                                       // 0x1ca1d70, guard 0x1cab240
        return sounds;
    }
    template <size_t N> void play(const char (&name)[N]) { playSound(SoundName{name, N - 1}, nullptr, 1.0f, 1.0f); }
};
