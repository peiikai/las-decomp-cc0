// nn::atk: hands out parts of one buffer, for the mixers.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Command.h"
namespace nn { namespace atk {
// 0x1117940 _ZN2nn3atk15BufferAllocatorC2EPvm
BufferAllocator::BufferAllocator(void* memory, size_t n) : base(static_cast<char*>(memory)), used(0), length(n) {}
// 0x1117950 _ZN2nn3atk15BufferAllocator8AllocateEmm
void* BufferAllocator::Allocate(size_t size, size_t alignment) {
    if (size == 0) return nullptr;
    const size_t address = reinterpret_cast<size_t>(base);
    char* p = reinterpret_cast<char*>((address + used + alignment - 1) & ~(alignment - 1));
    if (reinterpret_cast<size_t>(p) + size > length + address) return nullptr;
    used = p + size - base; return p;
}
// 0x11179a0 _ZN2nn3atk15BufferAllocator8AllocateEmmi
void* BufferAllocator::Allocate(size_t size, size_t alignment, int count) {
    void* p = Allocate(size, alignment);
    for (int i = 1; i < count; ++i) Allocate(size, alignment);
    return p;
}
} }
