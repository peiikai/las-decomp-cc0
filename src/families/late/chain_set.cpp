// Goes on when the given thing is over (chain_next.cpp). Names are guesses.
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
}
// ---- one number for each function
namespace chain {
struct Chain92 : std::enable_shared_from_this<Chain92> {
    virtual ~Chain92();
    char _18[0x48 - 0x18];
    std::shared_ptr<Wait<92>> mNow;                                 // 0x48
    void set(const std::shared_ptr<Wait<92>>& wait);
};
struct OneOver92 { std::shared_ptr<Chain92> mSelf; void operator()(Tag<92>) const; };
// family 0x07e6040 _ZN5chain7Chain923setERKNSt3__110shared_ptrINS_4WaitILi92EEEEE
USED void Chain92::set(const std::shared_ptr<Wait<92>>& wait) {
    mNow = wait;
    std::shared_ptr<Chain92> self = shared_from_this();
    After<Tag<92>>::end(wait, OneOver92{self});
}
}
