// nn::atk::detail: the heaps for sound data. fnd::FrameHeapImpl hands out memory from both ends of a buffer and goes back to a recorded state,
// FrameHeap divides it into sections and calls the owner of each block back before the memory goes away. Class names follow the public library.
#pragma once
#include "sdk/base.h"
namespace nn { namespace atk { namespace detail {
namespace fnd {
class HeapBase {                                                           // 0x40 bytes
public:
    typedef util::IntrusiveList<HeapBase, 0> HeapList; enum Option { Option_ZeroClear = 1, Option_DebugFill = 2 };
    void Initialize(u32 signature, void* begin, void* end, u16 option); void Finalize();   // 0x1115d40, 0x1115dd0
    static HeapBase* FindParentHeap(HeapList* list, const void* address);  // 0x1115cd0
    static HeapList& FindListContainHeap(HeapBase* heap);
    void LockHeap(); void UnlockHeap(); void FillFreeMemory(void* address, size_t size); void FillAllocMemory(void* address, size_t size);   // 0x1115e40, 0x1115e50, 0x1115e60, 0x1115e80
    u8 GetOptionFlag() const { return option.value; }
    util::IntrusiveListNode link; void* begin; void* end; u32 signature; HeapList children; union { u32 attribute; struct { u8 value; } option; };   // 0x10, 0x18, 0x20, 0x28, 0x38
};
class FrameHeapImpl : public HeapBase {                                    // 0x58 bytes
public:
    enum FreeMode { FreeMode_Front = 1, FreeMode_Rear = 2, FreeMode_All = 3 }; struct HeapState { u32 tag; void* head; void* tail; HeapState* previous; };
    static FrameHeapImpl* Create(void* address, size_t size, u16 option); void* Destroy();   // 0x1115960, 0x11159e0
    void* Alloc(size_t size, int alignment); void Free(int mode); bool RecordState(u32 tag); bool FreeByState(u32 tag);   // 0x1115a10, 0x1115ae0, 0x1115b80, 0x1115c20
private:
    void* AllocFromHead(u32 size, int alignment);
    void* head; void* tail; HeapState* state;                              // 0x40, 0x48, 0x50
};
}
class FrameHeap {                                                          // 0x18 bytes
public:
    typedef void (*DisposeCallback)(void* address, size_t size, void* argument); typedef void (*HeapCacheCallback)(void* argument);
    FrameHeap(); ~FrameHeap(); bool Create(void* address, size_t size); void Destroy(); void Clear();   // 0x1109ce0, 0x1109cf0, 0x1109d70, 0x1109d30, 0x110a0e0
    void* Alloc(size_t size, DisposeCallback callback, void* argument, HeapCacheCallback cacheCallback, void* cacheArgument);   // 0x110a160
    int SaveState(); void LoadState(int level);                            // 0x110a1f0, 0x110a2e0
private:
    struct Block {                                                         // 0x40 bytes
        Block(void* a, size_t n, DisposeCallback c, void* p, HeapCacheCallback c2, void* p2) : address(a), size(n), callback(c), argument(p), cacheCallback(c2), cacheArgument(p2) {}
        util::IntrusiveListNode link; void* address; size_t size; DisposeCallback callback; void* argument; HeapCacheCallback cacheCallback; void* cacheArgument;
    };
    typedef util::IntrusiveList<Block, 0> BlockList;
    struct Section {                                                       // 0x28 bytes
        Section() : padding() { isCallbackEnabled = true; link.prev = &link; link.next = &link; } ~Section() { Clear(); }   // the game sets the link last
        void Clear() {
            if (isCallbackEnabled) { for (BlockList::iterator it = blocks.end(); it != blocks.begin();) { it.node = it.node->prev; Block& block = *it; if (block.callback != nullptr) { block.callback(block.address, block.size, block.argument); } if (block.cacheCallback != nullptr) { block.cacheCallback(block.cacheArgument); } } } blocks.clear();
        }
        util::IntrusiveListNode link; BlockList blocks; bool isCallbackEnabled; u8 padding[7];
    };
    typedef util::IntrusiveList<Section, 0> SectionList;
    bool NewSection() { void* p = heap->Alloc(sizeof(Section), 4); if (p == nullptr) return false; Section* section = new (p) Section(); sections.push_back(*section); return true; }
    bool CallMergedCallback(int level); void ClearSection();               // 0x1109e40
    Section& GetLastSection() { return *SectionList::ToItem(sections.end().node->prev); }
    void RemoveSection(Section& section) { section.~Section(); sections.erase(sections.iterator_to(section)); }
    fnd::FrameHeapImpl* heap; SectionList sections;
};
} } }
