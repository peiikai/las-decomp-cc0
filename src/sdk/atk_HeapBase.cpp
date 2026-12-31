// nn::atk::detail::fnd::HeapBase: what all heaps for sound data share: the list of them, options and filling. The names follow the public library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_FrameHeap.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
extern __attribute__((visibility("hidden"))) u32 FillValueNoUse, FillValueAlloc, FillValueFree;   // 0x1c545b8, 0x1c545bc, 0x1c545c0
extern __attribute__((visibility("hidden"))) HeapBase::HeapList RootHeapList;   // 0x1c545c8
// 0x1115cd0 _ZN2nn3atk6detail3fnd8HeapBase14FindParentHeapEPNS_4util13IntrusiveListIS3_Li0EEEPKv
HeapBase* HeapBase::FindParentHeap(HeapList* list, const void* address) {
    for (auto it = list->begin(); it != list->end();) { HeapBase* heap = &*it++; if (heap->begin <= address && address < heap->end) { HeapBase* child = FindParentHeap(&heap->children, address); return child != nullptr ? child : heap; } }
    return nullptr;
}
inline HeapBase::HeapList& HeapBase::FindListContainHeap(HeapBase* heap) { HeapBase* parent = FindParentHeap(&RootHeapList, heap); return parent != nullptr ? parent->children : RootHeapList; }
// 0x1115d40 _ZN2nn3atk6detail3fnd8HeapBase10InitializeEjPvS4_t
void HeapBase::Initialize(u32 sig, void* b, void* e, u16 flags) {
    signature = sig; begin = b; end = e; attribute = static_cast<u8>(flags);
    if (flags & Option_DebugFill) { const u32 size = static_cast<u32>(reinterpret_cast<u64>(e) - reinterpret_cast<u64>(b)); memset(b, FillValueNoUse, size); }
    FindListContainHeap(this).push_back(*this);
}
// 0x1115dd0 _ZN2nn3atk6detail3fnd8HeapBase8FinalizeEv
void HeapBase::Finalize() { HeapList& list = FindListContainHeap(this); list.erase(list.iterator_to(*this)); signature = 0; }
// 0x1115e60 _ZN2nn3atk6detail3fnd8HeapBase14FillFreeMemoryEPvm
void HeapBase::FillFreeMemory(void* address, size_t size) { if (GetOptionFlag() & Option_DebugFill) memset(address, FillValueFree, size); }
// 0x1115e80 _ZN2nn3atk6detail3fnd8HeapBase15FillAllocMemoryEPvm
void HeapBase::FillAllocMemory(void* address, size_t size) { if (attribute & Option_ZeroClear) memset(address, 0, size); else if (attribute & Option_DebugFill) memset(address, FillValueAlloc, size); }
} } } }
