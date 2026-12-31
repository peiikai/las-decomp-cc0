// Steps that are done one after the other: each gives back something to wait for. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#include <deque>
#define USED __attribute__((used))

namespace chain {
template <int N> struct Tag {};
struct Done { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void run(); char _8[0x50]; };
template <int N> struct Steps : std::deque<std::function<std::shared_ptr<typename After<Tag<N>>::Ending>()>> { MAKER void clearAll() { this->clear(); } };       // 0x08627c0
}
// ---- one number for each function
namespace chain {
struct Chain95 : std::enable_shared_from_this<Chain95> {
    virtual ~Chain95();
    Steps<95> mSteps;                                               // 0x18
    Done mDone;                                                     // 0x48
    void finish() { mSteps.clearAll(); (&mDone)->run(); }
    void next();
};
struct OneOver95 { std::shared_ptr<Chain95> mSelf; void operator()(Tag<95>) const; };
// family 0x0862290 _ZN5chain7Chain954nextEv
USED void Chain95::next() {
    if (mSteps.empty()) {
        finish();
        return;
    }
    std::function<std::shared_ptr<After<Tag<95>>::Ending>()> step = mSteps.front();
    mSteps.pop_front();
    std::shared_ptr<After<Tag<95>>::Ending> wait = step();
    if (!wait) {
        finish();
        return;
    }
    std::shared_ptr<Chain95> self = shared_from_this();
    After<Tag<95>>::endOf(wait, OneOver95{self});
}
}
