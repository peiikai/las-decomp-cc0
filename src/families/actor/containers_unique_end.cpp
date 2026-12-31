// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_unique_end {
struct Item { int id; };
using Un = std::unique_ptr<Item>;
template <class T> struct Mov {
    typedef std::vector<T> V;
    KEEP static void d(V* v) { v->~V(); }
};
template struct Mov<Un>;
} }

// family 0x08f14c0 _ZN3per21containers_unique_end3MovINSt3__110unique_ptrINS0_4ItemENS2_14default_deleteIS4_EEEEE1dEPNS2_6vectorIS7_NS2_9allocatorIS7_EEEE
