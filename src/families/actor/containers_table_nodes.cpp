// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <functional>
#include <map>
#include <unordered_map>

#define KEEP __attribute__((used))

namespace per { namespace containers_table_nodes {
struct Arg { int _; };
using Fn = std::function<void(Arg&)>;
template <class K, class T> struct Map {
    typedef std::map<K, T> V; typedef std::unordered_map<K, T> H;
    KEEP static void hd(H* v) { v->~H(); }
};
template struct Map<size_t, Fn>;
} }

// family 0x08e8450 _ZNSt3__112__hash_tableINS_17__hash_value_typeImNS_8functionIFvRN3per22containers_table_nodes3ArgEEEEEENS_22__unordered_map_hasherImS9_NS_4hashImEELb1EEENS_21__unordered_map_equalImS9_NS_8equal_toImEELb1EEENS_9allocatorIS9_EEE17__deallocate_nodeEPNS_16__hash_node_baseIPNS_11__hash_nodeIS9_PvEEEE
