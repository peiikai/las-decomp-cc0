// build: lto
// Copies of lambdas that keep a weak pointer and three shared ones, the first of which is mostly empty (as in captures.cpp).
#include "lib/captures.h"

namespace per {
CAPTURES(WeakAndThree, std::weak_ptr<Type<150>> a; std::shared_ptr<Type<601>> b; std::shared_ptr<Type<602>> c; std::shared_ptr<Type<603>> d;)
}
// family 0x003d5b0 _ZNKSt3__110__function6__funcIN3per12WeakAndThreeENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
