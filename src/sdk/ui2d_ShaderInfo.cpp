// level: O3 no-exceptions
// flags: -g
// nn::ui2d::ShaderInfo: a shader file with the vertex states and the slots of its variations. Offsets are certain, most names are guesses.
#include <string.h>
#include "sdk/base.h"
#include "sdk/gfx.h"
namespace nn { namespace gfx { namespace detail {
struct VertexStateMemory { void* GetMemory(); };                           // 0x1146930, 0x1146c80
} } }
namespace nn { namespace gfx { class Device; } namespace ui2d {
class Layout {
public:
    static void* AllocateMemory(size_t size, size_t alignment); static void* AllocateMemory(size_t size); static void FreeMemory(void* p);
    template <class T> static T* NewArray(int count) { T* p = static_cast<T*>(AllocateMemory(sizeof(T) * count)); if (p) for (int i = 0; i < count; ++i) new (p + i) T(); return p; }
};
int InitializeFirstShader(gfx::detail::Device* device, gfx::ResShaderVariation* variation);        // 0x1174aa0, a guess
bool HasInitializedShader(gfx::ResShaderProgram* program);                 // 0x11749a0, a guess
bool HasShaderMemory(gfx::ResShaderContainer* container);                  // 0x1174970, a guess
struct ShaderInfo {
    gfx::ResShaderContainer* GetContainer() const { return file->GetResShaderContainer(); }
    gfx::ResShaderProgram* GetProgram(int variation) const { return GetContainer()->GetResShaderVariation(variation)->GetResShaderProgram(codeType); }
    const gfx::detail::Shader* GetVertexShader(int variation) const; const gfx::detail::Shader* GetPixelShader(int variation) const;
    void Load(gfx::detail::CommandBuffer& commands, int variation) const; void Finalize(gfx::detail::Device* device, bool isShared);
    void Initialize(gfx::Device* device, void* shader); void InitializeVertexStates(gfx::detail::Device* device);
    void Initialize(gfx::detail::Device* device, void* shader, const void* variationTable, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size, int slotCount);
    void SetCodeType(u32 type) { flags = (flags & ~7u) | type; } void SetTextureSlotCount(u32 count) { flags = (flags & ~0xf0u) | count << 4; }
    gfx::ResShaderFile* file; union { struct { u32 codeType : 3, p8 : 29; }; u32 flags; }; gfx::detail::VertexState* vertexStates; int *constantSlots, *geometrySlots, *pixelSlots, *textureSlots; const void* variations;
};
// 0x1154620 _ZNK2nn4ui2d10ShaderInfo15GetVertexShaderEi
const gfx::detail::Shader* ShaderInfo::GetVertexShader(int variation) const { return GetProgram(variation)->GetShader(); }
// 0x1154670 _ZNK2nn4ui2d10ShaderInfo14GetPixelShaderEi
const gfx::detail::Shader* ShaderInfo::GetPixelShader(int variation) const { return GetProgram(variation)->GetShader(); }
// 0x1154af0 _ZNK2nn4ui2d10ShaderInfo4LoadERNS_3gfx6detail13CommandBufferEi
void ShaderInfo::Load(gfx::detail::CommandBuffer& commands, int variation) const { commands.SetShader(GetProgram(variation)->GetShader(), 0x3f); commands.SetVertexState(&vertexStates[variation]); }
// OPEN 0x1154950 _ZN2nn4ui2d10ShaderInfo8FinalizeEPNS_3gfx6detail6DeviceEb: 2 words, the last loop counts down before the pointer moves; 17 ways to write the loop tried
void ShaderInfo::Finalize(gfx::detail::Device* device, bool isShared) {
    const int count = GetContainer()->count;
    for (int i = 0; i < count; ++i) {
        void* memory = reinterpret_cast<gfx::detail::VertexStateMemory*>(&vertexStates[i])->GetMemory(); vertexStates[i].Finalize(device); Layout::FreeMemory(memory);
        if (!isShared) { gfx::ResShaderVariation* variation = GetContainer()->GetResShaderVariation(i); if (HasInitializedShader(variation->GetResShaderProgram(codeType))) { variation->GetResShaderProgram(codeType)->GetShader()->Finalize(device); } }
    }
    if (!isShared) { gfx::ResShaderContainer* container = GetContainer(); if (HasShaderMemory(container)) { container->Finalize(device); } }
    gfx::detail::VertexState* states = vertexStates; const int stateCount = GetContainer()->count;
    if (states != nullptr) { gfx::detail::VertexState* s = states; for (int i = 0; i < stateCount; ++i) { s[i].~VertexState(); } Layout::FreeMemory(states); }
    Layout::FreeMemory(constantSlots); if (geometrySlots != nullptr) { Layout::FreeMemory(geometrySlots); } Layout::FreeMemory(pixelSlots); Layout::FreeMemory(textureSlots);
}
// 0x1154150 _ZN2nn4ui2d10ShaderInfo10InitializeEPNS_3gfx6DeviceEPv
void ShaderInfo::Initialize(gfx::Device* device, void* shader) { Initialize(reinterpret_cast<gfx::detail::Device*>(device), shader, nullptr, nullptr, 0, 0, 3); }
// OPEN 0x1154170 _ZN2nn4ui2d10ShaderInfo10InitializeEPNS_3gfx6detail6DeviceEPvPKvPNS3_10MemoryPoolElmi: 26 lines, the device is spilled to the stack in the game, the guard of the first loop is "less than 2"
void ShaderInfo::Initialize(gfx::detail::Device* device, void* shader, const void* variationTable, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size, int slotCount) {
    SetTextureSlotCount(slotCount); file = gfx::ResShaderFile::ResCast(shader); gfx::ResShaderContainer* container = GetContainer();
    if (!HasShaderMemory(container)) {
        if (pool != nullptr) { container->Initialize(device, pool, reinterpret_cast<void*>(offset - reinterpret_cast<intptr_t>(shader) + reinterpret_cast<intptr_t>(container)), reinterpret_cast<void*>(size)); } else { container->Initialize(device, nullptr, nullptr, nullptr); }
    }
    const int type = InitializeFirstShader(device, container->GetResShaderVariation(0)); SetCodeType(type);
    { const int count = GetContainer()->count; for (int i = 1; i < count; ++i) { gfx::ResShaderVariation* variation = container->GetResShaderVariation(i); if (!HasInitializedShader(variation->GetResShaderProgram(type))) { variation->GetResShaderProgram(type)->Initialize(device); } } }
    const int count = GetContainer()->count; vertexStates = Layout::NewArray<gfx::detail::VertexState>(count);
    constantSlots = static_cast<int*>(Layout::AllocateMemory(sizeof(int) * count)); geometrySlots = static_cast<int*>(Layout::AllocateMemory(sizeof(int) * count)); pixelSlots = static_cast<int*>(Layout::AllocateMemory(sizeof(int) * count));
    textureSlots = static_cast<int*>(Layout::AllocateMemory(sizeof(int) * count * slotCount));
    const int variationCount = GetContainer()->count;
    for (int i = 0; i < variationCount; ++i) {
        const gfx::detail::Shader* vertexShader = GetProgram(i)->GetShader(); const gfx::detail::Shader* geometryShader = GetProgram(i)->GetShader(); const gfx::detail::Shader* pixelShader = GetProgram(i)->GetShader();
        constantSlots[i] = vertexShader->GetInterfaceSlot(0, 3, "uConstantBufferForVertexShader"); geometrySlots[i] = geometryShader->GetInterfaceSlot(3, 3, "uConstantBufferForGeometryShader"); pixelSlots[i] = pixelShader->GetInterfaceSlot(4, 3, "uConstantBufferForPixelShader");
        for (int k = 0; k < slotCount; ++k) { char name[0x20]; util::SNPrintf(name, sizeof(name), "uTexture%d", k); (textureSlots + i * slotCount)[k] = pixelShader->GetInterfaceSlot(4, 2, name); }
    }
    InitializeVertexStates(device); variations = variationTable;
}
inline void SetAttribute(gfx::detail::VertexAttributeInfo* attribute, const char* name, u32 offset, u32 format) { attribute->SetDefault(); attribute->name = name; attribute->bufferIndex = 0; attribute->offset = offset; attribute->format = format; }
// 0x11546c0 _ZN2nn4ui2d10ShaderInfo22InitializeVertexStatesEPNS_3gfx6detail6DeviceE
void ShaderInfo::InitializeVertexStates(gfx::detail::Device* device) {
    const int count = GetContainer()->count;
    for (int i = 0; i < count; ++i) {
        const gfx::detail::Shader* shader = GetVertexShader(i); gfx::detail::VertexStateInfo info; info.SetDefault(); gfx::detail::VertexAttributeInfo attributes[3]; u32 offset = 0; int n = 0;
        if (shader->GetInterfaceSlot(0, 0, "aVertexIndex") >= 0) { SetAttribute(&attributes[n], "aVertexIndex", offset, 0x1705); ++n; offset += 8; }
        if (shader->GetInterfaceSlot(0, 0, "aPosition") >= 0) { SetAttribute(&attributes[n], "aPosition", offset, 0x1805); ++n; offset += 12; }
        if (shader->GetInterfaceSlot(0, 0, "aPositionVg") >= 0) { SetAttribute(&attributes[n], "aPositionVg", offset, 0x1705); ++n; offset += 8; }
        if (shader->GetInterfaceSlot(0, 0, "aTexCoord") >= 0) { SetAttribute(&attributes[n], "aTexCoord", offset, 0x1705); ++n; offset += 8; }
        gfx::detail::VertexBufferInfo buffer; buffer.SetDefault(); buffer.stride = offset; buffer.divisor = 0;
        info.attributes = attributes; info.buffers = &buffer; info.attributeCount = n; info.bufferCount = 1;
        const size_t size = gfx::detail::VertexState::GetRequiredMemorySize(info); gfx::detail::VertexState* states = vertexStates; void* memory = Layout::AllocateMemory(size, 8); states[i].SetMemory(memory, size); vertexStates[i].Initialize(device, info, shader);
    }
}
} }  // namespace nn::ui2d
