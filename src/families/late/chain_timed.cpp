// Starts something, and has the rest done when a time is over; it all goes on when both are done. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Callbacks.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace timed { template <int N> struct Tag {}; struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); }; }
// ---- one number for each function
namespace timed {
typedef After<Tag<57>>::Ending Ending57;
struct Chain57 : virtual Base1, virtual Base2, virtual Ending57 {};
struct Wait57; struct Owner57; struct Other57; struct Started57;
typedef std::function<std::shared_ptr<Started57>()> Start57;
struct Copied57 { Copied57(const Copied57&) {} };
struct Info57 : Copied57 { int _0, _4, _8; bool _c, _d, _e; };          // guess: something in it is copied by a constructor, so its last byte stays
struct Step57 {};
struct Then57 {
    std::shared_ptr<Owner57> mOwner; Info57 mInfo; FixedName<0x40> mName; Start57 mStart;           // 0x00, 0x10, 0x20, 0x70
    std::shared_ptr<Started57> mStarted; std::shared_ptr<Other57> mOther;                           // 0xa0, 0xb0
    void operator()(Step57) const;
    INL Then57(const std::shared_ptr<Owner57>& owner, const Info57& info, const FixedName<0x40>& name, const Start57& start, const std::shared_ptr<Started57>& started, const std::shared_ptr<Other57>& other)
        : mOwner(owner), mInfo(info), mName(name), mStart(start), mStarted(started), mOther(other) {}
    INL Then57(const Then57&) = default; INL Then57(Then57&&) = default;
};
struct Over57 { std::shared_ptr<Started57> mStarted; void operator()(Tag<57>) const; };
void waitInto57(NOESCAPE std::shared_ptr<Wait57>* out, float seconds);
MAKER std::shared_ptr<Wait57> wait57(float seconds) { std::shared_ptr<Wait57> made; waitInto57(&made, seconds); return made; }       // 0x07f3c90
void chainInto57(NOESCAPE std::shared_ptr<Chain57>* out, const std::shared_ptr<Wait57>& wait, const std::function<void(Step57)>& f, NOESCAPE const std::shared_ptr<Started57>& s);
MAKER std::shared_ptr<Chain57> chain57(const std::shared_ptr<Wait57>& wait, const std::function<void(Step57)>& f, std::shared_ptr<Started57> s) {          // 0x0d74c40
    std::shared_ptr<Chain57> made; chainInto57(&made, wait, f, s); return made;
}
struct Timed57 {
    std::shared_ptr<Started57> start() const {
        if (!mStart) return std::shared_ptr<Started57>();
        return mStart();
    }
    std::shared_ptr<Owner57> mOwner; Info57 mInfo; FixedName<0x40> mName; Start57 mStart;           // 0x00, 0x10, 0x20, 0x70
    float mSeconds;                                                  // 0xa0
    std::shared_ptr<Other57> mOther;                                 // 0xa8
};
// family 0x0d741d0 _ZN5timed7start57ERKNS_7Timed57E
MAKER std::shared_ptr<Chain57> start57(const Timed57& t) {
    std::shared_ptr<Started57> started = t.start();
    std::shared_ptr<Chain57> chain = chain57(wait57(t.mSeconds), Then57(t.mOwner, t.mInfo, t.mName, t.mStart, started, t.mOther), started);
    After<Tag<57>>::end(chain, Over57{started});
    return chain;
}
USED void use57(const Timed57& t, const std::shared_ptr<Wait57>& w, const std::function<void(Step57)>& f, const std::shared_ptr<Started57>& s, const Then57& n) { std::function<void(Step57)> g = n; start57(t); start57(t); wait57(0); chain57(w, g, s); }
}
