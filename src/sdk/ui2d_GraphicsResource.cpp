// level: O3 no-exceptions
// flags: -g
// nn::ui2d::GraphicsResource: everything that all layouts share for drawing. Names are guesses.
#include <new>
#include <string.h>
#include "sdk/ui2d_Material.h"
#include "sdk/font.h"
#include "sdk/gfx.h"
#include "sdk/gfx_State.h"
namespace nn { namespace gfx {
struct BlendTargetStateInfoData { u8 isEnabled : 1, rest : 7; u8 sourceColor, destinationColor, colorFunction, sourceAlpha, destinationAlpha, alphaFunction, channelMask; u64 p8[3]; };       // 0x20 bytes
struct BlendTargetStateInfo : BlendTargetStateInfoData { BlendTargetStateInfo() : BlendTargetStateInfoData() {} void SetDefault(); };        // 0x113e030
struct BlendStateInfoData { u8 targetCount, logicOperation; u16 isAlphaToCoverage : 1, isDualSource : 1, isIndependentBlend : 1, isLogicEnabled : 1, p2 : 12; float color[4]; const BlendTargetStateInfo* targets; u64 rest[2]; };        // 0x30 bytes
struct BlendStateInfo : BlendStateInfoData { BlendStateInfo() : BlendStateInfoData() {} void SetDefault(); };        // 0x113e060
namespace detail { struct BlendState : BlendStateData { void* GetMemory() const; void Finalize(gfx::Device* device); void SetMemory(void* memory, size_t size); void Initialize(gfx::Device* device, const gfx::BlendStateInfo& info); }; }      // 0x1146480, 0x11466a0, 0x1146470, 0x1146490
} }
namespace nn { namespace ui2d {
extern const u8 g_ShaderBinary[0x251d8] __attribute__((visibility("hidden")));       // 0x1c5f000
size_t GetBlendStateInfo(gfx::BlendStateInfo* info, gfx::BlendTargetStateInfo* target, const ResBlendMode* color, const ResBlendMode* alpha);
void GetSharedBlendModes(const ResBlendMode** colors, const ResBlendMode** alphas);
struct GraphicsDepthStates { void Initialize(gfx::detail::Device* device); };       // 0x1153180
struct DepthState { void Finalize(gfx::detail::Device* device); u32 d[7]; };       // 0x1146880
class SharedBuffers { public: void Initialize(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset); };       // 0x1152ac0
struct GraphicsMembers {                                                   // 0x3b8 bytes
    static const int SamplerCount = 37;
    ShaderInfo& GetShader() { return *reinterpret_cast<ShaderInfo*>(this); }
    UNKNOWN(0, 0x40); void* shaderMemory; UNKNOWN(48, 0x50); void* memory; void* table; int tableCount; size_t constantAlignment, vertexAlignment, indexAlignment;       // 0x40, 0x50, 0x58, 0x60, 0x68
    font::RectDrawer* rectDrawer; gfx::detail::MemoryPool pool; gfx::detail::Buffer constants; UNKNOWN(1f0, 0x200); gfx::detail::Buffer indices; UNKNOWN(248, 0x258);       // 0x80, 0x88, 0x1a8, 0x200
    gfx::detail::Sampler* samplers; u64* samplerSlots; float lodBias; gfx::detail::BlendState blendStates[6]; DepthState depthStates[3]; bool isInitialized, ownsRectDrawer;       // 0x258, 0x260, 0x268, 0x270, 0x360, 0x3b4
};
inline GraphicsMembers& Members(GraphicsResource* self) { return *reinterpret_cast<GraphicsMembers*>(self); }
const int s_AddressModes[3] = { 2, 0, 1 }, s_Filters[4] = { 0x15, 0x25, 0x19, 0x29 };
inline void SetSamplerKey(gfx::detail::SamplerInfo& info, u8 key) {
    info.addressU = s_AddressModes[key / 12]; info.addressV = s_AddressModes[key / 4 % 3]; info.filter = s_Filters[key % 4];
}
// 0x1152560 _ZN2nn4ui2d16GraphicsResource10InitializeEPNS_3gfx6DeviceEiPNS2_6detail10MemoryPoolElmPNS_4font10RectDrawerEf
void GraphicsResource::Initialize(gfx::Device* publicDevice, int charCountMax, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t, font::RectDrawer* drawer, float lodBias) {
    GraphicsMembers& m = Members(this); gfx::detail::Device* device = reinterpret_cast<gfx::detail::Device*>(publicDevice);
    m.shaderMemory = Layout::AllocateMemory(sizeof(g_ShaderBinary), reinterpret_cast<const util::BinaryFileHeader*>(g_ShaderBinary)->GetAlignment()); memcpy(m.shaderMemory, g_ShaderBinary, sizeof(g_ShaderBinary)); m.GetShader().Initialize(publicDevice, m.shaderMemory);
    const size_t constantSize = pool != nullptr ? font::RectDrawer::GetConstantMemorySize(device, charCountMax) : 0;
    if (drawer == nullptr) {
        m.rectDrawer = Layout::NewObj<font::RectDrawer>(); m.ownsRectDrawer = true; const size_t alignment = font::RectDrawer::GetWorkBufferAlignment(), size = font::RectDrawer::GetWorkBufferSize(device, charCountMax);
        if (pool != nullptr) { const size_t rest = size - constantSize; m.rectDrawer->Initialize(device, Layout::AllocateMemory(rest, alignment), charCountMax, pool, offset, constantSize); } else { m.rectDrawer->Initialize(device, Layout::AllocateMemory(size, alignment), charCountMax, nullptr, 0, 0); }
    } else { m.rectDrawer = drawer; m.ownsRectDrawer = false; }
    if (pool != nullptr) { const ptrdiff_t own = offset + constantSize; reinterpret_cast<SharedBuffers*>(this)->Initialize(device, pool, own); } else { reinterpret_cast<SharedBuffers*>(this)->Initialize(device, nullptr, 0); }
    m.samplers = static_cast<gfx::detail::Sampler*>(Layout::AllocateMemory(sizeof(gfx::detail::Sampler) * GraphicsMembers::SamplerCount)); memset(m.samplers, 0, sizeof(gfx::detail::Sampler) * GraphicsMembers::SamplerCount);
    m.samplerSlots = static_cast<u64*>(Layout::AllocateMemory(sizeof(u64) * GraphicsMembers::SamplerCount)); memset(m.samplerSlots, 0, sizeof(u64) * GraphicsMembers::SamplerCount); m.lodBias = lodBias;
    { gfx::detail::SamplerInfo sampler;
    for (int i = 0; i < GraphicsMembers::SamplerCount; ++i) {
        sampler.SetDefault(); sampler.lodBias = lodBias;
        if (i == 36) { sampler.addressU = 3; sampler.addressV = 3; sampler.filter = 0x29; sampler.borderColor = 1; } else { SetSamplerKey(sampler, i); }
        m.samplers[i].Initialize(device, sampler); m.samplerSlots[i] = ~0ull;
    }
    gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = 0x10; m.constantAlignment = gfx::detail::Buffer::GetBufferAlignment(device, info); }
    { gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = 4; m.vertexAlignment = gfx::detail::Buffer::GetBufferAlignment(device, info); }
    { gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = 8; m.indexAlignment = gfx::detail::Buffer::GetBufferAlignment(device, info); }
    const ResBlendMode *colors, *alphas; GetSharedBlendModes(&colors, &alphas); const ResBlendMode *color = colors, *alpha = alphas;
    for (int i = 0; i < 6; ++i) {
        gfx::BlendStateInfo info; gfx::BlendTargetStateInfo target; const size_t size = GetBlendStateInfo(&info, &target, &color[i], &alpha[i]);
        void* memory = Layout::AllocateMemory(size, 8); m.blendStates[i].SetMemory(memory, size); m.blendStates[i].Initialize(publicDevice, info);
    }
    reinterpret_cast<GraphicsDepthStates*>(this)->Initialize(device); m.isInitialized = true;
}
// 0x11537f0 _ZN2nn4ui2d16GraphicsResource8FinalizeEPNS_3gfx6DeviceE
void GraphicsResource::Finalize(gfx::Device* publicDevice) {
    GraphicsMembers& m = Members(this); gfx::detail::Device* device = reinterpret_cast<gfx::detail::Device*>(publicDevice);
    if (!m.isInitialized) { return; }
    m.isInitialized = false; m.indices.Finalize(device); m.constants.Finalize(device); if (m.pool.IsInitialized()) { m.pool.Finalize(device); }
    m.GetShader().Finalize(publicDevice, false); if (m.table != nullptr) { Layout::FreeMemory(m.table); } m.table = nullptr; m.tableCount = 0;
    if (m.ownsRectDrawer && m.rectDrawer != nullptr) { m.rectDrawer->Finalize(device); Layout::FreeMemory(m.rectDrawer->memory); Layout::DeleteObj(m.rectDrawer); m.rectDrawer = nullptr; }
    if (m.memory != nullptr) { Layout::FreeMemory(m.memory); m.memory = nullptr; }
    if (m.shaderMemory != nullptr) { Layout::FreeMemory(m.shaderMemory); m.shaderMemory = nullptr; }
    if (m.samplers != nullptr) { for (int i = 0; i < GraphicsMembers::SamplerCount; ++i) { m.samplers[i].Finalize(device); } Layout::FreeMemory(m.samplers); m.samplers = nullptr; }
    if (m.samplerSlots != nullptr) { Layout::FreeMemory(m.samplerSlots); m.samplerSlots = nullptr; }
    for (int i = 0; i < 6; ++i) { void* memory = m.blendStates[i].GetMemory(); m.blendStates[i].Finalize(publicDevice); Layout::FreeMemory(memory); }
    for (int i = 0; i < 3; ++i) { m.depthStates[i].Finalize(device); }
}
// 0x1153c60 _ZN2nn4ui2d16GraphicsResource16RegisterSamplersEPFbPmPKvPvES5_
void GraphicsResource::RegisterSamplers(RegisterSampler callback, void* user) {
    GraphicsMembers& m = Members(this); m.rectDrawer->RegisterSampler(callback, user);
    for (int i = 0; i < GraphicsMembers::SamplerCount; ++i) { const void* sampler = &m.samplers[i]; callback(&m.samplerSlots[i], sampler, user); }
}
} }  // namespace nn::ui2d
