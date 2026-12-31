// Starts something that needs a model and goes on when the model is loaded. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace starts {
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Model : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending {};
struct What;                                                        // guess: what is started
template <int N, class F> MAKER typename After<Tag<N>>::Next keep(F f) { return f; }              // 0x0656970, 0x0666220
}
// ---- one number for each function
namespace starts {
struct Starter85 {
    __attribute__((noinline)) bool canStart(const What& what);               // 0x0665810
    __attribute__((noinline)) bool open(const What& what);                   // 0x0665dc0
    bool start(const What& what, const std::function<void()>& next);
    void begin();
    char _0[0x1a0];
    std::shared_ptr<Model<85>> mModel;                              // 0x1a0
};
struct Then85 { Starter85* mSelf; std::function<void()> mNext; void operator()(Tag<85>) const; };
// family 0x0665a40 _ZN6starts9Starter855startERKNS_4WhatERKNSt3__18functionIFvvEEE
USED bool Starter85::start(const What& what, const std::function<void()>& next) {
    if (!canStart(what)) return false;
    if (!open(what)) {
        if (next) next();
        return false;
    }
    After<Tag<85>>::end(mModel, keep<85>(Then85{this, next}));
    return true;
}
}
namespace starts {
struct Starter86 {
    __attribute__((noinline)) bool canStart(const What& what);               // 0x072bf50
    __attribute__((noinline)) bool open(const What& what, int how);                   // 0x072c470
    bool start(const What& what, const std::function<void()>& next, int how);
    void begin();
    char _0[0x1a0];
    std::shared_ptr<Model<86>> mModel;                              // 0x1a0
};
struct Then86 { Starter86* mSelf; std::function<void()> mNext; void operator()(Tag<86>) const; };
// family 0x072c0f0 _ZN6starts9Starter865startERKNS_4WhatERKNSt3__18functionIFvvEEEi
USED bool Starter86::start(const What& what, const std::function<void()>& next, int how) {
    if (!canStart(what)) return false;
    if (!open(what, how)) {
        if (next) next();
        return false;
    }
    After<Tag<86>>::end(mModel, keep<86>(Then86{this, next}));
    return true;
}
}
namespace starts {
struct Starter87 {
    __attribute__((noinline)) bool canStart(const What& what);               // 0x02eb2e0
    __attribute__((noinline)) bool open(const What& what);                   // 0x02eb410
    void start(const What& what, const std::function<void()>& next);
    void begin();
    char _0[0x1a0];
    std::shared_ptr<Model<87>> mModel;                              // 0x1a0
};
struct Then87 { Starter87* mSelf; std::function<void()> mNext; void operator()(Tag<87>) const; };
// family 0x02eaf60 _ZN6starts9Starter875startERKNS_4WhatERKNSt3__18functionIFvvEEE
USED void Starter87::start(const What& what, const std::function<void()>& next) {
    if (!canStart(what)) return;
    if (!open(what)) {
        if (next) next();
        return;
    }
    After<Tag<87>>::end(mModel, keep<87>(Then87{this, next}));
}
}
namespace starts {
struct Starter88 {
    __attribute__((noinline)) bool canStart(const What& what);               // ?
    __attribute__((noinline)) bool open(const What& what);                   // ?
    void start(const What& what, const std::function<void()>& next);
    void begin();
    char _0[0x1a0];
    std::shared_ptr<Model<88>> mModel;                              // 0x1a0
};
struct Then88 { Starter88* mSelf; std::function<void()> mNext; void operator()(Tag<88>) const; };
// family 0x030d590 _ZN6starts9Starter885startERKNS_4WhatERKNSt3__18functionIFvvEEE
USED void Starter88::start(const What& what, const std::function<void()>& next) {
    if (!canStart(what)) return;
    if (!open(what)) {
        if (next) next();
        return;
    }
    After<Tag<88>>::end(mModel, keep<88>(Then88{this, next}));
}
}
namespace starts {
struct Starter89 {
    __attribute__((noinline)) bool canStart(const What& what);               // ?
    __attribute__((noinline)) bool open(const What& what);                   // ?
    void start(const What& what, const std::function<void()>& next);
    void begin();
    char _0[0x1a0];
    std::shared_ptr<Model<89>> mModel;                              // 0x1a0
};
struct Then89 { Starter89* mSelf; std::function<void()> mNext; void operator()(Tag<89>) const; };
// family 0x0537000 _ZN6starts9Starter895startERKNS_4WhatERKNSt3__18functionIFvvEEE
USED void Starter89::start(const What& what, const std::function<void()>& next) {
    if (!canStart(what)) return;
    if (!open(what)) {
        if (next) next();
        return;
    }
    After<Tag<89>>::end(mModel, keep<89>(Then89{this, next}));
}
}
