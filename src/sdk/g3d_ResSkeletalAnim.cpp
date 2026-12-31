// nn::g3d: the animation of a bone. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// 0x112dee0 _ZNK2nn3g3d11ResBoneAnim10InitializeEPNS0_14BoneAnimResultEPKNS0_7ResBoneE
void ResBoneAnim::Initialize(BoneAnimResult* result, const ResBone* bone) const {
    static const util::Float3 One = { 1.0f, 1.0f, 1.0f }; static const util::Float4 Identity = { 0.0f, 0.0f, 0.0f, 1.0f };
    const u32 baseFlag = flag; const float* base = baseValues;
    if (baseFlag & Flag_BaseScale) { result->scale = *reinterpret_cast<const util::Float3*>(base); base += 3; } else { result->scale = bone ? bone->scale : One; }
    if (baseFlag & Flag_BaseRotate) { result->rotate = *reinterpret_cast<const util::Float4*>(base); base += 4; } else { result->rotate = bone ? bone->rotate : Identity; }
    if (baseFlag & Flag_BaseTranslate) { result->translate = *reinterpret_cast<const util::Float3*>(base); } else { result->translate = bone ? bone->translate : *reinterpret_cast<const util::Float3*>(&Identity); }
    result->flag = baseFlag & Flag_TransformMask; if (bone) { result->flag |= bone->flag & Flag_SegmentMask; }
}
// 0x112dfa0 _ZNK2nn3g3d11ResBoneAnim8EvaluateEPNS0_14BoneAnimResultEf
void ResBoneAnim::Evaluate(BoneAnimResult* result, float frame) const { for (int i = 0, count = GetCurveCount(); i < count; ++i) { const ResAnimCurve* curve = GetCurve(i); float* target = reinterpret_cast<float*>(reinterpret_cast<u8*>(result) + curve->targetOffset); *target = curve->EvalFloat(frame); } }
// 0x112e030 _ZNK2nn3g3d11ResBoneAnim8EvaluateEPNS0_14BoneAnimResultEfPNS0_14AnimFrameCacheE
void ResBoneAnim::Evaluate(BoneAnimResult* result, float frame, AnimFrameCache* cache) const { for (int i = 0, count = GetCurveCount(); i < count; ++i) { const ResAnimCurve* curve = GetCurve(i); float* target = reinterpret_cast<float*>(reinterpret_cast<u8*>(result) + curve->targetOffset); *target = curve->EvalFloat(frame, &cache[i]); } }
}  // namespace g3d
}  // namespace nn
