// nn::g3d: the animation of key shapes. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// 0x112dd00 _ZNK2nn3g3d18ResVertexShapeAnim8EvaluateEPffPKa
void ResVertexShapeAnim::Evaluate(float* result, float frame, const s8* bindTable) const {
    const ResKeyShapeAnim* anim = keyShapeAnims;
    for (int i = 0, count = GetKeyShapeAnimCount(); i < count; ++i, ++anim) { if (bindTable[i] == BindIndex_NotBound || anim->curveIndex == BindIndex_NotBound) { continue; } result[i] = GetCurve(anim->curveIndex)->EvalFloat(frame); }
}
// 0x112ddb0 _ZNK2nn3g3d18ResVertexShapeAnim8EvaluateEPffPKaPNS0_14AnimFrameCacheE
void ResVertexShapeAnim::Evaluate(float* result, float frame, const s8* bindTable, AnimFrameCache* cache) const {
    const ResKeyShapeAnim* anim = keyShapeAnims;
    for (int i = 0, count = GetKeyShapeAnimCount(); i < count; ++i, ++anim) { if (bindTable[i] == BindIndex_NotBound || anim->curveIndex == BindIndex_NotBound) { continue; } result[i] = GetCurve(anim->curveIndex)->EvalFloat(frame, &cache[anim->curveIndex]); }
}
// 0x112de60 _ZNK2nn3g3d18ResVertexShapeAnim10InitializeEPf
void ResVertexShapeAnim::Initialize(float* result) const { result[0] = 0.0f; const float* base = baseValues; for (int i = 1, count = GetKeyShapeAnimCount(); i < count; ++i) { result[i] = base[i - 1]; } }
}  // namespace g3d
}  // namespace nn
