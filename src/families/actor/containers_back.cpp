// The end of the buffer a vector or a deque grows into, for elements of one word that have nothing to destroy. The type of the element is a guess.
#include <vector>

namespace per { struct Slot; }
template std::__split_buffer<per::Slot*, std::allocator<per::Slot*>>::~__split_buffer();

// family 0x0007f20 _ZNSt3__114__split_bufferIPN3per4SlotENS_9allocatorIS3_EEED2Ev
