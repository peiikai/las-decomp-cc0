// build: lto
// A queue of jobs for things that are loaded; stopping one takes it off again.
#include <algorithm>
#include <cstddef>
#include <deque>
#include <memory>
#include <mutex>
#include <set>
#include <unordered_set>
#define USED __attribute__((used, noinline))

namespace per {
struct Bundle;
struct Loadable;
struct Part {                                                       // a piece of a loaded file and what keeps it
    Part() : mData(nullptr), mSize(0) {}
    Part(const Part&) = default;
    Part(Part&& other) noexcept : mBundle(std::move(other.mBundle)), mData(other.mData), mSize(other.mSize) { other.mBundle.reset(); other.mData = nullptr; other.mSize = 0; }
    std::shared_ptr<Bundle> mBundle; const void* mData; size_t mSize;
};
struct Job {                                                        // 0x40 bytes
    enum Kind { cStart, cStop };
    bool operator<(const Job& other) const { return mOrder < other.mOrder; }
    Kind mKind; Part mPart; std::shared_ptr<Loadable> mTarget; int mOrder;
};
struct Worker { void operator()(const Part& part) { drop(part); } virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void drop(const Part& part); };
// Guess: the names; the mutex is a recursive one by its import.
struct JobQueue {
    typedef std::multiset<Job> Running;
    void stop(const std::shared_ptr<Loadable>& target);
    __attribute__((noinline)) Running::iterator find(const std::shared_ptr<Loadable>& target) {
        return std::find_if(mRunning.begin(), mRunning.end(), [&target](Job job) { return job.mTarget == target; });
    }
    Running mRunning;                                               // 0x00
    std::deque<Job> mWaiting;                                       // 0x18
    std::unordered_set<Loadable*> mTargets;                         // 0x48
    std::recursive_mutex mMutex;                                    // 0x70
    int mBusy;                                                      // 0x90
    char _94[0xf0 - 0x94];
    Worker mWorker;                                                 // 0xf0
    char _f8[0x50];
    bool mIsPaused;                                                 // 0x148
};
// OPEN 0x0fd17b0 _ZN3per8JobQueue4stopERKNSt3__110shared_ptrINS_8LoadableEEE
USED void JobQueue::stop(const std::shared_ptr<Loadable>& target) {
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    if (!target || mTargets.find(target.get()) == mTargets.end()) return;
    mTargets.erase(target.get());
    if (mIsPaused || mBusy > 0) {
        Job job;
        job.mKind = Job::cStop;
        job.mTarget = target;
        job.mOrder = 0;
        mWaiting.push_back(std::move(job));
    } else {
        auto job = find(target);
        if (job != mRunning.end()) {
            mWorker(job->mPart);
            mRunning.erase(job);
        }
    }
}
// Not in the game: keeps the helpers out of line.
USED void otherUses(JobQueue* q, JobQueue* r, const std::shared_ptr<Loadable>& t, Job& a, JobQueue::Running::iterator* next) {
    *next = r->mRunning.erase(r->find(t));
    r->mWaiting.push_back(std::move(a));
    if (q->mTargets.find(t.get()) != q->mTargets.end()) q->mIsPaused = true;
}
}
// family 0x0fd1b00 _ZN3per8JobQueue4findERKNSt3__110shared_ptrINS_8LoadableEEE
// family 0x0fd1c80 _ZNSt3__16__treeIN3per3JobENS_4lessIS2_EENS_9allocatorIS2_EEE5eraseENS_21__tree_const_iteratorIS2_PNS_11__tree_nodeIS2_PvEElEE
