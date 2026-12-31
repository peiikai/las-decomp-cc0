// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <functional>
#include <vector>

#define KEEP __attribute__((used))

namespace per { namespace containers_function_growth {
struct Arg { int _; };
using Fn = std::function<void(Arg&)>;
template <class T> struct Vec {
    typedef std::vector<T> V;
    KEEP static void a(V& v, const T& e) { v.push_back(e); }
};
template struct Vec<Fn>;
} }

// family 0x013a740 _ZNSt3__16vectorINS_8functionIFvRN3per26containers_function_growth3ArgEEEENS_9allocatorIS7_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS7_RS9_EE
