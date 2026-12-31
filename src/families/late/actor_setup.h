// The set-up function of the objects that make their component themselves and do something first when it is loaded. One source for
// each: the counts of one function change what the compiler takes for hot in all others of the file. Names are guesses.
#pragma once
#include "actor/std.h"
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

namespace field {
template <int N, class X = None> struct Actor : Self<N> {
    std::shared_ptr<Held<N>> mPart;                              // 0x2a8
    void setUp();
};
template <int N, class X> USED void Actor<N, X>::setUp() {
    std::shared_ptr<Self<N>> self = selfOf<Self<N>>(this->weak_from());
    std::shared_ptr<Init<N>> init = addDeferredInit<N>(this, Name("DeferredInit", 12));
    mPart = addHere<N, Comp<N, X>>(this, Text<N>::partName());
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<N>>::end(Place<N>::loading(mPart.get()), Start<N>{self, init});
}
}
