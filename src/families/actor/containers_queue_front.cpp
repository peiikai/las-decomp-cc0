// build: lto
// Containers of the standard library as the game uses them. The types of the elements are guesses: only their size and what copying and deleting them does is known.
#include <deque>

#define KEEP __attribute__((used))

namespace per { namespace containers_queue_front {
struct Item { int id; };
template <class T> struct Deq {
    typedef std::deque<T> V;
    KEEP static void a(V& v, const T& e) { v.push_back(e); }
    KEEP static void f(V& v, const T& e) { v.push_front(e); }
};
template struct Deq<Item*>;
} }

// family 0x0821ef0 _ZNSt3__114__split_bufferIPPN3per22containers_queue_front4ItemENS_9allocatorIS5_EEE10push_frontEOS5_
// family 0x0822330 _ZNSt3__114__split_bufferIPPN3per22containers_queue_front4ItemERNS_9allocatorIS5_EEE10push_frontERKS5_
