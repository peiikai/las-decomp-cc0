// Steps that are done one after the other: each gives back something to wait for. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#include <atomic>
#include <deque>
#define USED __attribute__((used))

namespace chain {
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Wait : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending {};
struct Done { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void run(); char _8[0x50]; };
template <int N> struct Steps : std::deque<std::function<std::shared_ptr<Wait<N>>()>> { MAKER void clearAll() { this->clear(); } };       // 0x07e5f00
}
// ---- one number for each function
namespace chain {
struct Chain91 : std::enable_shared_from_this<Chain91> {
    virtual ~Chain91();
    Steps<91> mSteps;                                               // 0x18
    std::shared_ptr<Wait<91>> mNow;                                 // 0x48
    Done mDone;                                                     // 0x58
    std::atomic<bool> mStopped;                                     // 0xb0
    void finish() { mSteps.clearAll(); mNow = nullptr; (&mDone)->run(); }
    void next();
};
struct OneOver91 { std::shared_ptr<Chain91> mSelf; void operator()(Tag<91>) const; };
// family 0x07e6750 _ZN5chain7Chain914nextEv
USED void Chain91::next() {
    if (mSteps.empty() || mStopped.load(std::memory_order_acquire)) {
        finish();
        return;
    }
    std::function<std::shared_ptr<Wait<91>>()> step = mSteps.front();
    mSteps.pop_front();
    mNow = step();
    if (!mNow) {
        finish();
        return;
    }
    std::shared_ptr<Chain91> self = shared_from_this();
    After<Tag<91>>::end(mNow, OneOver91{self});
}
}
