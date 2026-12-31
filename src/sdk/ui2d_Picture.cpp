// level: O3 no-exceptions
// flags: -g
// nn::ui2d::Picture: a pane with one picture.
#include "sdk/base.h"
#include "sdk/ui2d.h"
#include "sdk/ui2d_Material.h"
#include "sdk/ui2d_Picture.h"
namespace nn { namespace ui2d {
// 0x116d6a0 _ZN2nn4ui2d7Picture14SetVertexColorEiRKNS_4util8Unorm8x4E
void Picture::SetVertexColor(int index, const util::Unorm8x4& color) { vertexColors[index] = color; }
// 0x116d410 _ZN2nn4ui2d7Picture8FinalizeEPNS_3gfx6DeviceE
void Picture::Finalize(gfx::Device* device) {
    Pane::Finalize(device); if (material != nullptr && !(material->p49 & 1)) { material->Finalize(device); if (Material* m = material) { m->V0(); Layout::FreeMemory(m); } material = nullptr; }
    const u8 kind = GetShapeKind(); if (kind <= 3) { texCoords.Free(); return; }
    ShapeInfo*& info = GetShape(); if (info == nullptr) { return; }
    if (void* p = info->shape->GetVertexBuffer()) { Layout::FreeMemory(p); } if (void* p = info->shape->GetIndexBuffer()) { Layout::FreeMemory(p); }
    Layout::DeleteObj(info->shape); if (info != nullptr) { Layout::FreeMemory(info); } info = nullptr;
}
struct ResTexGen { u32 kind; void* matrix; };
inline const MaterialBits& GetCapacity(const Material* m) { return m->GetBits(); }
inline MaterialBits& GetCounts(Material* m) { return *(const_cast<MaterialBits*>(&m->GetBits()) + 1); }
// OPEN 0x116d550 _ZN2nn4ui2d7Picture13AppendTextureEPKNS0_11TextureInfoE: 14 words, the number of textures is kept in two forms
void Picture::AppendTexture(const TextureInfo* texture) {
    Material* m = material; const MaterialBits& capacity = GetCapacity(m); MaterialBits& counts = GetCounts(m); const int index = counts.textures;
    if (static_cast<u32>(index) >= capacity.textures || counts.texGens >= capacity.texGens) { return; }
    static_cast<TextureMap*>(m->memory)[counts.textures].Set(texture); counts.textures++; GetCounts(material).texGens = GetCounts(material).textures;
    const MaterialBits& bits = GetCapacity(material); ResTexGen* gens = reinterpret_cast<ResTexGen*>(static_cast<u8*>(material->memory) + (bits.textures * 16 + bits.texSrts * 20)); gens[index].kind = 0; gens[index].matrix = nullptr;
    texCoords.SetSize(GetCounts(material).textures);
    if (size.width == 0.0f && size.height == 0.0f && GetCounts(material).textures == 1) {
        const RenderTarget* first = static_cast<const RenderTarget*>(static_cast<TextureMap*>(material->memory)[0].texture);
        if (first != nullptr) { const TextureSize pixels = first->GetSize(); const Size s = { static_cast<float>(pixels.width), static_cast<float>(pixels.height) }; size.width = s.width; size.height = s.height; } else { size.width = 0.0f; size.height = 0.0f; } dirtyMatrix = 1;
    }
}
} }  // namespace nn::ui2d
