// build: lto
// Captured variables of callbacks. Written by tools/gen_calls.py.
// Members are named after their offsets. The number behind Set and Call says how often such a member was set (config/profile.csv).
#include "lib/captures.h"

namespace per {
template <int Level> struct Set;
template <int Use> struct Call;
template <class T> struct One { T v; One(const One& o) : v(o.v) {} };        // a value in a class with its own copy constructor
template <class T> struct Two { T a, b; Two(const Two& o) : a(o.a), b(o.b) {} };
CAPTURES(K1c4f170_4, std::shared_ptr<Set<0>> m8; std::shared_ptr<Set<10>> m18; std::shared_ptr<Set<0>> m28; int m38;)
}
// family 0x10ad780 _ZNKSt3__110__function6__funcIN3per10K1c4f170_4ENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x10ad840 _ZNKSt3__110__function6__funcIN3per10K1c4f170_4ENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
