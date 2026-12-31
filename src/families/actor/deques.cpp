// build: lto
// level: O3
// How a std::deque grows: the element is 80 bytes, 51 to a block.
#include <deque>
#define KEEP __attribute__((used))

namespace per {
struct Queued { long _0[10]; };
KEEP void append(std::deque<Queued>& d, const Queued& p) { d.push_back(p); }
KEEP void prepend(std::deque<Queued>& d, const Queued& p) { d.push_front(p); }
}
// family 0x000f730 _ZNSt3__114__split_bufferIPN3per6QueuedENS_9allocatorIS3_EEE9push_backEOS3_
// family 0x000f950 _ZNSt3__114__split_bufferIPN3per6QueuedENS_9allocatorIS3_EEE10push_frontEOS3_
// family 0x000fb60 _ZNSt3__114__split_bufferIPN3per6QueuedERNS_9allocatorIS3_EEE9push_backEOS3_
// family 0x000fd80 _ZNSt3__114__split_bufferIPN3per6QueuedERNS_9allocatorIS3_EEE10push_frontERKS3_
