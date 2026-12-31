#pragma once
// Work that is handed from one thread to another. WorkQueue belongs to one thread, which does the work itself while it
// waits; ThreadPool has threads of its own that take whatever comes. All names are ours.
// ThreadPool looks like the well-known small thread pool class of that name; its error text is Japanese in the game.
#pragma GCC visibility push(default)    // <future> does not accept the hidden default of prefix.h, and has to come first
#include <future>
#pragma GCC visibility pop
#include <condition_variable>
#include <functional>
#include <memory>
#include <mutex>
#include <queue>
#include <stdexcept>
#include <thread>
#include <vector>

namespace engine {

class WorkQueue {                       // size 0x70
public:
    WorkQueue();                        // 0xfd3490
    ~WorkQueue();                       // 0xfd3600
    // Does the oldest piece of work; false if there is none.
    bool runOne();                      // 0xfd36a0

    // The one of the calling thread.
    static WorkQueue& current() {
        thread_local WorkQueue queue;
        return queue;
    }

    template <class Function> void post(Function&& function) {
        auto task = std::make_shared<std::packaged_task<void()>>(std::bind(std::forward<Function>(function)));
        {
            std::lock_guard<std::mutex> lock(mMutex);
            mWork.emplace([task] { (*task)(); });
        }
        mAdded.notify_all();
    }
    void wait() {
        std::unique_lock<std::mutex> lock(mMutex);
        mAdded.wait(lock, [this] { return !mWork.empty(); });
    }

    std::thread::id mThread;
    std::queue<std::function<void()>> mWork;    // +0x08
    std::mutex mMutex;                  // +0x38
    std::condition_variable_any mAdded; // +0x58
};

class ThreadPool {                      // size 0x78
public:
    template <class Function> std::future<void> enqueue(Function&& function) {
        auto task = std::make_shared<std::packaged_task<void()>>(std::bind(std::forward<Function>(function)));
        std::future<void> result = task->get_future();
        {
            std::unique_lock<std::mutex> lock(mMutex);
            if (mStopped) throw std::runtime_error("停止済みのスレッドプールにはタスクをエンキューできません.");
            mWork.emplace([task] { (*task)(); });
        }
        mAdded.notify_one();
        return result;
    }

    std::vector<std::thread> mThreads;
    std::queue<std::function<void()>> mWork;    // +0x18
    std::mutex mMutex;                  // +0x48
    std::condition_variable mAdded;     // +0x68
    bool mStopped;                      // +0x70
};

} // namespace engine
