// nn::atk::detail::PoolImpl: a list of free objects of one size in a buffer.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Util.h"
namespace nn { namespace atk { namespace detail {
namespace { inline char* AlignUp(void* p, size_t n) { return reinterpret_cast<char*>((reinterpret_cast<size_t>(p) + n - 1) & ~(n - 1)); } inline size_t AlignUp(size_t p, size_t n) { return (p + n - 1) & ~(n - 1); } }
// 0x110a6c0 _ZN2nn3atk6detail8PoolImpl10CreateImplEPvmm
int PoolImpl::CreateImpl(void* memory, size_t length, size_t objectSize) {
    char* p = AlignUp(memory, 4); objectSize = AlignUp(objectSize, 4);
    const int count = static_cast<int>((static_cast<char*>(memory) + length - p) / objectSize);
    for (int i = 0; i < count; ++i) { PoolItem* item = reinterpret_cast<PoolItem*>(p); item->next = next; next = item; p += objectSize; }
    buffer = memory; size = length; return count;
}
// 0x110a780 _ZN2nn3atk6detail8PoolImpl10CreateImplEPvmmm
int PoolImpl::CreateImpl(void* memory, size_t length, size_t objectSize, size_t alignment) {
    char* p = AlignUp(memory, alignment); objectSize = AlignUp(objectSize, alignment);
    const int count = static_cast<int>((static_cast<char*>(memory) + length - p) / objectSize);
    for (int i = 0; i < count; ++i) { PoolItem* item = reinterpret_cast<PoolItem*>(p); item->next = next; next = item; p += objectSize; }
    buffer = memory; size = length; return count;
}
// 0x110a840 _ZN2nn3atk6detail8PoolImpl11DestroyImplEv
void PoolImpl::DestroyImpl() {
    void* begin = buffer; void* end = static_cast<char*>(buffer) + size;
    PoolItem* item = next; PoolItem* previous = reinterpret_cast<PoolItem*>(this);
    while (item != nullptr) {
        if (begin <= item && item < end) previous->next = item->next; else previous = item;
        item = item->next;
    }
}
// 0x110a890 _ZNK2nn3atk6detail8PoolImpl9CountImplEv
int PoolImpl::CountImpl() const { int count = 0; const PoolItem* item = reinterpret_cast<const PoolItem*>(this); while (item->next != nullptr) { item = item->next; ++count; } return count; }
// 0x110a8b0 _ZN2nn3atk6detail8PoolImpl9AllocImplEv
void* PoolImpl::AllocImpl() { if (next == nullptr) return nullptr; PoolItem* const item = next; next = item->next; return item; }
// 0x110a8d0 _ZN2nn3atk6detail8PoolImpl8FreeImplEPv
void PoolImpl::FreeImpl(void* object) { PoolItem* const item = static_cast<PoolItem*>(object); item->next = next; next = item; }
} } }
