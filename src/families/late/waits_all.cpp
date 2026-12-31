// Waits for everything in a set and is told of each end. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#include <unordered_set>
#define USED __attribute__((used))

namespace all {
template <int N> struct Tag {};
template <class T> MAKER std::shared_ptr<T> selfOf(const std::weak_ptr<T>& p) { return p.lock(); }
struct Done { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void run(); };
}
// ---- one number for each function
namespace all {
struct Waits90 {
    virtual ~Waits90();
    std::weak_ptr<Waits90> mSelf;                                   // 0x8
    std::unordered_set<std::shared_ptr<After<Tag<90>>::Ending>> mWaits;       // 0x18
    size_t mLeft;                                                   // 0x40, guess: how many are not over
    Done mDone;                                                     // 0x48
    void start();
};
struct OneOver90 { std::shared_ptr<Waits90> mSelf; void operator()(Tag<90>) const; };
// family 0x0897e20 _ZN3all7Waits905startEv
USED void Waits90::start() {
    std::shared_ptr<Waits90> self = selfOf<Waits90>(mSelf);
    if (!mLeft) {
        (&mDone)->run();
        return;
    }
    for (const auto& w : mWaits) After<Tag<90>>::end(w, OneOver90{self});
}
}
