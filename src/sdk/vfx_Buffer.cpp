// nn::vfx: memory for the graphics chip, given out in blocks that are kept in the order of their addresses. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx.h"
inline void* operator new[](size_t, void* p) noexcept { return p; }
namespace nn { namespace vfx { namespace detail {
// 0x1190d30 _ZN2nn3vfx6detail9GpuBuffer10InitializeERKNS2_13InitializeArgE
bool GpuBuffer::Initialize(const InitializeArg& arg) {
    memory = arg.memory; size = arg.size; capacity = static_cast<int>((arg.blockMemorySize - 0x20) / sizeof(Block)); blocks = new (arg.blockMemory) Block[capacity]; freeBlock = blocks; used.clear();
    gfx::detail::MemoryPoolInfo poolInfo; poolInfo.SetDefault(); poolInfo.flags = arg.poolFlags; gfx::detail::MemoryPool::GetMemoryAlignment(arg.device, poolInfo); poolInfo.SetMemory(arg.memory, arg.size); pool.Initialize(arg.device, poolInfo);
    gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = arg.bufferAccess; info.SetSize(arg.size); buffer.Initialize(arg.device, info, &pool, 0, arg.size);
    alignment = gfx::detail::Buffer::GetBufferAlignment(arg.device, info); memory = static_cast<char*>(buffer.Map()); allocatedSize = 0; lastBlock = 0; delay = 2; buffer.GetGpuAddress(&address); return true;
}
// 0x1190ed0 _ZN2nn3vfx6detail9GpuBuffer8FinalizeEPNS_3gfx6detail6DeviceE
void GpuBuffer::Finalize(gfx::detail::Device* device) { waiting.clear(); buffer.Finalize(device); pool.Finalize(device); }
inline char* AlignUp(char* p, size_t alignment) { return reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(p) + alignment - 1) & ~(alignment - 1)); }
// 0x1190f40 _ZN2nn3vfx6detail9GpuBuffer8AllocateElm
void* GpuBuffer::Allocate(ptrdiff_t length, size_t alignment_) {
    if (capacity <= usedCount) { Warning("GpuBuffer management domain is lacking. \n"); return nullptr; }
    Block* block = GetFreeBlock(); char* last = memory;
    for (auto it = used.begin(); it != used.end(); ++it) {
        char* const address = it->address; char* p = AlignUp(last, alignment_); if (static_cast<ptrdiff_t>(address - p) >= length) { block->address = p; block->size = length; used.insert(it, *block); freeBlock = nullptr; ++usedCount; allocatedSize += block->size; return block->address; }
        last = it->address + it->size;
    }
    char* begin = memory; char* p = AlignUp(last, alignment_); if (static_cast<ptrdiff_t>(begin + size - p) < length) { ReportEmitter(nullptr, 0x1000); Warning("GpuBuffer Allocation Failed. Allocated size : %d Byte.\n", length); Warning("Current GpuBuffer Allocation : %d/%d.\n", allocatedSize, size); return nullptr; }
    block->address = p; block->size = length; used.push_back(*block); freeBlock = nullptr; ++usedCount; allocatedSize += block->size; return block->address;
}
// 0x1191140 _ZN2nn3vfx6detail9GpuBuffer4FreeEPvb
void GpuBuffer::Free(void* p, bool isNow) {
    if (p == nullptr) { return; }
    if (isNow) { Release(p); }
    else { for (auto it = used.begin(), end = used.end(); it != end; ++it) { if (it->address == p) { it->delay = delay; waiting.push_back(*it); return; } } }
}
// 0x1191210 _ZN2nn3vfx6detail9GpuBuffer6UpdateEv
void GpuBuffer::Update() {
    for (auto it = waiting.begin(); it != waiting.end();) { auto current = it++; if (current->delay == 0) { waiting.erase(current); Release(current->address); } else { --current->delay; } }
}
// 0x11afae0 _ZN2nn3vfx6detail14ConstantMemory10InitializeEPNS_3gfx6detail6DeviceEPNS1_4HeapEjm
bool ConstantMemory::Initialize(gfx::detail::Device* device, Heap* heap, u32 access, size_t n) {
    if (isReady) { return true; }
    size = n; memory = nullptr; memorySize = 0; gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = access;
    gfx::detail::MemoryPoolInfo poolInfo; poolInfo.SetDefault(); poolInfo.flags = 0x22; alignment = gfx::detail::Buffer::GetBufferAlignment(device, info); const size_t poolAlignment = gfx::detail::MemoryPool::GetMemoryAlignment(device, poolInfo);
    const size_t bytes = size; memorySize = bytes; const size_t unit = gfx::detail::MemoryPool::GetSizeGranularity(device, poolInfo); memorySize = (bytes + unit - 1) & ~(unit - 1);
    memory = heap->Allocate(memorySize, poolAlignment); if (memory == nullptr) { return false; }
    poolInfo.SetMemory(memory, memorySize); pool.Initialize(device, poolInfo); info.SetSize(size); buffer.Initialize(device, info, &pool, 0, memorySize); isReady = true; return true;
}
// 0x11afca0 _ZN2nn3vfx6detail16DynamicAttribute6CreateEPNS1_9GpuBufferEim
bool DynamicAttribute::Create(GpuBuffer* b, int n, size_t bytes) {
    size = util::AlignUp(bytes, b->alignment); count = n; buffer = b; total = size * n; memory = buffer->Allocate(total, buffer->alignment); if (memory == nullptr) { return false; }
    used = 0;
    pointers[0] = Allocate(size); b->GetGpuAddress(&address[0], pointers[0]); pointers[1] = Allocate(size); b->GetGpuAddress(&address[1], pointers[1]); if (count == 3) { pointers[2] = Allocate(size); b->GetGpuAddress(&address[2], pointers[2]); }
    return true;
}
} } }
