// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the buffers that every quad without its own constants uses, and the target that a texture is drawn into. Names are guesses.
#include <string.h>
#include "sdk/ui2d.h"
#include "sdk/gfx.h"
namespace nn { namespace gfx { namespace detail {
struct TextureViewData; struct DeviceData; struct ViewportScissorStateData;
struct TargetViewInfoData { u8 dimension; u16 mipLevel; int format, arrayStart, arrayLength; u64 p10; const void* texture; u64 p20[2]; };
struct TargetViewInfo : TargetViewInfoData { TargetViewInfo() : TargetViewInfoData() { SetDefault(); } void SetDefault(); };       // 0x113e210
struct ViewportStateInfoData { float x, y, width, height, minDepth, maxDepth; u64 p18[3]; }; struct ViewportStateInfo : ViewportStateInfoData { ViewportStateInfo() : ViewportStateInfoData() { SetDefault(); } void SetDefault(); };       // 0x113e120
struct ScissorStateInfoData { int x, y, width, height; u64 p10[2]; }; struct ScissorStateInfo : ScissorStateInfoData { ScissorStateInfo() : ScissorStateInfoData() { SetDefault(); } void SetDefault(); };       // 0x113e130
struct ViewportScissorStateInfoData { u8 isScissorEnabled : 1, rest : 7; u16 viewportCount, scissorCount; const ViewportStateInfo* viewports; const ScissorStateInfo* scissors; u64 p18; };
struct ViewportScissorStateInfo : ViewportScissorStateInfoData { ViewportScissorStateInfo() : ViewportScissorStateInfoData() { SetDefault(); } void SetDefault(); };       // 0x113e140
void InitializeColorTargetView(TextureViewData* self, DeviceData* device, const TargetViewInfoData& info);       // 0x1147af0
void InitializeViewportScissorState(ViewportScissorStateData* self, DeviceData* device, const ViewportScissorStateInfo& info);       // 0x1146cc0
} } }
namespace nn { namespace ui2d {
using namespace gfx::detail;
class SharedBuffers {                                                      // the start of GraphicsResource
public:
    void Initialize(gfx::detail::Device* device, MemoryPool* pool, ptrdiff_t offset);
    UNKNOWN(0, 0x50); void* memory; UNKNOWN(58, 0x88); MemoryPool ownPool; Buffer constants; gfx::detail::GpuAddress constantAddress; Buffer indices; gfx::detail::GpuAddress indexAddress;       // 0x50, 0x88, 0x1a8, 0x1f0, 0x200, 0x248
};
// 0x1152ac0 _ZN2nn4ui2d13SharedBuffers10InitializeEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void SharedBuffers::Initialize(gfx::detail::Device* device, MemoryPool* pool, ptrdiff_t offset) {
    size_t indexAlignment, alignment, poolAlignment, granularity; ptrdiff_t constantOffset, indexOffset; int padding;
    { BufferInfo info; info.SetDefault(); info.GetAccess() = 8; indexAlignment = Buffer::GetBufferAlignment(device, info); }
    const int a = indexAlignment; padding = ((a + 0x1f) & -a) - 0x20; const ptrdiff_t step = padding; constantOffset = pool == nullptr ? 0 : offset; indexOffset = constantOffset + step + 0x20;
    { MemoryPoolInfo info; info.SetDefault(); info.flags = 0x22; granularity = MemoryPool::GetSizeGranularity(device, info); }
    { BufferInfo info; info.SetDefault(); info.GetAccess() = 4; alignment = Buffer::GetBufferAlignment(device, info); }
    { MemoryPoolInfo info; info.SetDefault(); info.flags = 0x22; poolAlignment = MemoryPool::GetMemoryAlignment(device, info); }
    if (pool == nullptr) {
        const size_t size = util::AlignUp(static_cast<size_t>(padding) + 0x2c, granularity); memory = Layout::AllocateMemory(size, alignment < poolAlignment ? poolAlignment : alignment);
        MemoryPoolInfo info; info.SetDefault(); info.flags = 0x22; info.SetMemory(memory, size); pool = &ownPool; pool->Initialize(device, info);
    }
    { BufferInfo info; info.SetDefault(); info.GetAccess() = 4; info.SetSize(0x20); constants.Initialize(device, info, pool, constantOffset, 0x20); }
    constants.GetGpuAddress(&constantAddress); float* v = static_cast<float*>(constants.Map()); v[0] = 0.0f; v[1] = 0.0f; v[2] = 1.0f; v[3] = 0.0f; v[4] = 0.0f; v[5] = 1.0f; v[6] = 1.0f; v[7] = 1.0f; constants.Unmap();
    { BufferInfo info; info.SetDefault(); info.GetAccess() = 8; info.SetSize(0xc); indices.Initialize(device, info, pool, indexOffset, 0xc); }
    indices.GetGpuAddress(&indexAddress); u16* t = static_cast<u16*>(indices.Map()); t[0] = 1; t[1] = 0; t[2] = 3; t[3] = 0; t[4] = 2; t[5] = 3; indices.Unmap();
}
extern int (*g_AllocateTexture)(void** texture, void** memory, void** view, void* layout, const ImageInfo* info, void* user, int slot); extern void* g_TextureUser;       // 0x1c95ab0, 0x1c95ab8
struct ImageInfoFields { u8 p0, dimension, p2[4]; u16 mipCount, arrayLength, pa; int format, access, width, height, depth; };
// 0x1173ae0 _ZN2nn4ui2d18CreateRenderTargetEPNS0_12RenderTargetEPNS_3gfx6DeviceEPNS0_6LayoutERKNS0_9ImageInfoEi
void CreateRenderTarget(RenderTarget* target, gfx::Device* device, Layout* layout, const ImageInfo& image, int slot) {
    const ImageInfoFields& fields = reinterpret_cast<const ImageInfoFields&>(image); DeviceData* data = reinterpret_cast<DeviceData*>(device); target->p30 = layout;
    target->slot = g_AllocateTexture(reinterpret_cast<void**>(&target->texture), &target->p20, &target->p28, layout, &image, g_TextureUser, slot); target->p8 = *static_cast<long*>(target->p28);
    { TargetViewInfo info; info.dimension = fields.arrayLength > 1 ? 6 : 1; info.arrayStart = 0; info.arrayLength = 1; info.format = fields.format; info.texture = target->texture; InitializeColorTargetView(reinterpret_cast<TextureViewData*>(&target->colorView), data, info); }
    ViewportScissorStateInfo info; info.isScissorEnabled = 1;
    ViewportStateInfo viewport; viewport.x = 0.0f; viewport.y = 0.0f; viewport.width = fields.width; viewport.height = fields.height;
    ScissorStateInfo scissor; scissor.x = 0; scissor.y = 0; scissor.width = fields.width; scissor.height = fields.height;
    info.viewports = &viewport; info.viewportCount = 1; info.scissors = &scissor; info.scissorCount = 1; InitializeViewportScissorState(reinterpret_cast<ViewportScissorStateData*>(&target->textureView), data, info);
    u16* size = reinterpret_cast<u16*>(&target->n10); const int width = fields.width, height = fields.height; size[0] = width; size[1] = height; target->nd0 = fields.format;
}
} }  // namespace nn::ui2d
