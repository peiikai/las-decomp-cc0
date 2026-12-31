// build: lto
// Work that one thread leaves for another.
#include "engine/WorkQueue.h"

namespace engine {

// 0x0fd3490 _ZN6engine9WorkQueueC2Ev
__attribute__((used)) WorkQueue::WorkQueue() : mThread(std::this_thread::get_id()) {}

// 0x0fd3600 _ZN6engine9WorkQueueD2Ev
__attribute__((used)) WorkQueue::~WorkQueue() {
    while (runOne()) {}
}

// 0x0fd36a0 _ZN6engine9WorkQueue6runOneEv
__attribute__((noinline)) bool WorkQueue::runOne() {
    std::function<void()> work;
    {
        std::lock_guard<std::mutex> lock(mMutex);
        if (mWork.empty()) return false;
        work = std::move(mWork.front());
        mWork.pop();
    }
    work();
    return true;
}

} // namespace engine
