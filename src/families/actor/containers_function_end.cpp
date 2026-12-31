// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <functional>
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_function_end {
struct Arg { int _; };
using Fn = std::function<void(Arg&)>;
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void d(V* v) { v->~V(); }
};
template struct Vec<Fn>;
} }

// family 0x0d29060 _ZN3per23containers_function_end3VecINSt3__18functionIFvRNS0_3ArgEEEEE1dEPNS2_6vectorIS7_NS2_9allocatorIS7_EEEE
