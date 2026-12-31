// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <map>
#include <unordered_map>

#define KEEP __attribute__((used))

namespace per { namespace containers_string_table {
enum class Number : int {};
struct Item { int id; };
struct Arg { int _; };
using Fn = std::function<void(Arg&)>;
template <class T> struct Vec {
    typedef std::vector<T> V;
};
template <class K, class T> struct Map {
    typedef std::map<K, T> V; typedef std::unordered_map<K, T> H;
    KEEP static void hc(H& v) { v.clear(); }
};
template struct Map<unsigned, Fn>;
} }

// family 0x014c030 _ZN3per23containers_string_table3MapIjNSt3__18functionIFvRNS0_3ArgEEEEE2hcERNS2_13unordered_mapIjS7_NS2_4hashIjEENS2_8equal_toIjEENS2_9allocatorINS2_4pairIKjS7_EEEEEE
