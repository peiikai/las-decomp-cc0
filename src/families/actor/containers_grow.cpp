// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_grow {
template <int S> struct Plain { long _0[S / 8]; };
template <> struct Plain<2> { short _0; };
template <> struct Plain<1> { char _0; };
template <> struct Plain<12> { int _0[3]; };
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void a(V& v, const T& e) { v.push_back(e); }
    KEEP static void c(V& v, size_t n) { v.reserve(n); }
    KEEP static void r(V& v, size_t n) { v.resize(n); }
    KEEP static void s(V& v, V& w) { v = w; }
};
template struct Vec<Plain<1>>;
template struct Vec<Plain<2>>;
template struct Vec<Plain<8>>;
template struct Vec<Plain<12>>;
template struct Vec<Plain<16>>;
template struct Vec<Plain<32>>;
template struct Vec<Plain<56>>;
template struct Vec<Plain<64>>;
} }

// family 0x091bdf0 _ZNSt3__16vectorIN3per15containers_grow5PlainILi32EEENS_9allocatorIS4_EEE8__appendEm
// family 0x04de980 _ZNSt3__16vectorIN3per15containers_grow5PlainILi12EEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x0dacd50 _ZNSt3__16vectorIN3per15containers_grow5PlainILi8EEENS_9allocatorIS4_EEE6assignIPS4_EENS_9enable_ifIXaasr21__is_forward_iteratorIT_EE5valuesr16is_constructibleIS4_NS_15iterator_traitsISB_E9referenceEEE5valueEvE4typeESB_SB_
// family 0x0d066a0 _ZNSt3__16vectorIN3per15containers_grow5PlainILi32EEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x0cd84e0 _ZNSt3__16vectorIN3per15containers_grow5PlainILi16EEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x0cee360 _ZNSt3__16vectorIN3per15containers_grow5PlainILi2EEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x00571b0 _ZNSt3__16vectorIN3per15containers_grow5PlainILi1EEENS_9allocatorIS4_EEE21__push_back_slow_pathIRKS4_EEvOT_
// family 0x0f76d30 _ZNSt3__114__split_bufferIN3per15containers_grow5PlainILi56EEERNS_9allocatorIS4_EEEC2EmmS7_
// family 0x074bb30 _ZN3per15containers_grow3VecINS0_5PlainILi16EEEE1cERNSt3__16vectorIS3_NS5_9allocatorIS3_EEEEm
// family 0x0d061f0 _ZN3per15containers_grow3VecINS0_5PlainILi32EEEE1cERNSt3__16vectorIS3_NS5_9allocatorIS3_EEEEm
// family 0x02dc330 _ZNSt3__114__split_bufferIN3per15containers_grow5PlainILi16EEERNS_9allocatorIS4_EEEC2EmmS7_
// family 0x0917170 _ZNSt3__114__split_bufferIN3per15containers_grow5PlainILi32EEERNS_9allocatorIS4_EEEC2EmmS7_
// family 0x1021080 _ZNSt3__114__split_bufferIN3per15containers_grow5PlainILi64EEERNS_9allocatorIS4_EEEC2EmmS7_
// family 0x0cee460 _ZNSt3__114__split_bufferIN3per15containers_grow5PlainILi2EEERNS_9allocatorIS4_EEEC2EmmS7_
