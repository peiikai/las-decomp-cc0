// nn::atk::Sound3DListener: the ear that hears the sounds with a place. The names follow older sound libraries.
#pragma once
#include "sdk/atk_SoundActor.h"
namespace nn { namespace atk {
inline float VectorDot(float32x4_t a, float32x4_t b) { const float32x4_t p = vmulq_f32(a, b); const float32x2_t h = vadd_f32(vget_high_f32(p), vget_low_f32(p)); return vget_lane_f32(vpadd_f32(h, h), 0); }
inline float VectorLength(float32x4_t a) { const float32x4_t p = vmulq_f32(a, a); const float32x2_t h = vadd_f32(vget_high_f32(p), vget_low_f32(p)); const float32x2_t s = vpadd_f32(h, h); return vgetq_lane_f32(vsqrtq_f32(vcombine_f32(s, s)), 0); }
} }
