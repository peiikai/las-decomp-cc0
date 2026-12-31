// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <deque>

#define KEEP __attribute__((used))

namespace per { namespace containers_queue_back {
struct Item { int id; };
using We = std::weak_ptr<Item>;
template <class T> struct Deq {
    typedef std::deque<T> V;
    KEEP static void f(V& v, const T& e) { v.push_front(e); }
};
template struct Deq<We>;
} }

// family 0x0006910 _ZNSt3__114__split_bufferIPNS_8weak_ptrIN3per21containers_queue_back4ItemEEERNS_9allocatorIS6_EEE9push_backEOS6_
