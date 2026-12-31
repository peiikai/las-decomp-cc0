// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <deque>

#define KEEP __attribute__((used))

namespace per { namespace containers_deque {
template <int S> struct Plain { long _0[S / 8]; };
template <class T> struct Deq {
    typedef std::deque<T> V;
    KEEP static void a(V& v, const T& e) { v.push_back(e); }
};
template <int S> struct Opaque { long _0[S / 8]; Opaque(); Opaque(const Opaque&); Opaque(Opaque&&); Opaque& operator=(const Opaque&); Opaque& operator=(Opaque&&); ~Opaque(); };
template struct Deq<Plain<80>>;
template struct Deq<Opaque<32>>;
} }

// family 0x0936f20 _ZNSt3__15dequeIN3per16containers_deque6OpaqueILi32EEENS_9allocatorIS4_EEE19__add_back_capacityEv
// family 0x000f1d0 _ZNSt3__15dequeIN3per16containers_deque5PlainILi80EEENS_9allocatorIS4_EEE19__add_back_capacityEv
