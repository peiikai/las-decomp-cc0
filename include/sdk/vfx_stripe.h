// nn::vfx: what the kinds of lines behind particles have in common. Names are guesses.
#pragma once
#include "sdk/vfx.h"
namespace nn { namespace util {
inline float32x2_t LengthSquared(float32x4_t v) { const float32x4_t s = vmulq_f32(v, v); const float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); return vpadd_f32(sum, sum); }
inline float32x4_t Normalize(float32x4_t v) {
    const float32x4_t s = vmulq_f32(v, v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum);
    const float32x4_t length = vcombine_f32(sum, sum); float32x4_t e = vrsqrteq_f32(length);
    e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length))); e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length)));
    return vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(vmulq_f32(v, e)), vmvnq_u32(vceqzq_f32(length))));
}
inline void SetFromVector4(Vector3fType* out, const Vector4fType& a) { VectorSetX(out, VectorGetX(a)); VectorSetY(out, VectorGetY(a)); VectorSetZ(out, VectorGetZ(a)); }
inline float32x4_t ClearW(float32x4_t v) { return vsetq_lane_f32(0.0f, v, 3); }
} }
namespace nn { namespace vfx { namespace detail {
struct StripeVertex { util::Float3 position; float width; util::Float3 side; float rate; util::Float3 normal; float index; float p30[3]; float p3c; float p40[4]; };       // 0x50 bytes, two for each point
void CalculateHermite(util::Vector3fType* out, const util::Vector3fType& p0, const util::Vector3fType& t0, const util::Vector3fType& p1, const util::Vector3fType& t1, float t);        // 0x11940a0
void* GetDynamicPointer(const void* attribute, u32 index); const gfx::detail::GpuAddress* GetDynamicAddress(const void* attribute, u32 index); void FlushDynamic(const void* attribute); void FreeDelayed(void* p, bool isNow);        // 0x11afe40, 0x11afe60, 0x11afe50, 0x1193e00
void CalculateColor0(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, float life, float time); void CalculateColor1(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, float life, float time);       // 0x1196970, 0x11971a0
void CalculateScale(const void* system, util::Vector3fType* out, const EmitterResource* resource, const util::Vector3fType& scale, const util::Float4& random, float life, float time);        // 0x1196040
void CalculateParticlePosition(const void* system, util::Vector3fType* out, const EmitterResource* resource, const util::Vector3fType& base, const util::Vector4fType& random, float time);        // 0x1197570
void RotateAroundAxis(util::Vector3fType* out, const util::Vector3fType& a, const util::Vector3fType& axis, float angle);        // 0x1194180
inline void SetColumn(float32x4_t* out, float x, float y, float z) { *out = vcombine_f32(float32x2_t{ x, y }, float32x2_t{ z, 0.0f }); }
static inline void LoadFollowMatrix(util::Matrix4x3fType* out, const Emitter* emitter, const util::Float4& r0, const util::Float4& r1, const util::Float4& r2) {
    switch (emitter->resource->followType) {
    case 0: out->v[1] = emitter->matrix.v[1]; out->v[0] = emitter->matrix.v[0]; out->v[2] = emitter->matrix.v[2]; out->v[3] = emitter->matrix.v[3]; break;
    case 2: { const float32x4_t position = emitter->matrix.v[3]; const float a0 = r0.x, b0 = r1.x, c0 = r2.x, a1 = r0.y, b1 = r1.y, c1 = r2.y, a2 = r0.z, b2 = r1.z, c2 = r2.z; SetColumn(&out->v[0], a0, b0, c0); SetColumn(&out->v[1], a1, b1, c1); SetColumn(&out->v[2], a2, b2, c2); SetColumn(&out->v[3], vgetq_lane_f32(position, 0), vgetq_lane_f32(position, 1), vgetq_lane_f32(position, 2)); break; }
    default: { const float a0 = r0.x, b0 = r1.x, c0 = r2.x, a1 = r0.y, b1 = r1.y, c1 = r2.y, a2 = r0.z, b2 = r1.z, c2 = r2.z, a3 = r0.w, b3 = r1.w, c3 = r2.w; SetColumn(&out->v[0], a0, b0, c0); SetColumn(&out->v[1], a1, b1, c1); SetColumn(&out->v[2], a2, b2, c2); SetColumn(&out->v[3], a3, b3, c3); break; }
    }
}
inline void ScaleColor(util::Vector4fType* color, float scale) { util::VectorSetX(color, scale * util::VectorGetX(*color)); util::VectorSetY(color, scale * util::VectorGetY(*color)); util::VectorSetZ(color, scale * util::VectorGetZ(*color)); }
inline float GetFadeScale(const Emitter* e) { const ResEmitter* r = e->data->emitter; float scale = 1.0f; if (r->isFadeInScale) { scale = e->fadeIn; } if (r->isFadeOutScale) { scale *= e->fade; } return scale; }
} } }
