// nn::g3d: the animation of a camera. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// 0x112d5d0 _ZNK2nn3g3d13ResCameraAnim10InitializeEPNS0_16CameraAnimResultE
void ResCameraAnim::Initialize(CameraAnimResult* result) const { *result = *baseValue; }
// 0x112d600 _ZNK2nn3g3d13ResCameraAnim8EvaluateEPNS0_16CameraAnimResultEf
void ResCameraAnim::Evaluate(CameraAnimResult* result, float frame) const { for (int i = 0, count = GetCurveCount(); i < count; ++i) { const ResAnimCurve* curve = GetCurve(i); float* target = reinterpret_cast<float*>(reinterpret_cast<u8*>(result) + curve->targetOffset); *target = curve->EvalFloat(frame); } }
// 0x112d690 _ZNK2nn3g3d13ResCameraAnim8EvaluateEPNS0_16CameraAnimResultEfPNS0_14AnimFrameCacheE
void ResCameraAnim::Evaluate(CameraAnimResult* result, float frame, AnimFrameCache* cache) const { for (int i = 0, count = GetCurveCount(); i < count; ++i) { const ResAnimCurve* curve = GetCurve(i); float* target = reinterpret_cast<float*>(reinterpret_cast<u8*>(result) + curve->targetOffset); *target = curve->EvalFloat(frame, &cache[i]); } }
}  // namespace g3d
}  // namespace nn
