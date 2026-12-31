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
struct Starter84 {
    __attribute__((noinline)) bool canStart(const What& what);               // 0x0656030, 0x0665810
    __attribute__((noinline)) bool open(const What& what);                   // 0x06565e0, 0x0665dc0
    bool start(const What& what, const std::function<void()>& next);
    void begin();
    char _0[0x1a0];
    std::shared_ptr<Model<84>> mModel;                              // 0x1a0
};
struct Then84 { Starter84* mSelf; std::function<void()> mNext; void operator()(Tag<84>) const; };
// family 0x0656260 _ZN6starts9Starter845startERKNS_4WhatERKNSt3__18functionIFvvEEE
USED bool Starter84::start(const What& what, const std::function<void()>& next) {
    if (!canStart(what)) return false;
    if (!open(what)) {
        if (next) next();
        return false;
    }
    After<Tag<84>>::end(mModel, keep<84>(Then84{this, next}));
    return true;
}
}
