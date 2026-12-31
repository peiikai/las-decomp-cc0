// build: lto
// Signals whose functions are called on the thread that connected them: each function is wrapped into one that
// puts it into the queue of that thread. Names are guesses.
#include <atomic>
#include <functional>
#include <map>
#include <mutex>
#include "engine/WorkQueue.h"
#define USED __attribute__((used))

namespace engine {
// The class Signal (engine/Signal.h) with a number, so that every signal has run counts of its own.
template <int N> struct Nothing {};
template <int N> class NumberedSignal {
public:
    using Slot = std::function<Nothing<N>()>;
    virtual ~NumberedSignal();
    virtual void clear();
    virtual bool isUsed() const noexcept;
    unsigned connectHere(const Slot& slot) {
        std::lock_guard<std::recursive_mutex> lock(mMutex);
        if (!isUsed()) return 0;
        unsigned id = mNextId++;
        mSlots.emplace(id, slot);
        return id;
    }
    void* mState[2];                                                // 0x08
    std::map<unsigned, Slot> mSlots;                                // 0x18
    std::atomic<unsigned> mNextId;                                  // 0x30
    int mMode;                                                      // 0x34
    std::recursive_mutex mMutex;                                    // 0x38
};
template <int N> void later(WorkQueue* queue, const std::function<Nothing<N>()>& f);
}
// ---- one number for each function
namespace engine {
class ThreadSignal10 : public NumberedSignal<10> {
public:
    unsigned connect(const Slot& slot);
};
// family 0x00b1730 _ZN6engine14ThreadSignal107connectERKNSt3__18functionIFNS_7NothingILi10EEEvEEE
USED unsigned ThreadSignal10::connect(const Slot& slot) {
    WorkQueue* queue = &WorkQueue::current();
    return connectHere([slot, queue] { later<10>(queue, slot); return Nothing<10>(); });
}
}
