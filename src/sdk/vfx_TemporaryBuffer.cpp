// nn::vfx: memory for the constants of one frame. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
Heap* GetStaticHeap();                                                     // 0x1193cd0
// 0x11af0c0 _ZN2nn3vfx6detail15TemporaryBuffer10InitializeEPNS_3gfx6detail6DeviceEmi
bool TemporaryBuffer::Initialize(gfx::detail::Device* device, size_t n, int count) {
    index = 0; bufferCount = count; gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = 0x10; size = util::AlignUp(n, gfx::detail::Buffer::GetBufferAlignment(device, info));
    if (!memory[0].Initialize(device, GetStaticHeap(), 0x10, size)) { return false; } memory[0].buffer.GetGpuAddress(&memory[0].address);
    if (!memory[1].Initialize(device, GetStaticHeap(), 0x10, size)) { return false; } memory[1].buffer.GetGpuAddress(&memory[1].address);
    if (bufferCount == 3) { if (!memory[2].Initialize(device, GetStaticHeap(), 0x10, size)) { return false; } memory[2].buffer.GetGpuAddress(&memory[2].address); }
    isReady = true; return true;
}
// 0x11af200 _ZN2nn3vfx6detail15TemporaryBuffer8FinalizeEPNS_3gfx6detail6DeviceE
void TemporaryBuffer::Finalize(gfx::detail::Device* device) {
    Heap* heap = GetStaticHeap(); memory[0].Finalize(device, heap); heap = GetStaticHeap(); memory[1].Finalize(device, heap); if (bufferCount == 3) { heap = GetStaticHeap(); memory[2].Finalize(device, heap); }
}
// OPEN 0x11af320 _ZN2nn3vfx6detail15TemporaryBuffer8AllocateEPNS_3gfx6detail10GpuAddressEm: the two early exits set the result to 0 in one block of their own there, here they share the block of the failure
void* TemporaryBuffer::Allocate(gfx::detail::GpuAddress* out, size_t n) {
    void* p = nullptr; if (n != 0 && isReady) { p = memory[index].Allocate(n); if (p != nullptr) { memory[index].GetGpuAddress(out, p); used[index] += util::AlignUp(n, memory[index].alignment); } else { ReportEmitter(nullptr, 0x800); Warning("TemporaryBuffer Allocation Failed. Allocation size : %d Byte.\n", n); Warning("Current TemporaryBuffer Allocation : %d/%d.\n", used[index], size); } } return p;
}
} } }
