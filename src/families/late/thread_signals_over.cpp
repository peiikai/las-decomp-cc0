// build: lto
// A signal like the one in thread_signals.cpp; when what it tells about is over, a new function is called at once. Names are guesses.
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
class ThreadSignal11 : public NumberedSignal<11> {
public:
    unsigned connect(const Slot& slot);
    bool mOver;                                                     // 0x58
};
// family 0x013e340 _ZN6engine14ThreadSignal117connectERKNSt3__18functionIFNS_7NothingILi11EEEvEEE
USED unsigned ThreadSignal11::connect(const Slot& slot) {
    if (mOver) {
        slot();
        return 0;
    }
    WorkQueue* queue = &WorkQueue::current();
    return connectHere([slot, queue] { later<11>(queue, slot); return Nothing<11>(); });
}
}
