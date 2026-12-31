// nn::g3d: the animation of parameters, texture patterns and visibility. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// OPEN 0x112bd10 _ZNK2nn3g3d18ResPerMaterialAnim19EvalShaderParamAnimILb1EEEvPvfPKsPNS0_14AnimFrameCacheE: 21 words, the start of the curves is one instruction early, registers follow
template <> void ResPerMaterialAnim::EvalShaderParamAnim<true>(void* result, float frame, const s16* bindTable, AnimFrameCache* cache) const {
    const ResShaderParamAnim* anim = shaderParamAnims; const ResAnimCurve* all = curves;
    for (int i = 0, count = GetShaderParamAnimCount(); i < count; ++i, ++anim) {
        if (bindTable[i] == BindIndex_NotBound) { continue; }
        int index = anim->beginCurve; int intCount = anim->intCurveCount; const ResAnimCurve* curve = &all[index]; int floatCount = anim->floatCurveCount; int k = 0; 
        for (; k < intCount; ++k, ++curve, ++cache) { static_cast<int*>(result)[index + k] = curve->EvalInt(frame, cache); }
        for (int m = 0; m < floatCount; ++m, ++k, ++curve, ++cache) { static_cast<float*>(result)[index + k] = curve->EvalFloat(frame, cache); }
    }
}
// OPEN 0x112be70 _ZNK2nn3g3d18ResPerMaterialAnim19EvalShaderParamAnimILb0EEEvPvfPKsPNS0_14AnimFrameCacheE: 14 words, as 0x112bd10
template <> void ResPerMaterialAnim::EvalShaderParamAnim<false>(void* result, float frame, const s16* bindTable, AnimFrameCache*) const {
    const ResShaderParamAnim* anim = shaderParamAnims; const ResAnimCurve* all = curves;
    for (int i = 0, count = GetShaderParamAnimCount(); i < count; ++i, ++anim) {
        if (bindTable[i] == BindIndex_NotBound) { continue; }
        int index = anim->beginCurve; int intCount = anim->intCurveCount; const ResAnimCurve* curve = &all[index]; int floatCount = anim->floatCurveCount; int k = 0; 
        for (; k < intCount; ++k, ++curve) { static_cast<int*>(result)[index + k] = curve->EvalInt(frame); }
        for (int m = 0; m < floatCount; ++m, ++k, ++curve) { static_cast<float*>(result)[index + k] = curve->EvalFloat(frame); }
    }
}
// 0x112bfa0 _ZNK2nn3g3d18ResPerMaterialAnim22EvalTexturePatternAnimILb1EEEvPifPKsPNS0_14AnimFrameCacheE
template <> void ResPerMaterialAnim::EvalTexturePatternAnim<true>(int* result, float frame, const s16* bindTable, AnimFrameCache* cache) const {
    const ResTexturePatternAnim* anim = texturePatternAnims; int k = 0;
    for (int i = 0, count = GetTexturePatternAnimCount(); i < count; ++i, ++anim) { if (bindTable[i] == BindIndex_NotBound || anim->curveIndex == InvalidIndex) { continue; } result[k] = GetCurve(anim->curveIndex)->EvalInt(frame, &cache[k]); ++k; }
}
// 0x112c060 _ZNK2nn3g3d18ResPerMaterialAnim22EvalTexturePatternAnimILb0EEEvPifPKsPNS0_14AnimFrameCacheE
template <> void ResPerMaterialAnim::EvalTexturePatternAnim<false>(int* result, float frame, const s16* bindTable, AnimFrameCache*) const {
    const ResTexturePatternAnim* anim = texturePatternAnims; int k = 0;
    for (int i = 0, count = GetTexturePatternAnimCount(); i < count; ++i, ++anim) { if (bindTable[i] == BindIndex_NotBound || anim->curveIndex == InvalidIndex) { continue; } result[k] = GetCurve(anim->curveIndex)->EvalInt(frame); ++k; }
}
// 0x112c120 _ZNK2nn3g3d18ResPerMaterialAnim18EvalVisibilityAnimILb1EEEvPifPNS0_14AnimFrameCacheE
template <> void ResPerMaterialAnim::EvalVisibilityAnim<true>(int* result, float frame, AnimFrameCache* cache) const { if (visibilityCurveIndex != InvalidIndex) { *result = GetCurve(visibilityCurveIndex)->EvalInt(frame, cache); } }
// 0x112c170 _ZNK2nn3g3d18ResPerMaterialAnim18EvalVisibilityAnimILb0EEEvPifPNS0_14AnimFrameCacheE
template <> void ResPerMaterialAnim::EvalVisibilityAnim<false>(int* result, float frame, AnimFrameCache*) const { if (visibilityCurveIndex != InvalidIndex) { *result = GetCurve(visibilityCurveIndex)->EvalInt(frame); } }
// 0x112c1d0 _ZN2nn3g3d15ResMaterialAnim11BindTextureEPFNS0_10TextureRefEPKcPvES5_
BindResult ResMaterialAnim::BindTexture(TextureBindCallback callback, void* userData) {
    BindResult result;
    for (int i = 0, count = GetTextureCount(); i < count; ++i) {
        if (textures[i] == nullptr || textureSlots[i].value == ~0ul) { const TextureRef ref = callback(textureNames[i]->GetData(), userData); textures[i] = ref.view; textureSlots[i] = ref.descriptorSlot; if (ref.view && ref.descriptorSlot.value != ~0ul) { result.flags |= BindResult::Flag_Success; } else { result.flags |= BindResult::Flag_Failure; } }
    }
    return result;
}
// 0x112c2b0 _ZN2nn3g3d15ResMaterialAnim14ReleaseTextureEv
void ResMaterialAnim::ReleaseTexture() { for (int i = 0, count = GetTextureCount(); i < count; ++i) { textures[i] = nullptr; textureSlots[i].Invalidate(); } }
}  // namespace g3d
}  // namespace nn
