// build: lto
// Small functions around shared and weak pointers. Names are guesses.
#include "lib/actor.h"
#define CAPTURES(...)
#include "lib/captures.h"

namespace per {
// A lambda that another function made is kept as a callback: its pointer is const, so it is copied twice.
template <int N> struct WeakOnly { const std::weak_ptr<Type<150 + N>> a; template <int A> void operator()(Arg<A>) const { body(this); } };
template <int A, int N> KEEP void assignCopy(std::function<void(Arg<A>)>& f, const WeakOnly<N>& c) { f = c; }
template void assignCopy(std::function<void(Arg<231>)>& f, const WeakOnly<1>& c);
template void assignCopy(std::function<void(Arg<238>)>& f, const WeakOnly<1>& c);
template void assignCopy(std::function<void(Arg<231>)>& f, const WeakOnly<2>& c);
template void assignCopy(std::function<void(Arg<238>)>& f, const WeakOnly<2>& c);

}
// family 0x0405630 _ZN3per10assignCopyILi231ELi1EEEvRNSt3__18functionIFvNS_3ArgIXT_EEEEEERKNS_8WeakOnlyIXT0_EEE
// family 0x045e980 _ZN3per10assignCopyILi238ELi1EEEvRNSt3__18functionIFvNS_3ArgIXT_EEEEEERKNS_8WeakOnlyIXT0_EEE
