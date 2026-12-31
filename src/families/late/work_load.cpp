// Waits until everything has loaded and does the work of this thread meanwhile. Names are guesses.
// build: lto ../lib/types.cpp
#include <atomic>
#include "actor/std.h"
#include "engine/WorkQueue.h"
#include "engine/Signal.h"
#include "ui/After.h"
#include "ui/WorkHere.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace works {
struct Wake52 { void operator()() const {} };
struct Load52 {
    void wait();
    char _0[0x48];
    engine::SignalBase<void()>* signal() { return reinterpret_cast<engine::SignalBase<void()>*>(_48); }
    void* _48[6];
    std::atomic<int> mCount;                                        // 0x78: what is still to be loaded
};
// family 0x003dc20 _ZN5works6Load524waitEv
USED void Load52::wait() {
    if (!mCount) return;
    signal()->connect(Wake52());
    while (mCount) {
        engine::WorkQueue& queue = engine::WorkQueue::current();
        queue.wait();
        workOn<52>(queue);
    }
}
}
