// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_fixed {
enum class Number : int {};
template <class T, int N> struct ConN { typedef std::vector<T> V; KEEP static void a(V& v) { v.reserve(N); } };
template struct ConN<Number, 2>;
} }

// family 0x0194850 _ZN3per16containers_fixed4ConNINS0_6NumberELi2EE1aERNSt3__16vectorIS2_NS4_9allocatorIS2_EEEE
