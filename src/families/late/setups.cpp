// Objects of the field that own one component: what they do when they are made (include/actor/SetUp.h). Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"

KEPT_POINTER(field::Self<1>)
KEPT_POINTER(field::Part<1>)
KEPT_POINTER(field::Self<2>)
KEPT_POINTER(field::Part<2>)
KEPT_POINTER(field::Part<5>)
KEPT_POINTER(field::Self<6>)

namespace field {
template <int N> struct Text { static constexpr const char* cPart = "Npc"; };            // the name of the component
template <> struct Text<4> { static constexpr const char* cPart = "Obj"; };
// N: which object, M: the class the member points to, cAt: where it is
template <int N, class M, int cAt = 0x2a8> struct Thing : Self<N> {
    char _2a8[cAt - 0x2a8];
    std::shared_ptr<M> mPart;
    char _pad[0x2d0 - 0x2b8];
    bool mIsDone;                                                   // 0x2d0, of the second
    void setUp();
};
template <int N, class M, int cAt> __attribute__((used)) void Thing<N, M, cAt>::setUp() {
    std::shared_ptr<Self<N>> self = selfOf<Self<N>>(this->weak_from());
    std::shared_ptr<Init<N>> init = addDeferredInit<N>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<N>>(this, Name(Text<N>::cPart, 3));
    if (!mPart) {                                                   // not if / else: the order of the clean-up blocks shows it
        destroy(this);
        return;
    }
    After<Loaded<N>>::end(mPart->mLoading, Begin<N>{self, init});
}

// family 0x09dd510 _ZN5field5ThingILi1ENS_8PartBaseILi1EEELi680EE5setUpEv
template struct Thing<1, PartBase<1>>;
template <> __attribute__((used)) void Thing<2, Part<2>>::setUp() {
    std::shared_ptr<Self<2>> self = selfOf<Self<2>>(this->weak_from());
    std::shared_ptr<Init<2>> init = addDeferredInit<2>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<2>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<2>>::Ending> loading = mPart->mLoading;
    After<Loaded<2>>::endOf(loading, Begin<2>{self, init});
    mIsDone = isDone(mDone, nullptr);
}
// family 0x0b20d70 _ZN5field5ThingILi2ENS_4PartILi2EEELi680EE5setUpEv
template struct Thing<2, Part<2>>;
// family 0x0c6cc20 _ZN5field5ThingILi3ENS_4PartILi3EEELi680EE5setUpEv
template struct Thing<3, Part<3>>;
// family 0x0cbe3d0 _ZN5field5ThingILi4ENS_4PartILi4EEELi680EE5setUpEv
template struct Thing<4, Part<4>>;
// family 0x0a80010 _ZN5field5ThingILi5ENS_8PartBaseILi5EEELi680EE5setUpEv
template struct Thing<5, PartBase<5>>;
// family 0x0942480 _ZN5field5ThingILi6ENS_4PartILi6EEELi680EE5setUpEv
template struct Thing<6, Part<6>>;
}
