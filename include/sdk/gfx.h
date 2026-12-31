// nn::gfx: the graphics classes of the SDK as far as the other libraries use them. Member names after offsets are guesses.
#pragma once
#include "sdk/base.h"
#include <stddef.h>
#include <stdint.h>
namespace nn {
namespace gfx { struct ResShaderProgram; namespace detail {
class Device; class MemoryPool; class Texture; class TextureView; class Shader; class DescriptorSlotData;
struct BufferInfo { u32 size = 0, access = 0; u64 rest = 0; void SetDefault(); u32& GetAccess() { return access; } void SetSize(size_t n) { size = static_cast<u32>(n); } };   // 0x113dea0
struct MemoryPoolInfo { u32 flags = 0, size = 0; void* memory = nullptr; u64 rest[2] = {}; void SetDefault(); void SetSize(size_t n) { size = static_cast<u32>(n); } void SetMemory(void* p, size_t n) { memory = p; SetSize(n); } };       // 0x113dee0
struct GpuAddress { void* data = nullptr; u64 offset = 0; void Offset(ptrdiff_t n) { data = static_cast<u8*>(data) + n; } };
class Buffer {                                                             // 0x48 bytes
public:
    static size_t GetBufferAlignment(Device* device, const BufferInfo& info);   // 0x113e2b0
    Buffer();                                                              // 0x113e3e0
    ~Buffer();                                                             // 0x113e400
    void Initialize(Device* device, const BufferInfo& info, MemoryPool* pool, ptrdiff_t offset, size_t size);   // 0x113e410
    void Finalize(Device* device);                                         // 0x113e500
    void* Map() const;                                                     // 0x113e540
    void Unmap() const;                                                    // 0x113e560
    void FlushMappedRange(ptrdiff_t offset, size_t size) const;            // 0x113e570
    void InvalidateMappedRange(ptrdiff_t offset, size_t size) const;       // 0x113e590
    void GetGpuAddress(GpuAddress* out) const;                             // 0x113e5b0
    bool IsInitialized() const { return state != 0; }
    u8 state; u64 data[8];
};
class MemoryPool {                                                         // 0x120 bytes
public:
    static size_t GetMemoryAlignment(Device* device, const MemoryPoolInfo& info);       // 0x1140570
    static size_t GetSizeGranularity(Device* device, const MemoryPoolInfo& info);       // 0x1140580
    MemoryPool();                                                          // 0x1140590
    ~MemoryPool();                                                         // 0x11405b0
    void Initialize(Device* device, const MemoryPoolInfo& info);           // 0x11405c0
    void Finalize(Device* device);                                         // 0x1140650
    void* Map() const; void Unmap() const;                                 // 0x1140690, 0x11406b0
    bool IsInitialized() const { return state != 0; }
    u64 data[0x22]; u8 state; u64 p118;                                    // 0x110
};
struct SamplerInfoData { u8 addressU, addressV, addressW, p3, borderColor, maxAnisotropy; u16 filter; float minLod, maxLod, lodBias; u32 rest[3]; };      // 0x20 bytes: 0, 1, 2, 6, 8, 0xc, 0x10
struct SamplerInfo : SamplerInfoData { SamplerInfo() : SamplerInfoData() {} void SetDefault(); };     // 0x113df90
class Sampler {                                                            // 0x78 bytes
public:
    Sampler(); ~Sampler();                                                 // 0x1144fd0
    void Initialize(Device* device, const SamplerInfo& info);              // 0x1144fe0
    void Finalize(Device* device);                                         // 0x1145090
    bool IsInitialized() const { return state != 0; }
    u8 state; u64 data[14];
};
struct VertexAttributeInfoData { u8 p0; s16 slot, bufferIndex; u32 offset, format; const char* name; u64 rest[2]; };     // 0x28 bytes: 2, 4, 8, 0xc, 0x10
struct VertexAttributeInfo : VertexAttributeInfoData { VertexAttributeInfo() : VertexAttributeInfoData() {} void SetDefault(); };      // 0x113e0e0
struct VertexBufferInfoData { u32 stride, divisor; u64 rest; };            // 0x10 bytes
struct VertexBufferInfo : VertexBufferInfoData { VertexBufferInfo() : VertexBufferInfoData() {} void SetDefault(); };        // 0x113e100
struct VertexStateInfoData { u16 attributeCount, bufferCount; const VertexAttributeInfo* attributes; const VertexBufferInfo* buffers; u64 rest[3]; };        // 0x30 bytes: 0, 2, 8, 0x10
struct VertexStateInfo : VertexStateInfoData { VertexStateInfo() : VertexStateInfoData() {} void SetDefault(); };        // 0x113e110
class VertexState {                                                        // 0x20 bytes
public:
    static size_t GetRequiredMemorySize(const VertexStateInfo& info);      // 0x1146890
    VertexState(); ~VertexState();                                         // 0x1146910
    void SetMemory(void* memory, size_t size);                             // 0x1146920
    void Initialize(Device* device, const VertexStateInfo& info, const Shader* vertexShader);        // 0x1146940
    void Finalize(Device* device);                                         // 0x1146c80
    bool IsInitialized() const { return state != 0; }
    u8 state; u64 data[3];
};
class Shader {
public:
    int Initialize(Device* device, const ResShaderProgram* program);       // 0x11450d0
    void Finalize(Device* device);                                         // 0x1145c20
    int GetInterfaceSlot(int stage, int kind, const char* name) const;     // 0x1145cc0
};
struct TextureInfoData { u8 p0, storageDimension; u16 imageStorage, p4, mipCount; u32 p8, format, access, width, height, depth, arrayLength, p24[7]; };       // 0x40 bytes: 1, 2, 6, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x20
struct TextureInfo : TextureInfoData { TextureInfo() : TextureInfoData() {} void SetDefault(); };       // 0x113e1b0
struct TextureViewInfoData { u8 dimension; u32 format, channels, pc; u16 p10, mipCount; u32 p14[4], arrayLength; u64 p28; const Texture* texture; u64 p38; };       // 0x40 bytes: 0, 4, 8, 0x12, 0x24, 0x30
struct TextureViewInfo : TextureViewInfoData { TextureViewInfo() : TextureViewInfoData() { SetDefault(); } void SetDefault(); };        // 0x113e1e0
class Texture {                                                            // 0xd8 bytes
public:
    static size_t CalculateMipDataAlignment(Device* device, const TextureInfo& info);       // 0x1147590
    Texture(); ~Texture(); void Finalize(Device* device);                  // 0x11476f0, 0x1147730, 0x1147900
    void Initialize(Device* device, const TextureInfo& info, MemoryPool* pool, ptrdiff_t offset, size_t size);       // 0x1147740
    bool IsInitialized() const { return *reinterpret_cast<const u8*>(data) != 0; }
    u64 data[27];
};
class TextureView {                                                        // 0x48 bytes
public:
    TextureView(); ~TextureView(); void Finalize(Device* device);          // 0x1147940, 0x1147960, 0x1147ab0
    void Initialize(Device* device, const TextureViewInfo& info);           // 0x1147970
    u64 data[9];
};
struct DescriptorSlot { u64 value; DescriptorSlot() { Invalidate(); } void Invalidate() { value = ~0ul; } };
class CommandBuffer {
public:
    void Draw(int primitive, int vertexCount, int firstVertex);             // 0x113e960
    void Draw(int primitive, int vertexCount, int firstVertex, int instanceCount, int baseInstance);        // 0x113e9b0
    void DrawIndexed(int primitive, int indexFormat, const GpuAddress& indices, int indexCount, int baseVertex, int instanceCount, int baseInstance);       // 0x113eaa0
    void SetVertexState(const VertexState* state);                         // 0x113edd0
    void SetBlendState(const void* state); void SetDepthStencilState(const void* state); void SetRasterizerState(const void* state);       // 0x113ec40, 0x113ecf0, 0x113eb40
    void Dispatch(int x, int y, int z); void FlushMemory(int access); void InvalidateMemory(int access);       // 0x113e940, 0x113fb20, 0x113fb50
    void SetShader(const Shader* shader, int stages);                      // 0x113ee30
    void SetVertexBuffer(int index, const GpuAddress& address, ptrdiff_t stride, size_t size);       // 0x113ef40
    void SetTextureAndSampler(int slot, int stage, const DescriptorSlot& texture, const DescriptorSlot& sampler);        // 0x113fdc0
    void SetConstantBuffer(int slot, int stage, const GpuAddress& address, size_t size);       // 0x113fe40
    void SetUnorderedAccessBuffer(int slot, int stage, const GpuAddress& address, size_t size);        // 0x113feb0
};
}
struct ResTextureContainer { u32 target, count; struct ResTexture** textures; u8* data; const util::ResDic* dictionary; detail::MemoryPool* ownPool; detail::MemoryPool* pool; u32 poolOffset; };      // 0, 4, 8, 0x10, 0x18, 0x20, 0x28, 0x30
struct ResTexture {
    void Initialize(detail::Device* device);
    u64 header[2]; detail::TextureInfo info; u32 size, alignment, channels; u8 dimension; const char* name; ResTextureContainer* container; u64* mipOffsets; void* userData; detail::Texture* texture; detail::TextureView* view; detail::DescriptorSlot descriptorSlot; };       // 0x10, 0x50, 0x58, 0x5c, 0x60, 0x68, 0x70, 0x80, 0x88, 0x90
struct ResTextureFile {
    static ResTextureFile* ResCast(void* p);                               // 0x113df50
    void SetMemoryPool(detail::MemoryPool* pool, u32 offset) { container.pool = pool; container.poolOffset = offset; }
    u8* GetTextureData() { return container.data + 0x10; }
    ResTexture* GetResTexture(int i) { return container.textures[i]; }
    u64 header[4]; ResTextureContainer container;                          // 0x20
};
inline void ResTexture::Initialize(detail::Device* device) {
    texture->Initialize(device, info, container->pool, container->poolOffset - reinterpret_cast<intptr_t>(container->data + 0x10) + mipOffsets[0], size);
    detail::TextureViewInfo viewInfo; viewInfo.dimension = dimension; viewInfo.channels = channels; viewInfo.format = info.format; viewInfo.texture = texture; viewInfo.arrayLength = info.arrayLength; viewInfo.mipCount = info.mipCount;
    view->Initialize(device, viewInfo);
}
struct ResShaderProgram { u64 data[13]; detail::Shader* shader; detail::Shader* GetShader() { return shader; } int Initialize(detail::Device* device) { return shader->Initialize(device, this); } };           // 0x68
extern ptrdiff_t g_ShaderProgramOffsets[];                           // 0x1c944d8 points to it
struct ResShaderVariation { ResShaderProgram* GetResShaderProgram(u32 codeType) { return *reinterpret_cast<ResShaderProgram**>(reinterpret_cast<u8*>(this) + g_ShaderProgramOffsets[codeType]); } u64 data[8]; };         // 0x40 bytes
struct ResShaderContainer {
    void Initialize(detail::Device* device, void*, void*, void*);          // 0x1144d70
    void Finalize(detail::Device* device);                                 // 0x1144f30
    u64 header[2]; u16 codeKind, p12[3]; u32 p18; int count; ResShaderVariation* variations; ResShaderVariation* GetResShaderVariation(int i) { return &variations[i]; }          // 0x20
};
struct ResShaderFile : util::BinaryFileHeader { static ResShaderFile* ResCast(void* p); ResShaderContainer* GetResShaderContainer() { return static_cast<ResShaderContainer*>(static_cast<void*>(GetFirstBlock())); } const ResShaderContainer* GetResShaderContainer() const { return static_cast<const ResShaderContainer*>(static_cast<const void*>(GetFirstBlock())); } };       // 0x113df10
} }
