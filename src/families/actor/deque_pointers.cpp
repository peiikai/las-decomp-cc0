// build: lto
// level: O3
// How the block table of a deque of pointers grows.
#include <deque>
#define KEEP __attribute__((used))

namespace per {
struct Waiting { int id; };
KEEP void append(std::deque<Waiting*>& d, Waiting* p) { d.push_back(p); }
KEEP void prepend(std::deque<Waiting*>& d, Waiting* p) { d.push_front(p); }
}
// family 0x07e7090 _ZNSt3__114__split_bufferIPPN3per7WaitingENS_9allocatorIS4_EEE9push_backEOS4_
