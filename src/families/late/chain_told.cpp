// Is told when something is over. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace chain { template <int N> struct Tag {}; }
// ---- one number for each function
namespace chain {
struct Told93 : std::enable_shared_from_this<Told93> {
    virtual ~Told93();
    void waitFor(const std::shared_ptr<After<Tag<93>>::Ending>& wait);
};
struct OneOver93 { std::shared_ptr<Told93> mSelf; void operator()(Tag<93>) const; };
// family 0x0861da0 _ZN5chain6Told937waitForERKNSt3__110shared_ptrIN5AfterINS_3TagILi93EEEE6EndingEEE
USED void Told93::waitFor(const std::shared_ptr<After<Tag<93>>::Ending>& wait) {
    std::shared_ptr<Told93> self = shared_from_this();
    After<Tag<93>>::endOf(wait, OneOver93{self});
}
}
