// build: lto
// A shared pointer to an object as a T, if it is one; asking for T's type stayed a call in both paths (0x567c0).
#include "lib/actor.h"

#define KEEP __attribute__((used))

namespace per {
template <int N> struct LockedAs : Kind<LockedAs<N>, Actor> { ~LockedAs() override; };
KEEP void constructLocked(void* p) { new (p) LockedAs<1>; }
template <class T> __attribute__((noinline)) std::shared_ptr<T> lockAs(const Object& o) { return dynamicPointerCast<T>(o.weak_from().lock()); }
KEEP void useLocked(std::shared_ptr<LockedAs<1>>& p, const Object& a, const Object& b) { p = lockAs<LockedAs<1>>(a); p = lockAs<LockedAs<1>>(b); }
KEEP const Type& typeOfLocked() { return TypeOf<LockedAs<1>>::get(); }
}
// family 0x00567c0 _ZN3per6lockAsINS_8LockedAsILi1EEEEENSt3__110shared_ptrIT_EERK6Object
