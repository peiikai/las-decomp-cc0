// nn::gfx: pools of descriptors for buffers, textures and samplers, and the sizes of the channel formats. Names after nn::gfx as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx_State.h"
namespace nn {
namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }
#define NN_UNEXPECTED_DEFAULT ::nn::detail::UnexpectedDefaultImpl("", "", 0)
namespace gfx { namespace detail {
inline bool IsCompressed(int channelFormat) { return channelFormat >= 0x1a && channelFormat < 0x3b; }
inline int BlockWidth(int channelFormat) { switch (channelFormat) { case 0x27: case 0x29: return 16; case 0x28: case 0x2a: case 0x2b: case 0x32: case 0x33: case 0x34: return 8; case 0x2c: case 0x2d: return 4; case 0x2e: case 0x2f: return 5; case 0x30: case 0x31: return 6; case 0x35: case 0x36: case 0x37: case 0x38: return 10; case 0x39: case 0x3a: return 12; default: return 4; } }
inline int BlockHeight(int channelFormat) { switch (channelFormat) { case 0x27: case 0x28: case 0x29: case 0x2a: case 0x34: case 0x37: return 8; case 0x2b: case 0x2c: case 0x2d: case 0x2e: return 4; case 0x2f: case 0x30: case 0x32: case 0x35: return 5; case 0x31: case 0x33: case 0x36: return 6; case 0x38: case 0x39: return 10; case 0x3a: return 12; default: return 4; } }
inline int BytePerPixel(int channelFormat) {
    switch (channelFormat) { case 0x1a: case 0x1d: case 0x21: case 0x23: case 0x24: case 0x25: case 0x2b: case 0x2c: return 8; case 0x1b: case 0x1c: case 0x1e: case 0x1f: case 0x20: case 0x22: case 0x26: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: case 0x3a: return 16; case 0x27: case 0x28: case 0x29: case 0x2a: return 32; case 0x3b: return 2; default: break; }
    if (channelFormat < 3) { return 1; } if (channelFormat < 0xb) { return 2; } if (channelFormat < 0x15) { return 4; } if (channelFormat < 0x18) { return 8; } if (channelFormat == 0x18) { return 12; }
    return 16;
}
// 0x113ff30 _ZN2nn3gfx6detail13GetBlockWidthEi
int GetBlockWidth(int channelFormat) { return BlockWidth(channelFormat); }
// 0x113ff60 _ZN2nn3gfx6detail14GetBlockHeightEi
int GetBlockHeight(int channelFormat) { return BlockHeight(channelFormat); }
// 0x113ff90 _ZN2nn3gfx6detail18IsCompressedFormatEi
bool IsCompressedFormat(int channelFormat) { return IsCompressed(channelFormat); }
// 0x113ffa0 _ZN2nn3gfx6detail15GetBytePerPixelEi
int GetBytePerPixel(int channelFormat) { return BytePerPixel(channelFormat); }
// 0x1140010 _ZN2nn3gfx6detail11GetRowPitchEji
size_t GetRowPitch(u32 width, int channelFormat) { if (IsCompressed(channelFormat)) { const u32 blockWidth = BlockWidth(channelFormat); width = (width + blockWidth - 1) / blockWidth; } return BytePerPixel(channelFormat) * width; }
// 0x11400d0 _ZN2nn3gfx6detail17GetImageDimensionEibb
int GetImageDimension(int storageDimension, bool isArray, bool isMultisample) {
    switch (storageDimension) {
        case 1: return isArray ? 4 : 0;
        case 2: if (isArray) { return isMultisample ? 7 : 5; } return isMultisample ? 6 : 1;
        case 3: return 2;
        default: NN_UNEXPECTED_DEFAULT;
    }
}
struct BufferDescriptor { u64 address; u32 size, pad; };
struct DescriptorPoolInfoData { u8 type; int slotCount; };                  // 0, 4
struct MemoryPoolData { NVNmemoryPool* pool; u8* memory; };                 // 0, 8
struct DescriptorPoolData { u8 state, type, isBegun : 1; int slotCount, reservedSlots; NVNdescriptorPool* pool; u8 storage[0x20]; };        // 0, 1, 2, 4, 8, 0x10, 0x18
enum { DescriptorPoolType_BufferView, DescriptorPoolType_TextureView, DescriptorPoolType_Sampler };
// 0x1140140 _ZN2nn3gfx6detail27CalculateDescriptorPoolSizeEPKNS1_10DeviceDataERKNS1_22DescriptorPoolInfoDataE
size_t CalculateDescriptorPoolSize(const DeviceData* device, const DescriptorPoolInfoData& info) {
    switch (info.type) {
        case DescriptorPoolType_TextureView: { int reserved = 0; GetInteger(device->device, 0x11, &reserved); int size = 0; GetInteger(device->device, 0xf, &size); return static_cast<size_t>(info.slotCount) * size; }
        case DescriptorPoolType_Sampler: { int reserved = 0; GetInteger(device->device, 0x12, &reserved); int size = 0; GetInteger(device->device, 0x10, &size); return static_cast<size_t>(info.slotCount) * size; }
        case DescriptorPoolType_BufferView: return info.slotCount * sizeof(BufferDescriptor);
        default: NN_UNEXPECTED_DEFAULT;
    }
}
// 0x1140230 _ZN2nn3gfx6detail26GetDescriptorPoolAlignmentEPKNS1_10DeviceDataERKNS1_22DescriptorPoolInfoDataE
size_t GetDescriptorPoolAlignment(const DeviceData* device, const DescriptorPoolInfoData& info) {
    switch (info.type) {
        case DescriptorPoolType_TextureView: { int size = 0; GetInteger(device->device, 0xf, &size); return size; }
        case DescriptorPoolType_Sampler: { int size = 0; GetInteger(device->device, 0x10, &size); return size; }
        case DescriptorPoolType_BufferView: return 4;
        default: NN_UNEXPECTED_DEFAULT;
    }
}
// 0x1140310 _ZN2nn3gfx6detail24InitializeDescriptorPoolEPNS1_18DescriptorPoolDataEPKNS1_10DeviceDataERKNS1_22DescriptorPoolInfoDataEPKNS1_14MemoryPoolDataElm
void InitializeDescriptorPool(DescriptorPoolData* self, const DeviceData* device, const DescriptorPoolInfoData& info, const MemoryPoolData* memoryPool, ptrdiff_t offset, size_t) {
    const u8 type = info.type; self->type = type; self->slotCount = info.slotCount;
    if (type == DescriptorPoolType_BufferView) { self->pool = reinterpret_cast<NVNdescriptorPool*>(memoryPool->memory + offset); }
    else {
        self->pool = reinterpret_cast<NVNdescriptorPool*>(self->storage); int reserved = 0; int largest = 0;
        if (type == DescriptorPoolType_TextureView) { GetInteger(device->device, 0x11, &reserved); GetInteger(device->device, 0x24, &largest); nvnTexturePoolInitialize(self->pool, memoryPool->pool, offset, info.slotCount); }
        else { GetInteger(device->device, 0x12, &reserved); GetInteger(device->device, 0x25, &largest); nvnSamplerPoolInitialize(self->pool, memoryPool->pool, offset, info.slotCount); }
        self->reservedSlots = reserved;
    }
    self->isBegun = false; self->state = 1;
}
// OPEN 0x1140430 _ZN2nn3gfx6detail22FinalizeDescriptorPoolEPNS1_18DescriptorPoolDataEPKNS1_10DeviceDataE: the two types are tested in the other order
void FinalizeDescriptorPool(DescriptorPoolData* self, const DeviceData*) {
    switch (self->type) { case DescriptorPoolType_TextureView: nvnTexturePoolFinalize(self->pool); break; case DescriptorPoolType_Sampler: nvnSamplerPoolFinalize(self->pool); break; default: break; }
    self->pool = nullptr; self->state = 0;
}
} } }
