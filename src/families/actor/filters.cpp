// Going through objects of one class only: the function that is given to the list tries the class first. Names are guesses.
// build: lto ../lib/types.cpp
#include "lib/actor.h"
#include "lib/states.h"
#define KEEP __attribute__((used))

namespace per {
template <int N> struct Species : Object { bool isKindOf(const Type& t) const override; };      // what is looked for

// The filter of find() (states.h) on its own, as it is called by the function object and by its wrapper.
template <int N> struct IsWanted {
    std::function<bool(const std::shared_ptr<Species<N>>&)> mFilter;
    bool operator()(const std::shared_ptr<Object>& o) const {
        auto p = dynamicPointerCast<Species<N>>(o);
        return p && mFilter(p);
    }
};
// Objects of other classes are passed over: true goes on to the next one.
template <int N> struct Visits {
    std::function<bool(const std::shared_ptr<Species<N>>&)> mVisitor;
    bool operator()(const std::shared_ptr<Object>& o) const {
        auto p = dynamicPointerCast<Species<N>>(o);
        if (!p) return true;
        return mVisitor(p);
    }
};
KEEP std::function<bool(const std::shared_ptr<Object>&)> wanted1(const IsWanted<1>& f) { return f; }
KEEP std::function<bool(const std::shared_ptr<Object>&)> wanted2(const IsWanted<2>& f) { return f; }
KEEP std::function<bool(const std::shared_ptr<Object>&)> visits3(const Visits<3>& f) { return f; }

// An object that keeps a weak pointer to another one and gives it out as the class it is.
struct Kept : Object {};
struct Holder {
    char _0[0x438];
    std::weak_ptr<Kept> mKept;                   // 0x438
    std::weak_ptr<Kept> kept() const { return mKept; }
    std::shared_ptr<Species<4>> keptAs4() const;
};
// Not matching yet (6 copies x 396): same instructions, the order of the blocks is open.
// 0x003ee40 _ZNK3per6Holder7keptAs4Ev
__attribute__((noinline)) std::shared_ptr<Species<4>> Holder::keptAs4() const { return dynamicPointerCast<Species<4>>(kept().lock()); }
KEEP void useHeld(std::shared_ptr<Species<4>>& p, const Holder* a, const Holder* b) { p = a->keptAs4(); p = b->keptAs4(); }
}
// family 0x003ae50 _ZNSt3__110__function6__funcIN3per8IsWantedILi1EEENS_9allocatorIS4_EEFbRKNS_10shared_ptrI6ObjectEEEEclESB_
// family 0x001fe60 _ZNSt3__110__function6__funcIN3per6VisitsILi3EEENS_9allocatorIS4_EEFbRKNS_10shared_ptrI6ObjectEEEEclESB_
// family 0x008ee00 _ZNSt3__110__function6__funcIN3per8IsWantedILi2EEENS_9allocatorIS4_EEFbRKNS_10shared_ptrI6ObjectEEEEclESB_
