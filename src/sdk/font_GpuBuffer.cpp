// nn::font::GpuBuffer: the buffers that hold the constants and vertices of the text of one frame.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font.h"
namespace nn { namespace font {
// OPEN 0x111b420 _ZN2nn4font9GpuBuffer10InitializeEPNS_3gfx6detail6DeviceERKNS1_13InitializeArgE: 12 words, the registers of the two loop pointers are exchanged
bool GpuBuffer::Initialize(gfx::detail::Device* device, const InitializeArg& arg) {
    gfx::detail::BufferInfo info; info.SetDefault(); info.access = arg.access; alignment = gfx::detail::Buffer::GetBufferAlignment(device, info);
    if (arg.isEmpty) { isEmpty = true; return true; }
    size = arg.size; count = arg.count; info.SetSize(size);
    buffers = static_cast<gfx::detail::Buffer*>(arg.allocate(sizeof(gfx::detail::Buffer) * count, 4, arg.userData));
    addresses = static_cast<gfx::detail::GpuAddress*>(arg.allocate(sizeof(gfx::detail::GpuAddress) * count, 4, arg.userData));
    for (u32 i = 0; i < count; ++i) {
new (&buffers[i]) gfx::detail::Buffer(); { const ptrdiff_t offset = ((size + alignment - 1) & -alignment) * i + arg.offset; buffers[i].Initialize(device, info, arg.pool, offset, size); }buffers[i].GetGpuAddress(&addresses[i]);
    }
    if (arg.isConcurrent) {
        isConcurrent = true; position.shared[0] = static_cast<std::atomic<u64>*>(arg.allocate(8, 4, arg.userData)); position.shared[1] = static_cast<std::atomic<u64>*>(arg.allocate(8, 4, arg.userData));
    }
    return true;
}
// 0x111b5a0 _ZN2nn4font9GpuBuffer8FinalizeEPNS_3gfx6detail6DeviceEPFvPvS6_ES6_
void GpuBuffer::Finalize(gfx::detail::Device* device, FreeFunction free, void* userData) {
    if (isConcurrent) { free(position.shared[0], userData); free(position.shared[1], userData); }
    if (buffers != nullptr) { for (u32 i = 0; i < count; ++i) buffers[i].Finalize(device); free(buffers, userData); }
    if (addresses != nullptr) free(addresses, userData);
    buffers = nullptr; addresses = nullptr; size = 0; alignment = 0; count = 0; index = -1; usedIndex = 0; mapped = nullptr;
}
// 0x111b690 _ZN2nn4font9GpuBuffer3MapEi
void GpuBuffer::Map(int i) {
    if (index >= 0) return;
    index = i; if (buffers != nullptr) mapped = static_cast<u8*>(buffers[i].Map());
    ResetPosition();
}
// 0x111b710 _ZN2nn4font9GpuBuffer5UnmapEv
void GpuBuffer::Unmap() {
    if (index < 0) return;
    if (buffers != nullptr) buffers[index].Unmap();
    index = -1; mapped = nullptr; ResetPosition();
}
} }
