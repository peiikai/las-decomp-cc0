// The start of the rumble of the controllers: its thread, its free channels and its file. Names are guesses; the text is from the game.
// build: lto
#include "engine/WorkQueue.h"
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace nn {
struct TimeSpan { long mNanoSeconds; };
namespace os {
struct TimerEventType { char _0[0x44]; };                           // the size is a guess
enum EventClearMode { EventClearMode_ManualClear, EventClearMode_AutoClear };
void InitializeTimerEvent(TimerEventType* event, EventClearMode mode);
void StartPeriodicTimerEvent(TimerEventType* event, TimeSpan first, TimeSpan interval);
}
}

namespace act {
struct RumbleData; struct RumbleRequest;
struct Handle { std::shared_ptr<RumbleData> mData; std::shared_ptr<RumbleRequest> mRequest; explicit operator bool() const { return mData || mRequest; } };
struct Loader {                                                     // ResourceLoader once more, with run counts of its own
    Loader();                                                       // 0x0fb9660
    static Loader* instance() {
        if (!sInstance) sInstance = new Loader;
        return sInstance;
    }
    void find(NOESCAPE Handle* out, const Name& path);
    MAKER Handle request(const Name& path) { Handle handle; find(&handle, path); return handle; }        // 0x0fbbe50
    char _0[0x4b8];
    static Loader* sInstance;                                       // 0x1cc6db8
};
struct Rumble {
    struct Channel { char _0[0x100]; };
    void start();
    char _0[0xf0];
    Channel mChannels[5];                                           // 0x0f0
    std::vector<Channel*> mFree;                                    // 0x5f0
    std::vector<Channel*> mPlaying;                                 // 0x608: guess
    char _620[0x750 - 0x620];
    engine::ThreadPool mPool;                                       // 0x750
    Handle mFile;                                                   // 0x7c8
    nn::os::TimerEventType mTimer;                                  // 0x7e8
    bool mIsLoaded, mRuns;                                          // 0x82c
};
struct Work { Rumble* mThis; void operator()() const; };
extern Rumble gRumble;                                              // 0x1cb1a60
extern __attribute__((visibility("default"))) const nn::TimeSpan cInterval;       // *0x1c93f50
// family 0x0883170 _ZN6engine10ThreadPool7enqueueIN3act4WorkEEENSt3__16futureIvEEOT_
// family 0x08834e0 _ZNSt3__110shared_ptrINS_13packaged_taskIFvvEEEE11make_sharedIJNS_6__bindIN3act4WorkEJEEEEEES4_DpOT_
// family 0x08835a0 _ZNSt3__15dequeINS_8functionIFvvEEENS_9allocatorIS3_EEE12emplace_backIJZN6engine10ThreadPool7enqueueIN3act4WorkEEENS_6futureIvEEOT_EUlvE_EEEvDpOT_
// family 0x0882e20 _ZN3act6Rumble5startEv
// family 0x0883380 _ZNSt3__16vectorIPN3act6Rumble7ChannelENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_
__attribute__((noinline)) void Rumble::start() {
    mRuns = true;
    nn::os::InitializeTimerEvent(&mTimer, nn::os::EventClearMode_AutoClear);
    mPool.enqueue(Work{this});
    nn::os::StartPeriodicTimerEvent(&mTimer, cInterval, cInterval);

    mFree.clear(); mPlaying.clear();
    for (int i = 0; i < 5; i++) mFree.push_back(&mChannels[i]);
    mFile = Loader::instance()->request(Name("vibration/vibration.vibs", 24));
    if (mFile) mIsLoaded = true;
}
USED void otherQueue(std::deque<std::function<void()>>& queue, const std::function<void()>& f) { queue.push_back(f); queue.push_back(f); queue.emplace_back(); }
USED void otherUses(Handle* file, const Name& path, Rumble::Channel* c) { gRumble.start(); gRumble.start(); *file = Loader::instance()->request(path); gRumble.mFree.push_back(c + 1); gRumble.mFree.push_back(c + 2); gRumble.mPool.enqueue(Work{&gRumble}); gRumble.mPool.enqueue(Work{&gRumble}); }
}
