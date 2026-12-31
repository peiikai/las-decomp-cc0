// nn::g3d: a material of a model that is in use: which parameters changed, and the uniform blocks they go to. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace gfx { namespace util { void SetBufferDebugLabel(detail::Buffer* buffer, const char* label); } }        // 0x1148a70
namespace g3d {
// OPEN 0x1128a50 _ZN2nn3g3d11MaterialObj18InitializeArgument19CalculateMemorySizeEv: 14 words, registers x9 and x10 changed over
void MaterialObj::InitializeArgument::CalculateMemorySize() {
    const ResMaterial* r = resource; const int count = bufferingCount; const int setCount = count > 1 ? count + 1 : 1; const int paramCount = r->shaderParamCount; dirtyFlagBlock.Initialize(); sourceParamBlock.Initialize(); textureBlock.Initialize(); uniformBlockBlock.Initialize(); textureSlotBlock.Initialize(); const int flagSize = static_cast<int>(util::AlignUp(static_cast<u32>(paramCount), 32u) >> 3) * setCount; dirtyFlagBlock.size = flagSize; sourceParamBlock.size = util::AlignUp(static_cast<u32>(r->sourceParamSize), 8u); textureBlock.size = sizeof(void*) * r->textureRefCount; textureSlotBlock.size = sizeof(gfx::detail::DescriptorSlot) * r->textureRefCount; uniformBlockBlock.size = sizeof(gfx::detail::Buffer) * count;
    layout.Initialize(); layout.Append(&dirtyFlagBlock); layout.Append(&sourceParamBlock); layout.Append(&textureBlock); layout.Append(&uniformBlockBlock); layout.Append(&textureSlotBlock);
}
// 0x1128b70 _ZN2nn3g3d11MaterialObj10InitializeERKNS1_18InitializeArgumentEPvm
bool MaterialObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    ResMaterial* r = argument.resource; const int textureCount = r->textureRefCount, paramCount = r->shaderParamCount;
    resource = r; flag = 0; bufferingCount = static_cast<u8>(argument.bufferingCount);
    sourceParams = argument.sourceParamBlock.Get(buffer); memcpy(sourceParams, r->sourceParams, r->sourceParamSize);
    textures = static_cast<const gfx::detail::TextureView**>(argument.textureBlock.Get(buffer)); textureSlots = static_cast<gfx::detail::DescriptorSlot*>(argument.textureSlotBlock.Get(buffer));
uniformBlocks = static_cast<gfx::detail::Buffer*>(argument.uniformBlockBlock.Get(buffer)); uniformBlockSize = 0; convertUserData = nullptr; memory = buffer; memoryPool = nullptr; memoryOffset = 0;
    dirtyFlags.Initialize(paramCount, bufferingCount, argument.dirtyFlagBlock.Get(buffer), argument.dirtyFlagBlock.size);
    for (int i = 0; i < textureCount; ++i) { textures[i] = r->textures[i]; textureSlots[i] = r->textureSlots[i]; }
    InitializeDependPointer();
    return true;
}
// 0x1128d70 _ZN2nn3g3d11MaterialObj23InitializeDependPointerEv
void MaterialObj::InitializeDependPointer() {
    for (int i = 0, count = resource->GetShaderParamCount(); i < count; ++i) {
        const ResShaderParam* param = &resource->shaderParams[i]; const int depend = param->dependedIndex; if (i == depend) { continue; }
        const ResShaderParam* other = &resource->shaderParams[depend];
u8* own = static_cast<u8*>(sourceParams) + param->sourceOffset; *reinterpret_cast<void**>(util::AlignUp(reinterpret_cast<uintptr_t>(own + param->type), 8)) = static_cast<u8*>(sourceParams) + other->sourceOffset;
    }
}
// 0x1128df0 _ZNK2nn3g3d11MaterialObj23GetBlockBufferAlignmentEPNS_3gfx6detail6DeviceE
size_t MaterialObj::GetBlockBufferAlignment(gfx::detail::Device* device) const { gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(resource->uniformBlockSize); info.GetAccess() = 0x10; return gfx::detail::Buffer::GetBufferAlignment(device, info); }
// 0x1128e50 _ZNK2nn3g3d11MaterialObj24CalculateBlockBufferSizeEPNS_3gfx6detail6DeviceE
size_t MaterialObj::CalculateBlockBufferSize(gfx::detail::Device* device) const { const u32 size = resource->uniformBlockSize, alignment = static_cast<u32>(GetBlockBufferAlignment(device)); return ((size + alignment - 1) & -alignment) * bufferingCount; }
// 0x1128ed0 _ZN2nn3g3d11MaterialObj20SetupBlockBufferImplEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void MaterialObj::SetupBlockBufferImpl(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) {
    ResetDirtyFlags(); if (dirtyFlags.bufferCount > 1) { for (int i = 0; i < dirtyFlags.bufferCount; ++i) { dirtyFlags.ClearBuffer(i); } }
    uniformBlockSize = resource->uniformBlockSize;
    for (int i = 0; i < bufferingCount; ++i) {
        gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(uniformBlockSize); info.GetAccess() = 0x10;
        gfx::detail::Buffer* block = &uniformBlocks[i]; new (block) gfx::detail::Buffer(); block->Initialize(device, info, pool, offset, uniformBlockSize); gfx::util::SetBufferDebugLabel(block, "g3d_MaterialUniformBlock");
        offset += util::AlignUp(uniformBlockSize, GetBlockBufferAlignment(device));
    }
    flag |= 1;
}
// 0x1129100 _ZN2nn3g3d11MaterialObj15ResetDirtyFlagsEv
void MaterialObj::ResetDirtyFlags() { const int count = resource->GetShaderParamCount(); dirtyFlags.Clear(); for (int i = 0; i < count; ++i) { if (resource->shaderParams[i].offset < 0) { continue; } dirtyFlags.Set(i); } }
// 0x11291c0 _ZN2nn3g3d11MaterialObj16SetupBlockBufferEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolElm
bool MaterialObj::SetupBlockBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size) {
    const size_t required = CalculateBlockBufferSize(device); if (required > size) { return false; }
    if (required == 0) { return true; }
    memoryPool = pool; memoryOffset = offset; SetupBlockBufferImpl(device, pool, offset); return true;
}
// 0x1129280 _ZN2nn3g3d11MaterialObj18CleanupBlockBufferEPNS_3gfx6detail6DeviceE
void MaterialObj::CleanupBlockBuffer(gfx::detail::Device* device) {
    for (int i = 0; i < bufferingCount; ++i) { gfx::detail::Buffer* block = &uniformBlocks[i]; block->Finalize(device); block->~Buffer(); }
    flag &= ~1; uniformBlockSize = 0; memoryPool = nullptr; memoryOffset = 0;
}
// 0x1129310 _ZN2nn3g3d11MaterialObj9CalculateEi
void MaterialObj::Calculate(int bufferIndex) {
    if (uniformBlockSize == 0) { return; }
    dirtyFlags.Flush(); const u32 bit = 1 << bufferIndex; if (!(dirtyFlags.dirtyBuffers & bit) && resource->volatileCount == 0) { return; }
    void* dest = GetUniformBlock(bufferIndex)->Map(); dirtyFlags.dirtyBuffers &= ~bit; ConvertShaderParams(dest, dirtyFlags.GetBufferWords(bufferIndex)); dirtyFlags.ClearBuffer(bufferIndex);
    GetUniformBlock(bufferIndex)->FlushMappedRange(0, uniformBlockSize); GetUniformBlock(bufferIndex)->Unmap();
}
// 0x1129460 _ZNK2nn3g3d11MaterialObj19ConvertShaderParamsEPvPKj
void MaterialObj::ConvertShaderParams(void* dest, const u32* changed) const {
    const u32* volatileFlags = resource->volatileFlags;
    for (int i = 0, count = DirtyFlagSet::GetWordCount(resource->shaderParamCount); i < count; ++i) {
        u32 bits = changed[i] | volatileFlags[i];
        while (bits != 0) {
            const int bit = 31 - CountLeadingZeros(bits); const ResShaderParam* param = &resource->shaderParams[32 * i + bit];
            void* target = static_cast<u8*>(dest) + param->offset; const void* source = static_cast<const u8*>(sourceParams) + param->sourceOffset;
            if (param->convert != nullptr) { float converted[16]; const size_t size = param->convert(converted, source, param, convertUserData); memcpy(target, converted, sizeof(u32) * static_cast<int>((size + 3) >> 2)); } else { ConvertShaderParam(param, target, source); } bits ^= 1 << bit;
        }
    }
}
}  // namespace g3d
}  // namespace nn
