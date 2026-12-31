// level: O3 no-exceptions
// flags: -g
// nn::ui2d::Material: the textures that the material owns.
#include "sdk/base.h"
#include "sdk/ui2d_Material.h"
namespace nn { namespace ui2d {
inline const MaterialBits& GetUsed(const Material& m) { return reinterpret_cast<const MaterialBits*>(&m.colors + 1)[1]; }
inline u8 GetTextureCount(const Material* m) { return GetUsed(*m).textures; }
// 0x1161f60 _ZN2nn4ui2d8Material14DeleteTexturesEPNS_3gfx6DeviceE
void Material::DeleteTextures(gfx::Device* device) {
    for (u32 i = 0; i < GetBits().textures; ++i) {
        const TextureMap& map = static_cast<const TextureMap*>(memory)[i];
        if (map.isOwned) { RenderTargetTexture* owner = static_cast<const RenderTarget*>(map.texture)->GetOwner(); if (owner != nullptr) { owner->Finalize(device); Layout::DeleteObj(owner); } }
        else if (map.isCaptured) { TextureInfo* texture = static_cast<TextureInfo*>(const_cast<void*>(map.texture)); if (PlaceholderTextureInfo* target = DynamicCast<PlaceholderTextureInfo>(texture)) { target->Finalize(device); Layout::DeleteObj(target); } }
        static_cast<TextureMap*>(memory)[i].Clear(); static_cast<TextureMap*>(memory)[i].ClearFlags();
    }
}
// OPEN 0x1160c00 _ZN2nn4ui2d8Material13BuildCapturesEPNS0_11BuildResultEPNS_3gfx6DeviceERKNS0_11BuildArgSetE: 152 lines, first draft
void Material::BuildCaptures(BuildResult* result, gfx::Device* device, const BuildArgSet& args) {
    const TextureMap* maps = static_cast<const TextureMap*>(memory);
    for (u8 i = 0, count = GetTextureCount(this); i < count; ++i) {
        const TextureMap& map = maps[i]; if (!map.isOwned) { continue; }
        const RenderTarget* target = static_cast<const RenderTarget*>(map.texture); const CaptureTexture* capture = DynamicCast<const CaptureTexture>(target->GetOwner()); const VectorTexture* vector = DynamicCast<const VectorTexture>(target->GetOwner());
        RenderTargetTextureLifetime* lifetime = args.renderTargets->FromTop(map.depth);
        if (capture != nullptr) { lifetime->SetCaptureResource(capture->name); } else if (vector != nullptr) { lifetime->InitializeVectorTexture(&result->memorySize, device, args.layout, args.layout->accessor, vector->name); }
    }
}
// OPEN 0x11619f0 _ZN2nn4ui2d8Material12CopyTexturesERKS1_RKNS1_8CopyArgsE: 95 lines, order of the pieces that are copied
void Material::CopyTextures(const Material& other, const CopyArgs& args) {
    const TextureMap* from = static_cast<const TextureMap*>(other.memory); TextureMap* to = static_cast<TextureMap*>(memory); u8 vectorIndex = 0;
    for (u8 i = 0, count = GetTextureCount(this); i < count; ++i) {
        TextureInfo* texture = static_cast<TextureInfo*>(const_cast<void*>(from[i].texture));
        if (PlaceholderTextureInfo* placeholder = DynamicCast<PlaceholderTextureInfo>(texture)) { to[i].isOwned = 0; to[i].depth = 0; to[i].isCaptured = 1; to[i].texture = Layout::NewObj<PlaceholderTextureInfo>(placeholder->name); continue; }
        RenderTarget* target = static_cast<RenderTarget*>(texture); if (target->GetOwner() == nullptr) { continue; }
        CaptureTexture* capture = DynamicCast<CaptureTexture>(target->GetOwner()); VectorTexture* vector = DynamicCast<VectorTexture>(target->GetOwner());
        RenderTargetTextureLifetime* lifetime = args.stack->IsValid() ? args.stack->FromTop(from[i].depth) : nullptr; bool isCreated = false; RenderTargetTexture* owner = nullptr;
        if (capture != nullptr) { owner = lifetime->AddCaptureTexture(&isCreated, capture); }
        else if (vector != nullptr) {
            VectorTexture* copy = lifetime->AddVectorTexture(args.device, args.layout, vector); isCreated = true;  VectorTextureParameter* parameter = &MaterialPieces::Get<VectorTextureParameter, MaterialPieces::Vectors>(this)[vectorIndex]; const VectorTextureParameter* source = &MaterialPieces::Get<VectorTextureParameter, MaterialPieces::Vectors>(&other)[vectorIndex]; *parameter = *source; ++vectorIndex; parameter->texture = copy; copy->clearColor = parameter->clearColor; owner = copy;
        }
        TextureMap& map = to[i]; map.isOwned = isCreated; map.depth = from[i].depth; map.texture = owner->target;
    }
}
} }  // namespace nn::ui2d
