// nn::atk::detail::FrameHeap: a heap of sections; every block names two functions that are called before its memory goes away.
// The class names follow the public library, the rest are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_FrameHeap.h"
namespace nn { namespace atk { namespace detail {
// If all blocks have the same functions, they are called once for the whole range.
__attribute__((always_inline)) inline bool FrameHeap::CallMergedCallback(int level) {
    int count = sections.size(); bool isSame = true; char* end = nullptr; char* begin = nullptr;
    void* cacheArgument = nullptr; HeapCacheCallback cacheCallback = nullptr; void* argument = nullptr; DisposeCallback callback = nullptr;
    for (util::IntrusiveListNode* p = &sections.root; sections.root.next != p;) {
        p = p->prev; Section& section = *SectionList::ToItem(p);
        if (end == nullptr && section.blocks.size() != 0) {
            const Block& last = *BlockList::ToItem(section.blocks.root.prev); end = static_cast<char*>(last.address) + last.size;
            callback = last.callback; argument = last.argument; cacheCallback = last.cacheCallback; cacheArgument = last.cacheArgument;
        }
        --count;
        for (auto it = section.blocks.begin(); it != section.blocks.end();) {
            const Block& block = *it++; const bool isEqual = (callback == block.callback) & (argument == block.argument) & (cacheCallback == block.cacheCallback) & (cacheArgument == block.cacheArgument);
            isSame &= isEqual; if (!isEqual) break;
        }
        if (count == level) { begin = reinterpret_cast<char*>(&section); break; }
    }
    if (isSame && end != nullptr) { if (callback != nullptr) callback(begin, end - begin, argument); return true; }
    return false;
}
// 0x1109d30 _ZN2nn3atk6detail9FrameHeap7DestroyEv
void FrameHeap::Destroy() { if (heap != nullptr) { ClearSection(); heap->Free(fnd::FrameHeapImpl::FreeMode_All); heap->Destroy(); heap = nullptr; } }
// 0x1109d70 _ZN2nn3atk6detail9FrameHeap6CreateEPvm
bool FrameHeap::Create(void* address, size_t size) {
    Destroy();
    const u64 end = reinterpret_cast<u64>(address) + size; address = reinterpret_cast<void*>((reinterpret_cast<u64>(address) + 3) & ~3ul); if (reinterpret_cast<u64>(address) > end) return false;
    heap = fnd::FrameHeapImpl::Create(address, end - reinterpret_cast<u64>(address), 0); if (heap == nullptr) return false;
    return NewSection();
}
// OPEN 0x1109e40 _ZN2nn3atk6detail9FrameHeap12ClearSectionEv: the address of the list is used as [this+8] where the game keeps it in a register; order of the loads of one block
void FrameHeap::ClearSection() {
    const bool isDone = CallMergedCallback(0);
    while (!sections.empty()) { Section& section = GetLastSection(); if (isDone) section.isCallbackEnabled = false; RemoveSection(section); }
}
// 0x110a0e0 _ZN2nn3atk6detail9FrameHeap5ClearEv
void FrameHeap::Clear() { ClearSection(); heap->Free(fnd::FrameHeapImpl::FreeMode_All); NewSection(); }
// 0x110a160 _ZN2nn3atk6detail9FrameHeap5AllocEmPFvPvmS3_ES3_PFvS3_ES3_
void* FrameHeap::Alloc(size_t size, DisposeCallback callback, void* argument, HeapCacheCallback cacheCallback, void* cacheArgument) {
    char* p = static_cast<char*>(heap->Alloc((size + 0x7f) & ~0x3ful, 0x40)); if (p == nullptr) return nullptr;
    void* address = p + sizeof(Block); Block* block = new (p) Block(address, size, callback, argument, cacheCallback, cacheArgument);
    SectionList::ToItem(sections.root.prev)->blocks.push_back(*block); return address;
}
// 0x110a1f0 _ZN2nn3atk6detail9FrameHeap9SaveStateEv
int FrameHeap::SaveState() {
    if (!heap->RecordState(sections.size())) return -1;
    if (!NewSection()) { heap->FreeByState(0); return -1; }
    int level = -1; for (auto it = sections.begin(); it != sections.end(); ++it) ++level; return level;
}
// OPEN 0x110a2e0 _ZN2nn3atk6detail9FrameHeap9LoadStateEi: the address of the list is used as [this+8] where the game keeps it in a register; order of the loads of one block
void FrameHeap::LoadState(int level) {
    if (level == 0) { Clear(); return; }
    const bool isDone = CallMergedCallback(level);
    while (sections.size() > level) { Section& section = GetLastSection(); if (isDone) section.isCallbackEnabled = false; RemoveSection(section); }
    heap->FreeByState(level); heap->RecordState(sections.size()); NewSection();
}
} } }
