// nn::atk::detail::fnd::FrameHeapImpl: a buffer from which memory is taken at both ends. The names follow the public library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_FrameHeap.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
namespace { inline void* RoundUp(void* p, u64 n) { return reinterpret_cast<void*>((reinterpret_cast<u64>(p) + n - 1) & ~(n - 1)); } inline void* RoundDown(void* p, u64 n) { return reinterpret_cast<void*>(reinterpret_cast<u64>(p) & ~(n - 1)); }
inline u32 GetOffset(const void* begin, const void* end) { return static_cast<u32>(reinterpret_cast<u64>(end) - reinterpret_cast<u64>(begin)); } }
// 0x1115ae0 _ZN2nn3atk6detail3fnd13FrameHeapImpl4FreeEi
void FrameHeapImpl::Free(int mode) {
    LockHeap();
    if (mode & FreeMode_Front) { FillFreeMemory(begin, GetOffset(begin, head)); head = begin; state = nullptr; }
    if (mode & FreeMode_Rear) { FillFreeMemory(tail, GetOffset(tail, end)); for (HeapState* p = state; p != nullptr; p = p->previous) p->tail = end; tail = end; }
    UnlockHeap();
}
// 0x1115b80 _ZN2nn3atk6detail3fnd13FrameHeapImpl11RecordStateEj
bool FrameHeapImpl::RecordState(u32 tag) {
    LockHeap(); bool result; void* const oldHead = head;
    void* p = AllocFromHead(sizeof(HeapState), 4);
    if (p != nullptr) { HeapState* s = static_cast<HeapState*>(p); s->tail = nullptr; s->previous = nullptr; s->head = oldHead; s->tag = tag; s->tail = tail; s->previous = state; state = s; result = true; } else result = false;
    UnlockHeap(); return result;
}
inline void* FrameHeapImpl::AllocFromHead(u32 size, int alignment) { void* p = RoundUp(head, alignment); void* e = static_cast<char*>(p) + size; if (e > tail) return nullptr; FillAllocMemory(head, GetOffset(head, e)); head = e; return p; }
// 0x1115c20 _ZN2nn3atk6detail3fnd13FrameHeapImpl11FreeByStateEj
bool FrameHeapImpl::FreeByState(u32 tag) {
    LockHeap(); HeapState* p = state; bool result;
    if (tag != 0) for (; p != nullptr; p = p->previous) if (p->tag == tag) break;
    if (p != nullptr) {
        void* const oldHead = head; void* const oldTail = tail; head = p->head; tail = p->tail; state = p->previous;
        FillFreeMemory(head, GetOffset(head, oldHead)); FillFreeMemory(oldTail, GetOffset(oldTail, tail)); result = true;
    } else result = false;
    UnlockHeap(); return result;
}
} } } }
