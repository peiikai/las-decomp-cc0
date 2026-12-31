// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_functions {
struct Item { int id; };
struct Arg { int _; };
using Fn = std::function<void(Arg&)>;
template <class T> struct Con { typedef std::vector<T> V; KEEP static void a(V& v) { v.reserve(2); } };
template <class T> struct Con4 { typedef std::vector<T> V; KEEP static void a(V& v) { v.reserve(4); } };
template struct Con<Fn>;
template struct Con4<Fn>;
} }

// family 0x012a6f0 _ZNSt3__16vectorINS_8functionIFvRN3per20containers_functions3ArgEEEENS_9allocatorIS7_EEE7reserveEm
