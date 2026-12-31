// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_growth_owned {
struct Item { int id; };
struct Arg { int _; };
using Sh = std::shared_ptr<Item>;
using We = std::weak_ptr<Item>;
using Fn = std::function<void(Arg&)>;
using Un = std::unique_ptr<Item>;
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void a(V& v, const T& e) { v.push_back(e); }
};
template <class T> struct Mov {
    typedef std::vector<T> V;
    KEEP static void b(V& v, T&& e) { v.push_back(std::move(e)); }
    KEEP static void c(V& v, size_t n) { v.reserve(n); }
};
template struct Vec<Sh>;
template struct Vec<We>;
template struct Vec<Fn>;
template struct Mov<Sh>;
template struct Mov<Un>;
} }

// family 0x0dfbd00 _ZNSt3__16vectorINS_8functionIFvRN3per23containers_growth_owned3ArgEEEENS_9allocatorIS7_EEE21__push_back_slow_pathIRKS7_EEvOT_
// family 0x04104d0 _ZNSt3__16vectorINS_10shared_ptrIN3per23containers_growth_owned4ItemEEENS_9allocatorIS5_EEE21__push_back_slow_pathIRKS5_EEvOT_
// family 0x0a1c010 _ZNSt3__16vectorINS_8weak_ptrIN3per23containers_growth_owned4ItemEEENS_9allocatorIS5_EEE21__push_back_slow_pathIRKS5_EEvOT_
// family 0x002ea90 _ZNSt3__16vectorINS_10unique_ptrIN3per23containers_growth_owned4ItemENS_14default_deleteIS4_EEEENS_9allocatorIS7_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS7_RS9_EE
// family 0x0d516e0 _ZNSt3__16vectorINS_10shared_ptrIN3per23containers_growth_owned4ItemEEENS_9allocatorIS5_EEE21__push_back_slow_pathIS5_EEvOT_
// family 0x002e930 _ZNSt3__16vectorINS_10unique_ptrIN3per23containers_growth_owned4ItemENS_14default_deleteIS4_EEEENS_9allocatorIS7_EEE21__push_back_slow_pathIS7_EEvOT_
// family 0x018f990 _ZN3per23containers_growth_owned3MovINSt3__110shared_ptrINS0_4ItemEEEE1cERNS2_6vectorIS5_NS2_9allocatorIS5_EEEEm
// family 0x08ee480 _ZN3per23containers_growth_owned3MovINSt3__110unique_ptrINS0_4ItemENS2_14default_deleteIS4_EEEEE1cERNS2_6vectorIS7_NS2_9allocatorIS7_EEEEm
