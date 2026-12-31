// level: O3 no-exceptions
// flags: -g
// nn::ui2d::Material: the memory of a material, its blend state and its copy. Names are guesses.
#include "sdk/ui2d_Material.h"
#include "sdk/gfx_State.h"
namespace nn { namespace gfx {
struct BlendTargetStateInfoData { u8 isEnabled : 1, rest : 7; u8 sourceColor, destinationColor, colorFunction, sourceAlpha, destinationAlpha, alphaFunction, channelMask; u64 p8[3]; };       // 0x20 bytes
struct BlendTargetStateInfo : BlendTargetStateInfoData { BlendTargetStateInfo() : BlendTargetStateInfoData() {} void SetDefault(); };        // 0x113e030
struct BlendStateInfoData { u8 targetCount, logicOperation; u16 isAlphaToCoverage : 1, isDualSource : 1, isIndependentBlend : 1, isLogicEnabled : 1, p2 : 12; float color[4]; const BlendTargetStateInfo* targets; u64 rest[2]; };        // 0x30 bytes
struct BlendStateInfo : BlendStateInfoData { BlendStateInfo() : BlendStateInfoData() {} void SetDefault(); };        // 0x113e060
namespace detail { struct BlendState : BlendStateData { BlendState(); ~BlendState(); static size_t GetRequiredMemorySize(const gfx::BlendStateInfo& info); void SetMemory(void* memory, size_t size); void Initialize(gfx::Device* device, const gfx::BlendStateInfo& info); }; }      // 0x1146450, 0x1146440, 0x1146470, 0x1146490
}
namespace ui2d {
inline int GetLogicOperation(int operation) {
    switch (operation) { case 1: return 5; case 2: return 0; case 3: return 15; case 4: return 3; case 5: return 12; case 6: return 10; case 7: return 1; case 8: return 14; case 9: return 7; case 10: return 8; case 11: return 6; case 12: return 9; case 13: return 2; case 14: return 4; case 15: return 11; case 16: return 13; default: return 0; }
}
inline int GetBlendFactor(int factor) { switch (factor) { case 0: return 0; case 1: return 1; case 2: return 4; case 3: return 5; case 4: return 6; case 5: return 7; case 6: return 8; case 7: return 9; case 8: return 2; case 9: return 3; default: return 0; } }
inline int GetBlendFunction(int operation) { switch (operation) { case 1: return 0; case 2: return 1; case 3: return 2; case 4: return 3; case 5: return 4; default: return 0; } }
// 0x1152e40 _ZN2nn4ui2d17GetBlendStateInfoEPNS_3gfx14BlendStateInfoEPNS1_20BlendTargetStateInfoEPKNS0_12ResBlendModeES8_
size_t GetBlendStateInfo(gfx::BlendStateInfo* info, gfx::BlendTargetStateInfo* target, const ResBlendMode* color, const ResBlendMode* alpha) {
    info->SetDefault(); target->SetDefault(); info->targetCount = 1; info->targets = target;
    if (color->logicOperation == 0) { if (color->operation == 0) { target->isEnabled = false; } else { info->isLogicEnabled = false; target->isEnabled = true; target->sourceColor = GetBlendFactor(color->source); target->destinationColor = GetBlendFactor(color->destination); target->sourceAlpha = GetBlendFactor(alpha->source); target->destinationAlpha = GetBlendFactor(alpha->destination);
        target->colorFunction = GetBlendFunction(color->operation); target->alphaFunction = GetBlendFunction(alpha->operation); } } else { info->isLogicEnabled = true; target->isEnabled = false; info->logicOperation = GetLogicOperation(color->logicOperation); }
    return gfx::detail::BlendState::GetRequiredMemorySize(*info);
}
inline MaterialBits& GetCapacity(Material* m) { return reinterpret_cast<MaterialBits*>(&m->colors + 1)[0]; }
inline MaterialBits& GetUsed(Material* m) { return reinterpret_cast<MaterialBits*>(&m->colors + 1)[1]; }
inline const MaterialBits& GetUsed(const Material* m) { return reinterpret_cast<const MaterialBits*>(&m->colors + 1)[1]; }
inline void Clear(MaterialBits& bits) { bits.textures = 0; bits.texSrts = 0; bits.texGens = 0; bits.tevStages = 0; bits.alphaCompare = 0; bits.blendModes = 0; bits.indirect = 0; bits.projections = 0; bits.fontShadow = 0; bits.detailed = 0; bits.combiner = 0; bits.vectors = 0; }
inline size_t GetMemorySize(int textures, int texSrts, int texGens, int tevStages, int alphaCompare, int blendModes, int indirect, int projections, int fontShadow, int detailed, int combiner, int vectors) {
    return 16l * textures + 20l * texSrts + 16l * texGens + 8l * alphaCompare + 4l * blendModes + 12l * indirect + 4l * tevStages + 20l * projections + 8l * fontShadow + 28l * detailed + 16l * (detailed * tevStages) + 116l * combiner + 32l * vectors;
}
inline u32 GetMemorySize32(int textures, int texSrts, int texGens, int tevStages, int alphaCompare, int blendModes, int indirect, int projections, int fontShadow, int detailed, int combiner, int vectors) { return 16 * textures + 20 * texSrts + 16 * texGens + 8 * alphaCompare + 4 * blendModes + 12 * indirect + 4 * tevStages + 20 * projections + 8 * fontShadow + 28 * detailed + 16 * (detailed * tevStages) + 116 * combiner + 32 * vectors; }
inline bool HasCapacity(const MaterialBits& bits, int textures, int texSrts, int texGens, int tevStages, int alphaCompare, int blendModes, int indirect, int projections, int fontShadow, int detailed, int combiner, int vectors) {
    return textures <= bits.textures && texSrts <= bits.texSrts && texGens <= bits.texGens && tevStages <= bits.tevStages && alphaCompare <= bits.alphaCompare && blendModes <= bits.blendModes && indirect <= bits.indirect && projections <= bits.projections && fontShadow <= bits.fontShadow && detailed <= bits.detailed && combiner <= bits.combiner && vectors <= bits.vectors;
}
// 0x1160300 _ZN2nn4ui2d8Material13ReserveMemoryEiiiibibibbbi
bool Material::ReserveMemory(int textures, int texSrts, int texGens, int tevStages, bool alphaCompare, int blendModes, bool indirect, int projections, bool fontShadow, bool detailed, bool combiner, int vectors) {
    const MaterialBits& bits = GetBits();
    if (HasCapacity(bits, textures, texSrts, texGens, tevStages, alphaCompare, blendModes, indirect, projections, fontShadow, detailed, combiner, vectors)) { return true; }
    if (memory != nullptr) { Layout::FreeMemory(memory); memory = nullptr; Clear(GetCapacity(this)); Clear(GetUsed(this)); }
    memory = Layout::AllocateMemory(GetMemorySize(textures, texSrts, texGens, tevStages, alphaCompare, blendModes, indirect, projections, fontShadow, detailed, combiner, vectors)); if (memory == nullptr) { return false; }
    InitializeMemory(textures, texSrts, texGens, tevStages, alphaCompare, blendModes, indirect, projections, fontShadow, detailed, combiner, vectors); return true;
}
// 0x11609e0 _ZN2nn4ui2d8Material20InitializeBlendStateEPNS_3gfx6DeviceE
void Material::InitializeBlendState(gfx::Device* device) {
    if (GetBlendKind(this) != 7) { blendState = nullptr; return; }
    blendState = Layout::NewObj<gfx::detail::BlendState>(); const ResBlendMode* color = GetBlendMode(this); const ResBlendMode* alpha = HasAlphaBlendMode(this) ? GetAlphaBlendMode(this) : color; gfx::BlendStateInfo info; gfx::BlendTargetStateInfo target;
    const size_t size = GetBlendStateInfo(&info, &target, color, alpha); static_cast<gfx::detail::BlendState*>(blendState)->SetMemory(Layout::AllocateMemory(size, 8), size); static_cast<gfx::detail::BlendState*>(blendState)->Initialize(device, info);
}
struct MaterialColors { u64 v[4]; };
// OPEN 0x1161750 _ZN2nn4ui2d8Material4CopyERKS1_RKNS1_8CopyArgsE: 39 words, the order in which the size for memcpy is added up
void Material::Copy(const Material& other, const CopyArgs& args) {
    u32* own = reinterpret_cast<u32*>(&colors); const u32* from = reinterpret_cast<const u32*>(&other.colors);
    Clear(GetCapacity(this)); Clear(GetUsed(this)); own[0] = 0; own[1] = 0xffffffff; memory = nullptr; shader = nullptr; blendFlags = 0; bits48 = 0xe; p49 = 0; shaderVariation = 0; name = nullptr; constantsOffset = 0; constants2Offset = 0; extra = nullptr; blendState = nullptr;
    shader = other.shader; blendFlags = other.blendFlags; bits48 = other.bits48; p49 = other.p49; shaderVariation = other.shaderVariation; name = other.name;
    if (other.extra != nullptr) { extra = static_cast<ShaderExtra*>(Layout::AllocateMemory(sizeof(ShaderExtra))); *extra = *other.extra; extra->geometryOffset = 0; } else { extra = nullptr; }
    if (other.p49 & 0x20) { colors = static_cast<Color*>(Layout::AllocateMemory(2 * sizeof(Color))); *reinterpret_cast<MaterialColors*>(colors) = *reinterpret_cast<const MaterialColors*>(other.colors); } else { own[0] = from[0]; own[1] = from[1]; }
    Clear(GetCapacity(this)); Clear(GetUsed(this)); const MaterialBits& bits = other.GetBits();
    ReserveMemory(bits.textures, bits.texSrts, bits.texGens, bits.tevStages, bits.alphaCompare, bits.blendModes, bits.indirect, bits.projections, bits.fontShadow, bits.detailed, bits.combiner, bits.vectors);
    if (memory != nullptr) {
        MaterialBits& used = GetUsed(this); const MaterialBits& source = GetUsed(&other); used.textures = source.textures; used.texSrts = source.texSrts; used.texGens = source.texGens; used.tevStages = source.tevStages; used.projections = source.projections; used.fontShadow = source.fontShadow; used.vectors = source.vectors;
        ::memcpy(memory, other.memory, GetMemorySize32(used.textures, used.texSrts, used.texGens, used.tevStages, used.alphaCompare, used.blendModes, used.indirect, used.projections, used.fontShadow, used.detailed, used.combiner, used.vectors));
    }
    CopyTextures(other, args); InitializeBlendState(args.device);
}
} }  // namespace nn::ui2d
