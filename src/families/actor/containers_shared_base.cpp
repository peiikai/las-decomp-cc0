// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_shared_base {
struct Item { int id; };
using Sh = std::shared_ptr<Item>;
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void d(V* v) { v->~V(); }
};
template struct Vec<Sh>;
} }

// family 0x007c9c0 _ZNSt3__113__vector_baseINS_10shared_ptrIN3per22containers_shared_base4ItemEEENS_9allocatorIS5_EEED2Ev
