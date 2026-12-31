// level: O3 no-exceptions
// flags: -g
// nn::ui2d::Material: which shader a material needs. Names are guesses.
#include "sdk/ui2d_Material.h"
namespace nn { namespace ui2d {
struct VariationTable { static int Find(const VariationTable* table, int kind, size_t keyLength, const void* key); };
inline const MaterialBits& GetUsed(const Material* m) { return reinterpret_cast<const MaterialBits*>(&m->colors + 1)[1]; }
inline u8 GetTextureCount(const Material* m) { return GetUsed(m).textures; }
struct DetailedKey { u32 v[24]; };
struct TevStage { u8 operation, alphaOperation, p2, p3; }; struct TexGen { u8 kind, source, padding[14]; };
// 0x1160f50 _ZN2nn4ui2d8Material21AcquireDetailedShaderEPNS_3gfx6DeviceEPKNS0_11BuildResSetE
bool Material::AcquireDetailedShader(gfx::Device* device, const BuildResSet* resources) {
    const MaterialBits& used = GetUsed(this); if (!used.detailed && !used.combiner) { return false; }
    DetailedKey key = {}; u32 kind;
    if (used.detailed) {
        kind = 0x42435444; const DetailedCombinerStage* stages = MaterialPieces::Get<DetailedCombinerStage, MaterialPieces::DetailedStages>(this);
        for (int i = 0, count = used.tevStages; i < count; ++i) { key.v[i * 4] = stages[i].color; key.v[i * 4 + 1] = stages[i].alpha; key.v[i * 4 + 2] = stages[i].constants; key.v[i * 4 + 3] = stages[i].rest; }
    } else { kind = 0x53554243; key = *MaterialPieces::Get<DetailedKey, MaterialPieces::Combiner>(this); }
    shader = static_cast<const ShaderInfo*>(resources->layout->AcquireShader(device, kind, 0x18, key.v)); const int found = VariationTable::Find(shader->variations, kind, 0x18, key.v); bits48 = 0xf; shaderVariation = found; return true;
}
struct ResCharacterTransform { int kind; u8 flags, p5, p6, p7, p8, p9; };
inline u32 GetTransformKey(const ResExtUserDataList* list) {
    u32 key = 0; if (list == nullptr) { return key; } const ResExtUserData* entry = list->GetArray(); if (entry->type != 3) { return key; }
    const ResSystemData* data = reinterpret_cast<const ResSystemData*>(reinterpret_cast<const u8*>(entry) + entry->dataOffset);
    for (int i = 0; i < data->count; ++i) {
        const ResCharacterTransform* block = static_cast<const ResCharacterTransform*>(ResExtUserDataList::GetBlock(entry, i)); if (block->kind != 6) { continue; }
        const u8 flags = block->flags;
        if (flags & 1) { key |= block->p5 << 6; key |= 3; } else { key |= 1; }
        if (flags & 8) { key |= block->p9 << 8 | 4; } if (flags & 4) { key |= block->p8 << 10 | 8; }
        key |= (flags >> 4 & 1) << 5 | (flags >> 1 & 1) << 4;
    }
    return key;
}
inline u8 GetKind(const Material* m) { return m->bits48; }
inline void SetTwoTextureKind(Material* m) {
    const MaterialBits& used = GetUsed(m); const TevStage* stages = MaterialPieces::Get<TevStage, MaterialPieces::TevStages>(m);
    for (int i = 0; i < used.tevStages; ++i) { if (stages[i].operation < 11 || stages[i].operation > 13) { continue; } m->bits48 = 13; return; }
    m->bits48 = stages[0].operation + 2;
}
// OPEN 0x11611d0 _ZN2nn4ui2d8Material12GetShaderKeyEPmPjRKNS0_11BuildArgSetE: 2 words, a tst stands one place later in the game, between the last two sums of the address of the TevStages
bool Material::GetShaderKey(size_t* length, u32* key, const BuildArgSet& args) {
    const MaterialBits& used = GetUsed(this); bool isComplex = false; u32 first = 0, second = 0, flags = 0;
    switch (used.textures) {
    case 0: bits48 = 0; break;
    case 1: bits48 = 1; break;
    case 2: SetTwoTextureKind(this); break;
    case 3: { const TevStage* stages = MaterialPieces::Get<TevStage, MaterialPieces::TevStages>(this); first = stages[0].operation; second = stages[1].operation; isComplex = true; break; }
    }
    if (used.textures != 0) {
        const TexGen* gens = MaterialPieces::Get<TexGen, MaterialPieces::TexGens>(this);
        for (u8 i = 0; i < GetTextureCount(this); ++i) { if (gens[i].source == 5 || gens[i].source == 6) { flags = 2; isComplex = true; break; } }
    }
    const u32 transform = GetTransformKey(static_cast<const ResExtUserDataList*>(args.extUserData)); if (transform != 0) { flags |= 4; isComplex = true; }
    if (flags != 0 || transform != 0) { if (used.textures != 3) { key[0] = bits48; key[1] = 0; key[2] = flags | 1; } else { key[0] = first; key[1] = second; key[2] = flags; } *length = 3; if (transform != 0) { key[3] = transform; ++*length; } } else { key[0] = first; key[1] = second; *length = 2; }
    return !isComplex;
}
} }  // namespace nn::ui2d
