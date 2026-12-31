// build: lto
// A queue of pointers. Only the function of its table of blocks is kept by the game.
#include <deque>

namespace per { struct Item; }
__attribute__((used)) void add(std::deque<per::Item*>& queue, per::Item* item) { queue.push_back(item); queue.push_front(item); }
// family 0x0006b10 _ZNSt3__114__split_bufferIPPN3per4ItemENS_9allocatorIS4_EEE10push_frontEOS4_
