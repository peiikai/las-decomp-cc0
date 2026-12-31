// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_pairs {
struct Item { int id; };
template <int S> struct Plain { long _0[S / 8]; };
using We = std::weak_ptr<Item>;
template <class A, class B> struct Two { A a; B b; };
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void a(V& v, const T& e) { v.push_back(e); }
    KEEP static void r(V& v, size_t n) { v.resize(n); }
};
template struct Vec<Plain<112>>;
template struct Vec<Two<We, Item*>>;
} }

// family 0x00522d0 _ZNSt3__16vectorIN3per16containers_pairs3TwoINS_8weak_ptrINS2_4ItemEEEPS5_EENS_9allocatorIS8_EEE21__push_back_slow_pathIRKS8_EEvOT_
// family 0x073a850 _ZNSt3__114__split_bufferIN3per16containers_pairs5PlainILi112EEERNS_9allocatorIS4_EEEC2EmmS7_
// family 0x0d67820 _ZN3per16containers_pairs3VecINS0_3TwoINSt3__18weak_ptrINS0_4ItemEEEPS5_EEE1rERNS3_6vectorIS8_NS3_9allocatorIS8_EEEEm
// family 0x00524f0 _ZNSt3__16vectorIN3per16containers_pairs3TwoINS_8weak_ptrINS2_4ItemEEEPS5_EENS_9allocatorIS8_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS8_RSA_EE
// family 0x0052570 _ZNSt3__114__split_bufferIN3per16containers_pairs3TwoINS_8weak_ptrINS2_4ItemEEEPS5_EERNS_9allocatorIS8_EEED2Ev
