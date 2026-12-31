// nn::font::RectDrawer: draws the text buffers with the shaders built into the library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font.h"
namespace nn { namespace font {
extern const u8 g_ShaderBinary[0x8438] __attribute__((visibility("hidden"))); extern const char g_ModuleName[] __attribute__((visibility("hidden")));       // 0x1c55000, "SDK MW+Nintendo+NintendoWare_Font-8_2_0-Release"
struct CornerVertex { float x, y, z; u32 color; float u, v; u32 p18; void Set(float newX, float newY, float newU, float newV) { z = 0.0f; v = newV; color = 0xffffffff; y = newY; u = newU; p18 = 0; x = newX; } };      // 0x1c bytes
namespace {
template <class T> T AlignUp(T n, size_t alignment) { return (n + alignment - 1) & -alignment; }
u8* AlignPointer(u8* p, size_t alignment) { return reinterpret_cast<u8*>((reinterpret_cast<uintptr_t>(p) + alignment - 1) & -alignment); }
size_t GetAlignment(gfx::detail::Device* device, u32 access) { gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = access; return gfx::detail::Buffer::GetBufferAlignment(device, info); }
}
// 0x111ba10 _ZN2nn4font10RectDrawer17GetWorkBufferSizeEPNS_3gfx6detail6DeviceEi
size_t RectDrawer::GetWorkBufferSize(gfx::detail::Device* device, int charCountMax) {
    size_t stateSize;
    {
        gfx::detail::VertexStateInfo info; info.SetDefault(); gfx::detail::VertexAttributeInfo attribute; attribute.SetDefault(); attribute.name = "aVertex"; attribute.bufferIndex = 0; attribute.offset = 0; attribute.format = 0x1805;
    gfx::detail::VertexBufferInfo buffer; buffer.SetDefault(); buffer.stride = 0x1c; info.attributes = &attribute; info.buffers = &buffer; info.attributeCount = 1; info.bufferCount = 1;
    stateSize = AlignUp(gfx::detail::VertexState::GetRequiredMemorySize(info), 8) * VariationCount;
    }
    gfx::detail::MemoryPoolInfo poolInfo; poolInfo.SetDefault(); const size_t alignment = gfx::detail::MemoryPool::GetMemoryAlignment(device, poolInfo);
    return AlignUp(sizeof(g_ShaderBinary) + stateSize, alignment) + GetConstantMemorySize(device, charCountMax);
}
// 0x111bb00 _ZN2nn4font10RectDrawer21GetConstantMemorySizeEPNS_3gfx6detail6DeviceEi
size_t RectDrawer::GetConstantMemorySize(gfx::detail::Device* device, int) {
    size_t size = 0x70; size = AlignUp(size, GetAlignment(device, 8)) + 12; size = AlignUp(size, GetAlignment(device, 0x10)) + 4; size = AlignUp(size, GetAlignment(device, 0x10)) + 4;
    gfx::detail::MemoryPoolInfo info; info.SetDefault(); return AlignUp(size, gfx::detail::MemoryPool::GetSizeGranularity(device, info));
}
// 0x111bc80 _ZN2nn4font10RectDrawerD2Ev
RectDrawer::~RectDrawer() {}
// 0x111bd50 _ZN2nn4font10RectDrawer8FinalizeEPNS_3gfx6detail6DeviceE
void RectDrawer::Finalize(gfx::detail::Device* device) {
    if (charCountMax <= 0) return;
    if (textFlagBuffer.IsInitialized()) textFlagBuffer.Finalize(device); if (shadowFlagBuffer.IsInitialized()) shadowFlagBuffer.Finalize(device);
    if (vertexBuffer.IsInitialized()) vertexBuffer.Finalize(device); if (indexBuffer.IsInitialized()) indexBuffer.Finalize(device);
    if (ownPool.IsInitialized()) ownPool.Finalize(device); if (sampler.IsInitialized()) sampler.Finalize(device);
    for (int i = 0; i < VariationCount; ++i) if (vertexStates[i].IsInitialized()) vertexStates[i].Finalize(device);
    gfx::ResShaderContainer* container = shaderFile->GetResShaderContainer();
    for (int i = 0; i < VariationCount; ++i) container->GetResShaderVariation(i)->GetResShaderProgram(codeType)->GetShader()->Finalize(device);
    container->Finalize(device); charCountMax = 0;
}
// 0x111bfc0 _ZNK2nn4font10RectDrawer4DrawEPNS_3gfx6detail13CommandBufferERKNS0_16DispStringBufferE
void RectDrawer::Draw(gfx::detail::CommandBuffer* commands, const DispStringBuffer& string) const {
    if (string.charCountMax <= 0 || string.buffer->isEmpty || charCountMax < string.charCount) return;
    const DispStringBuffer::TextureUses& textures = string.textures; gfx::detail::GpuAddress constants; constants = string.buffer->addresses[string.buffer->usedIndex]; constants.Offset(string.constantOffset);
    gfx::detail::GpuAddress vertices = string.buffer->addresses[string.buffer->usedIndex]; vertices.Offset(string.vertexOffset); const u32 flags = string.flags;
    if (string.isDoubleDrawEnabled) {
        Draw(commands, textures, flags & ~1u, constants, vertices);
        constants.data = reinterpret_cast<void*>(((0x80 + string.buffer->alignment - 1) & -string.buffer->alignment) + reinterpret_cast<uintptr_t>(constants.data));
        Draw(commands, textures, flags | 1, constants, vertices);
    } else Draw(commands, textures, flags, constants, vertices);
}
// OPEN 0x111c0e0 _ZNK2nn4font10RectDrawer4DrawEPNS_3gfx6detail13CommandBufferERKNS0_16DispStringBuffer11TextureUsesEjRKNS3_10GpuAddressESC_: 109 words, first draft
void RectDrawer::Draw(gfx::detail::CommandBuffer* commands, const DispStringBuffer::TextureUses& textures, u32 flags, const gfx::detail::GpuAddress& constants, const gfx::detail::GpuAddress& vertices) const {
    gfx::detail::GpuAddress address = vertices;
    const size_t vertexSize = (flags & 4) != 0 ? 0x60 : 0x40; const int shift = (flags >> 1) & 1; int current = 7;
    const u32 textureCount = textures.count;
    for (u32 i = 0; i < textureCount; ++i) {
        const DispStringBuffer::TextureUse& use = textures.uses[i]; if (use.count == 0) continue;
        const u32 isColor = (use.flags >> 1) & 1, isSecond = flags & 1; int variation;
        if ((flags & 4) != 0) { variation = 3; if (isColor) variation = 4 + isSecond; } else { variation = 0; if (isColor) variation = isSecond ? 2 : 1; }
        if (variation != current) {
            current = variation; commands->SetShader(shaderFile->GetResShaderContainer()->GetResShaderVariation(variation)->GetResShaderProgram(codeType)->GetShader(), 0x3f); commands->SetVertexState(&vertexStates[variation]);
            gfx::detail::GpuAddress corners; vertexBuffer.GetGpuAddress(&corners); commands->SetVertexBuffer(vertexParamSlots[variation], corners, 0x1c, 0x70);
            commands->SetConstantBuffer(vertexParamSlots[variation], 0, constants, 0x80); commands->SetConstantBuffer(pixelParamSlots[variation], 4, constants, 0x80);
        }
        const size_t size = (vertexSize * static_cast<u32>(use.count)) << shift; commands->SetUnorderedAccessBuffer(characterSlots[variation], 0, address, size); address.Offset(size);
        commands->SetTextureAndSampler(textureSlots[variation], 4, use.texture->descriptorSlot, samplerSlot);
        { gfx::detail::GpuAddress flag; if ((use.flags & 1) != 0) shadowFlagBuffer.GetGpuAddress(&flag); else textFlagBuffer.GetGpuAddress(&flag);
        commands->SetConstantBuffer(interpolationSlots[variation], 4, flag, 4); }
        gfx::detail::GpuAddress indices; indexBuffer.GetGpuAddress(&indices); commands->DrawIndexed(3, 1, indices, 6, 0, use.count << shift, 0);
    }
}
// OPEN 0x111c380 _ZN2nn4font10RectDrawer10InitializeEPNS_3gfx6detail6DeviceEPviPNS3_10MemoryPoolElm: 104 words, first draft
bool RectDrawer::Initialize(gfx::detail::Device* device, void* work, int countMax, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t) {
    util::ReferSymbol(g_ModuleName); if (charCountMax != 0) return false;
    memory = work; u8* binary = AlignPointer(static_cast<u8*>(work), reinterpret_cast<const util::BinaryFileHeader*>(g_ShaderBinary)->GetAlignment());
    memcpy(binary, g_ShaderBinary, sizeof(g_ShaderBinary)); shaderFile = gfx::ResShaderFile::ResCast(binary); u8* p = binary + sizeof(g_ShaderBinary);
    gfx::ResShaderContainer* container = shaderFile->GetResShaderContainer(); container->Initialize(device, nullptr, nullptr, nullptr);
    gfx::ResShaderVariation* first = container->GetResShaderVariation(0); gfx::ResShaderProgram* program;
    for (;;) {
        program = first->GetResShaderProgram(0); codeType = 0; if (program != nullptr && program->Initialize(device) == 0) break;
        program = first->GetResShaderProgram(1); if (program != nullptr) { codeType = 1; if (program->Initialize(device) == 0) break; }
        program = first->GetResShaderProgram(2); codeType = 2; program->Initialize(device); break;
    }
    for (int i = 1; i < VariationCount; ++i) container->GetResShaderVariation(i)->GetResShaderProgram(codeType)->Initialize(device);
    for (int i = 0; i < VariationCount; ++i) {
        const gfx::detail::Shader* vertexShader = GetShader(i); const gfx::detail::Shader* pixelShader = GetShader(i);
        vertexParamSlots[i] = vertexShader->GetInterfaceSlot(0, 3, "ShaderParam"); characterSlots[i] = vertexShader->GetInterfaceSlot(0, 4, "PerCharacterParamBlock");
        pixelParamSlots[i] = pixelShader->GetInterfaceSlot(4, 3, "ShaderParam"); interpolationSlots[i] = pixelShader->GetInterfaceSlot(4, 3, "ShaderParamBlackWhiteInterpolation"); textureSlots[i] = pixelShader->GetInterfaceSlot(4, 2, "uTextureSrc");
    }
    {
        gfx::detail::VertexStateInfo info; info.SetDefault(); gfx::detail::VertexAttributeInfo attribute; attribute.SetDefault(); attribute.name = "aVertex"; attribute.bufferIndex = 0; attribute.offset = 0; attribute.format = 0x1805;
        gfx::detail::VertexBufferInfo buffer; buffer.SetDefault(); buffer.stride = 0x1c; info.attributes = &attribute; info.buffers = &buffer; info.attributeCount = 1; info.bufferCount = 1;
        const size_t size = gfx::detail::VertexState::GetRequiredMemorySize(info);
        for (int i = 0; i < VariationCount; ++i) { p = AlignPointer(p, 8); vertexStates[i].SetMemory(p, size); vertexStates[i].Initialize(device, info, GetShader(i)); p += size; }
    }
    { gfx::detail::SamplerInfo info; info.SetDefault(); info.addressU = 0; info.addressV = 0; info.filter = 0x29; sampler.Initialize(device, info); samplerSlot.Invalidate(); }
    gfx::detail::MemoryPoolInfo poolInfo; poolInfo.SetDefault(); const size_t alignment = gfx::detail::MemoryPool::GetMemoryAlignment(device, poolInfo), granularity = gfx::detail::MemoryPool::GetSizeGranularity(device, poolInfo);
    const ptrdiff_t start = pool != nullptr ? offset : 0; const ptrdiff_t indexOffset = AlignUp(start + 0x70, GetAlignment(device, 8)), shadowOffset = AlignUp(indexOffset + 12, GetAlignment(device, 0x10)), textOffset = AlignUp(shadowOffset + 4, GetAlignment(device, 0x10));
    if (pool == nullptr) { poolInfo.SetSize(AlignUp(textOffset + 4 - offset, granularity)); poolInfo.memory = AlignPointer(p, alignment); poolInfo.flags = 0x22; ownPool.Initialize(device, poolInfo); pool = &ownPool; }
    {
        gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(0x70); info.GetAccess() = 4; vertexBuffer.Initialize(device, info, pool, start, 0x70);
        CornerVertex* corners = static_cast<CornerVertex*>(vertexBuffer.Map());
        corners[0].Set(0.0f, 0.0f, 0.0f, 1.0f); corners[1].Set(1.0f, 0.0f, 1.0f, 1.0f); corners[2].Set(0.0f, 1.0f, 0.0f, 0.0f); corners[3].Set(1.0f, 1.0f, 1.0f, 0.0f); vertexBuffer.Unmap();
    }
    { gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(12); info.GetAccess() = 8; indexBuffer.Initialize(device, info, pool, indexOffset, 12); u16* list = static_cast<u16*>(indexBuffer.Map()); list[0] = 0; list[1] = 2; list[2] = 3; list[3] = 3; list[4] = 1; list[5] = 0; indexBuffer.Unmap(); }
    { gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(4); info.GetAccess() = 0x10; shadowFlagBuffer.Initialize(device, info, pool, shadowOffset, 4); u32* flag = static_cast<u32*>(shadowFlagBuffer.Map()); shadowFlagBuffer.FlushMappedRange(0, info.size); *flag = 1; shadowFlagBuffer.Unmap(); }
    { gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(4); info.GetAccess() = 0x10; textFlagBuffer.Initialize(device, info, pool, textOffset, 4); u32* flag = static_cast<u32*>(textFlagBuffer.Map()); textFlagBuffer.FlushMappedRange(0, info.size); *flag = 0; textFlagBuffer.Unmap(); }
    charCountMax = countMax; return true;
}
} }
