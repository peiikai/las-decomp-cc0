// nn::g3d: materials with their textures, samplers and parameters. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace gfx { namespace util { void SetMemoryPoolDebugLabel(detail::MemoryPool* pool, const char* label); void SetBufferDebugLabel(detail::Buffer* buffer, const char* label); void SetSamplerDebugLabel(detail::Sampler* sampler, const char* label); } }        // 0x1148a50, 0x1148a70, 0x1148a90
namespace g3d {
extern const ResShaderParam::ConvertCallback s_ConvertCallback[] __attribute__((visibility("hidden")));      // 0x1c5dcc8
// 0x112b110 _ZN2nn3g3d11ResMaterial11BindTextureEPFNS0_10TextureRefEPKcPvES5_
BindResult ResMaterial::BindTexture(TextureBindCallback callback, void* userData) {
    BindResult result;
    for (int i = 0, count = GetTextureCount(); i < count; ++i) {
        if (textures[i] == nullptr || textureSlots[i].value == ~0ul) { const TextureRef ref = callback(textureNames[i]->GetData(), userData); textures[i] = ref.view; textureSlots[i] = ref.descriptorSlot; if (ref.view && ref.descriptorSlot.value != ~0ul) { result.flags |= BindResult::Flag_Success; } else { result.flags |= BindResult::Flag_Failure; } }
    }
    return result;
}
// 0x112b1f0 _ZN2nn3g3d11ResMaterial14ReleaseTextureEv
void ResMaterial::ReleaseTexture() { for (int i = 0, count = GetTextureCount(); i < count; ++i) { textures[i] = nullptr; textureSlots[i].Invalidate(); } }
// 0x112b280 _ZN2nn3g3d11ResMaterial5SetupEPNS_3gfx6detail6DeviceE
void ResMaterial::Setup(gfx::detail::Device* device) {
    for (int i = 0, count = GetSamplerCount(); i < count; ++i) { const gfx::detail::SamplerInfo& info = samplerInfos[i]; gfx::detail::Sampler* sampler = &samplers[i]; new (sampler) gfx::detail::Sampler(); sampler->Initialize(device, info); gfx::util::SetSamplerDebugLabel(sampler, samplerDic ? samplerDic->GetKey(i) : nullptr); }
    for (int i = 0, count = GetShaderParamCount(); i < count; ++i) { ResShaderParam* param = &shaderParams[i]; if (param->type >= ResShaderParam::Type_Srt2D && param->convert == nullptr) { param->convert = s_ConvertCallback[param->type - ResShaderParam::Type_Srt2D]; } }
}
// 0x112b390 _ZN2nn3g3d11ResMaterial7CleanupEPNS_3gfx6detail6DeviceE
void ResMaterial::Cleanup(gfx::detail::Device* device) { for (int i = 0, count = GetSamplerCount(); i < count; ++i) { if (samplers[static_cast<u32>(i)].state) { gfx::detail::Sampler* sampler = &samplers[i]; sampler->Finalize(device); sampler->~Sampler(); } } }
}  // namespace g3d
}  // namespace nn
