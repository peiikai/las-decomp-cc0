// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_owner_pairs {
struct Item { int id; };
using Sh = std::shared_ptr<Item>;
using We = std::weak_ptr<Item>;
using Un = std::unique_ptr<Item>;
template <class A, class B> struct Two { A a; B b; };
template <class T> struct Mov {
    typedef std::vector<T> V;
    KEEP static void b(V& v, T&& e) { v.push_back(std::move(e)); }
};
template struct Mov<Two<Un, Item*>>;
} }

// family 0x102e330 _ZNSt3__16vectorIN3per22containers_owner_pairs3TwoINS_10unique_ptrINS2_4ItemENS_14default_deleteIS5_EEEEPS5_EENS_9allocatorISA_EEE26__swap_out_circular_bufferERNS_14__split_bufferISA_RSC_EE
// family 0x0fdb910 _ZNSt3__16vectorIN3per22containers_owner_pairs3TwoINS_10unique_ptrINS2_4ItemENS_14default_deleteIS5_EEEEPS5_EENS_9allocatorISA_EEE21__push_back_slow_pathISA_EEvOT_
