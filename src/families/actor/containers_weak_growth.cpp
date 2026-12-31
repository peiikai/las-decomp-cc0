// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_weak_growth {
struct Item { int id; };
using We = std::weak_ptr<Item>;
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void a(V& v, const T& e) { v.push_back(e); }
};
template struct Vec<We>;
} }

// family 0x08f0520 _ZNSt3__16vectorINS_8weak_ptrIN3per22containers_weak_growth4ItemEEENS_9allocatorIS5_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS5_RS7_EE
