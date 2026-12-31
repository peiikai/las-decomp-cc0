// The layers of the user interface and the way to wait for one. All names are guesses; offsets are from the game.
// Include "actor/std.h" first.
#pragma once
#include <list>
#include <mutex>
#include "actor/Event.h"

// Functions that are called later, one queue for each thread.
struct LaterQueue {
    LaterQueue();                                                                    // 0x0fd3490
    ~LaterQueue();                                                                   // 0x0fd3600
    static LaterQueue& instance() {
        static thread_local LaterQueue queue;
        return queue;
    }
    __attribute__((noinline)) void add(const std::function<void()>& f) { addJob(f); }        // 0x003cc80, body not written here
    void addJob(const std::function<void()>& f);
    char _0[0x100];
};

// Something that ends at some time. Calls a function then, or soon if there is nothing left to wait for.
struct Listeners { virtual ~Listeners(); virtual void v2(); virtual void v3(); virtual int add(const std::function<void()>& f); };
struct Signal { void* _0; Listeners* mListeners; };
struct Waitable { virtual ~Waitable(); virtual Signal& ended(); };
inline void whenEnded(std::shared_ptr<Waitable> w, std::function<void()> f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}

struct BossBar {                                 // the name and the energy of a boss
    void setBoss(unsigned short id);             // 0x0f41460
    void show();                                 // 0x0f413a0
    void hide();                                 // 0x0f41400
};
struct Layer : Object {                          // guess: a layer is an object
    virtual int id();                            // vtable 0x60
};

namespace per { struct BossLayer; }              // the type checks and pointers of a layer are compiled again in every file
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::BossLayer>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // 0x016ef10
}}
namespace per {
struct BossLayer : Layer { static const int cId = 33; char _44[0x78 - 0x44]; BossBar mBar; };

// A layer that nobody else can use for as long as this exists.
struct LockedLayer {
    LockedLayer(std::recursive_mutex& m, const std::shared_ptr<BossLayer>& layer) : mLock(m), mLayer(layer) {}
    LockedLayer(LockedLayer&&) = default;
    virtual ~LockedLayer() {}                    // 0x016ef70
    std::unique_lock<std::recursive_mutex> mLock;        // 0x08
    std::shared_ptr<BossLayer> mLayer;                   // 0x18
};
}

struct OpenedLayer : Waitable {};                // guess: a type of its own, its destructor has other counts

struct UiManager {
    UiManager();                                 // 0x0ecc6e0
    ~UiManager();                                // 0x0ec04b0
    static UiManager& instance() {
        static UiManager manager;                // 0x1c971c0
        return manager;
    }
    __attribute__((noinline)) std::shared_ptr<OpenedLayer> open(int id) {                       // 0x0ed9c00, body not written here
        std::shared_ptr<OpenedLayer> made;
        openInto(&made, id);
        return made;
    }
    void openInto(std::shared_ptr<OpenedLayer>* out, int id);
    char _0[0x950];
    std::list<std::shared_ptr<Layer>> mLayers;   // 0x950
};
struct UiShared {                                // guess: what the threads share
    UiShared();                                  // 0x10db7f0
    ~UiShared();                                 // 0x10db210
    static UiShared& instance() {
        static UiShared shared;                  // 0x1cad7b0
        return shared;
    }
    char _0[0x6f8];
    std::recursive_mutex mMutex;                 // 0x6f8
};

namespace per {
// 0x016ecb0
__attribute__((noinline)) inline LockedLayer lockBossLayer(UiManager& ui) {
    for (const auto& layer : ui.mLayers)
        if (layer->id() == BossLayer::cId) return LockedLayer(UiShared::instance().mMutex, dynamicPointerCast<BossLayer>(layer));
    return LockedLayer(UiShared::instance().mMutex, nullptr);
}
}

// Parameters of an event action, read by name.
struct Params {
    const void* mData;
    ~Params() {}
};
int getInt(const Params& p, const Name& name);   // 0x109f860
bool getBool(const Params& p, const Name& name); // 0x109f7b0
