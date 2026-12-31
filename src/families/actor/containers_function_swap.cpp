// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_function_swap {
struct Arg { int _; };
using Fn = std::function<void(Arg&)>;
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void n(V& v, T* b, T* e) { v.assign(b, e); }
};
template struct Vec<Fn>;
} }

// family 0x0169730 _ZNSt3__18functionIFvRN3per24containers_function_swap3ArgEEE4swapERS6_
