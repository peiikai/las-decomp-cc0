// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <functional>
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_function_set {
struct Arg { int _; };
using Fn = std::function<void(Arg&)>;
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void x(V& v) { v.erase(v.begin()); }
};
template struct Vec<Fn>;
} }

// family 0x02e4e00 _ZNSt3__18functionIFvRN3per23containers_function_set3ArgEEEaSEOS6_
