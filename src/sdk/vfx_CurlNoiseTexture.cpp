// nn::vfx: the table of the curl noise as a picture with three dimensions, for the shaders. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/nvn.h"
#include "sdk/vfx.h"
extern "C" { extern void (*pfnc_nvnTextureWriteTexels)(const NVNtexture*, const NVNtextureView*, const NVNcopyRegion*, const void*); extern void (*pfnc_nvnTextureFlushTexels)(const NVNtexture*, const NVNtextureView*, const NVNcopyRegion*); }
inline void nvnTextureWriteTexels(const NVNtexture* texture, const NVNtextureView* view, const NVNcopyRegion* region, const void* p) { pfnc_nvnTextureWriteTexels(texture, view, region, p); }
inline void nvnTextureFlushTexels(const NVNtexture* texture, const NVNtextureView* view, const NVNcopyRegion* region) { pfnc_nvnTextureFlushTexels(texture, view, region); }
namespace nn { namespace vfx { namespace detail {
extern const __attribute__((visibility("hidden"))) u8 g_CurlNoise[32][32][32][3];                                // 0x170cca4
void* AllocateStaticMemory(size_t size, size_t alignment);                 // 0x1193ce0
struct CurlNoiseTexture {
    void Initialize(gfx::detail::Device* device, Heap* heap);
    gfx::detail::MemoryPool pool; gfx::detail::TextureView view; gfx::detail::Texture texture; void* start; size_t size; void* memory; size_t memorySize;        // 0x120, 0x168, 0x240
};
// 0x11993f0 _ZN2nn3vfx6detail16CurlNoiseTexture10InitializeEPNS_3gfx6detail6DeviceEPNS1_4HeapE
void CurlNoiseTexture::Initialize(gfx::detail::Device* device, Heap* heap) {
    gfx::detail::TextureInfo info; info.SetDefault(); info.width = 32; info.height = 32; info.depth = 32; info.storageDimension = 3; info.format = 0xb01; info.access = 0x20;
    gfx::detail::MemoryPoolInfo poolInfo; poolInfo.SetDefault(); poolInfo.flags = 0x24; const size_t alignment = gfx::detail::Texture::CalculateMipDataAlignment(device, info); const size_t poolAlignment = gfx::detail::MemoryPool::GetMemoryAlignment(device, poolInfo);
    size = 32 * 32 * 32 * 4; const size_t bytes = size + alignment; memorySize = bytes; const size_t unit = gfx::detail::MemoryPool::GetSizeGranularity(device, poolInfo); memorySize = (bytes + unit - 1) & ~(unit - 1);
    memory = AllocateStaticMemory(memorySize, poolAlignment); poolInfo.SetMemory(memory, memorySize); pool.Initialize(device, poolInfo); start = static_cast<u8*>(memory) + alignment;
    u32* pixels = static_cast<u32*>(heap->Allocate(32 * 32 * 32 * 4, 128));
    for (int x = 0; x < 32; ++x) { for (int y = 0; y < 32; ++y) { for (int z = 0; z < 32; ++z) {
        const u8 r = g_CurlNoise[x][y][z][0] + 128, g = g_CurlNoise[x][y][z][1] + 128, b = g_CurlNoise[x][y][z][2] + 128; pixels[x * 1024 + y * 32 + z] = 0xff000000 | r << 16 | g << 8 | b;
    } } }
    info.mipCount = 1; texture.Initialize(device, info, &pool, alignment, size); { gfx::detail::TextureViewInfo viewInfo; viewInfo.dimension = 2; viewInfo.texture = &texture; viewInfo.format = 0xb01; view.Initialize(device, viewInfo); }
    { NVNcopyRegion region; region.xoffset = 0; region.yoffset = 0; region.zoffset = 0; region.width = 32; region.height = 32; region.depth = 32; nvnTextureWriteTexels(reinterpret_cast<NVNtexture*>(texture.data[1]), nullptr, &region, pixels); nvnTextureFlushTexels(reinterpret_cast<NVNtexture*>(texture.data[1]), nullptr, &region); }
    heap->Free(pixels);
}
} } }
