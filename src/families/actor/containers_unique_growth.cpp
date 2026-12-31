// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_unique_growth {
struct Item { int id; };
using Un = std::unique_ptr<Item>;
template <class T> struct Mov {
    typedef std::vector<T> V;
    KEEP static void f(V& v) { v.emplace_back(); }
};
template struct Mov<Un>;
} }

// family 0x08f0390 _ZNSt3__16vectorINS_10unique_ptrIN3per24containers_unique_growth4ItemENS_14default_deleteIS4_EEEENS_9allocatorIS7_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS7_RS9_EE
