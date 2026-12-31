// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_fixed_bytes {
enum class Byte : char {};
struct Item { int id; };
template <class T, int N> struct ConN { typedef std::vector<T> V; KEEP static void a(V& v) { v.reserve(N); } };
template struct ConN<Item*, 32>;
template struct ConN<Byte, 4>;
} }

// family 0x03d9210 _ZN3per22containers_fixed_bytes4ConNINS0_4ByteELi4EE1aERNSt3__16vectorIS2_NS4_9allocatorIS2_EEEE
// family 0x0cd6c00 _ZN3per22containers_fixed_bytes4ConNIPNS0_4ItemELi32EE1aERNSt3__16vectorIS3_NS5_9allocatorIS3_EEEE
