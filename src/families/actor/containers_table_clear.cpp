// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <map>
#include <unordered_map>

#define KEEP __attribute__((used))

namespace per { namespace containers_table_clear {
struct Item { int id; };
using Sh = std::shared_ptr<Item>;
template <class K, class T> struct Map {
    typedef std::map<K, T> V; typedef std::unordered_map<K, T> H;
    KEEP static void hc(H& v) { v.clear(); }
};
template struct Map<size_t, Sh>;
} }

// family 0x091c2d0 _ZN3per22containers_table_clear3MapImNSt3__110shared_ptrINS0_4ItemEEEE2hcERNS2_13unordered_mapImS5_NS2_4hashImEENS2_8equal_toImEENS2_9allocatorINS2_4pairIKmS5_EEEEEE
