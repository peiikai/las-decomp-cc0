// nn::atk::detail::driver::DoubleBuffer: two halves with a count each; one is filled while the other is read. Only two of its functions are here; the name is a guess.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Util.h"
namespace nn { namespace atk { namespace detail { namespace driver {
    class DoubleBuffer {                                                       // 0x610 bytes
public:
    struct Half { u8 data[0x300]; std::atomic<int> count; }; void Swap(); void ClearBack();   // 0x110b230, 0x110b270
    Half halves[2]; Half* current;                                         // 0, 0x304, 0x608
};
// 0x110b230 _ZN2nn3atk6detail6driver12DoubleBuffer4SwapEv
void DoubleBuffer::Swap() {
    if (current == &halves[0]) { halves[1].count.store(0, std::memory_order_relaxed); current = &halves[1]; }
    else if (current == &halves[1]) { halves[0].count.store(0, std::memory_order_relaxed); current = &halves[0]; }
}
// 0x110b270 _ZN2nn3atk6detail6driver12DoubleBuffer9ClearBackEv
void DoubleBuffer::ClearBack() { if (current == &halves[0]) halves[1].count.store(0, std::memory_order_relaxed); else if (current == &halves[1]) halves[0].count.store(0, std::memory_order_relaxed); }
} } } }
