// The set-up function of the characters that make their component themselves. One source for each: the counts of one function change
// what the compiler takes for hot in all others of the file. Names are guesses.
#pragma once
#include "actor/std.h"
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

namespace field {
template <int N, class X = None> struct Npc : Self<N> {
    std::shared_ptr<Entered<N>> mPart;                              // 0x2a8
    void setUp();
};
template <int N, class X> USED void Npc<N, X>::setUp() {
    std::shared_ptr<Init<N>> init = addDeferredInit<N>(this, Name("DeferredInit", 12));
    mPart = addHere<N, Comp<N, X>>(this, Text<N>::partName());
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<N>>::end(Place<N>::loading(mPart.get()), Ready<N>{init});
}
}
