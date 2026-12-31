// nn::util: matrix functions that the g3d library builds into its own code. Names of the helpers are guesses.
#pragma once
#include "sdk/vfx.h"
#include "sdk/g3d.h"
namespace nn {
namespace util {
struct Matrix3x3 { float32x4_t v[3]; };
struct TwoVectors { uint8x16x2_t v; };
inline TwoVectors MakeTwo(float32x4_t a, float32x4_t b) { TwoVectors t; t.v.val[0] = vreinterpretq_u8_f32(a); t.v.val[1] = vreinterpretq_u8_f32(b); return t; }
inline float32x2_t PickTwo(const TwoVectors& t, u64 bytes) { return vreinterpret_f32_u8(vqtbl2_u8(t.v, vcreate_u8(bytes))); }
inline float32x2_t SwapLow(float32x4_t v) { const uint8x8_t low = vreinterpret_u8_f32(vget_low_f32(v)); return vreinterpret_f32_u8(vext_u8(low, low, 4)); }
inline void MatrixFromQuaternion(float32x4_t* out, float32x4_t q) {
    const float32x4_t v = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(q), uint32x4_t{ 0xffffffff, 0xffffffff, 0xffffffff, 0 }));
    float32x4_t a = vcombine_f32(SwapLow(v), PickTwo(v, 0x0f0e0d0c03020100)); float32x4_t b = vcombine_f32(PickTwo(v, 0x0b0a09080b0a0908), PickTwo(v, 0x0f0e0d0c07060504)); a = vmulq_f32(a, a); b = vmulq_f32(b, b); a = vaddq_f32(a, a); b = vaddq_f32(b, b); const float32x4_t diagonal = vsubq_f32(float32x4_t{ 1.0f, 1.0f, 1.0f, 0.0f }, vaddq_f32(b, a)); float32x4_t c = PermuteYZXW(v); c = vmulq_f32(c, v); c = vaddq_f32(c, c); float32x4_t d = PermuteZXYW(v); d = vmulq_laneq_f32(d, q, 3); d = vaddq_f32(d, d); 
    const TwoVectors both = MakeTwo(vaddq_f32(d, c), vsubq_f32(c, d));
    const float32x4_t e = vcombine_f32(PickTwo(both, 0x171615140b0a0908), PickTwo(both, 0x1f1e1d1c1f1e1d1c)), f = vcombine_f32(PickTwo(both, 0x1b1a191803020100), PickTwo(both, 0x0706050413121110));
    const TwoVectors df = MakeTwo(diagonal, f), de = MakeTwo(diagonal, e);
    out[0] = vcombine_f32(PickTwo(df, 0x1312111003020100), PickTwo(df, 0x0f0e0d0c17161514)); out[1] = vcombine_f32(PickTwo(df, 0x070605041b1a1918), PickTwo(df, 0x0f0e0d0c1f1e1d1c)); out[2] = vcombine_f32(PickTwo(de, 0x1716151413121110), PickTwo(de, 0x0f0e0d0c0b0a0908));
}
inline void VectorSinCos(float32x4_t* sin, float32x4_t* cos, float32x4_t radian) {
    const float32x4_t half = vbslq_f32(vcgezq_f32(vmulq_f32(radian, vdupq_n_f32(detail::Float1Divided2Pi))), vdupq_n_f32(0.5f), vdupq_n_f32(-0.5f));
    float32x4_t x = vfmsq_f32(radian, vcvtq_f32_s32(vcvtq_s32_f32(vaddq_f32(vmulq_f32(radian, vdupq_n_f32(detail::Float1Divided2Pi)), half))), vdupq_n_f32(detail::Float2Pi));
    const uint32x4_t above = vcgtq_f32(x, vdupq_n_f32(detail::FloatPiDivided2)); x = vbslq_f32(above, vsubq_f32(vdupq_n_f32(detail::FloatPi), x), x); float32x4_t sign = vbslq_f32(above, vdupq_n_f32(-1.0f), vdupq_n_f32(1.0f)); 
    const uint32x4_t below = vcltq_f32(x, vdupq_n_f32(-detail::FloatPiDivided2)); x = vbslq_f32(below, vsubq_f32(vdupq_n_f32(-detail::FloatPi), x), x); sign = vbslq_f32(below, vdupq_n_f32(-1.0f), sign); 
    const float32x4_t x2 = vmulq_f32(x, x); const float* s = detail::SinCoefficients; const float* c = detail::CosCoefficients;
    const float32x4_t s0 = vdupq_n_f32(-s[0]), s1 = vdupq_n_f32(s[1]), s2 = vdupq_n_f32(-s[2]), s3 = vdupq_n_f32(s[3]), s4 = vdupq_n_f32(-s[4]), c0 = vdupq_n_f32(-c[0]), c1 = vdupq_n_f32(c[1]), c2 = vdupq_n_f32(-c[2]), c3 = vdupq_n_f32(c[3]), c4 = vdupq_n_f32(-c[4]), one = vdupq_n_f32(1.0f);
    const float32x4_t a = vfmaq_f32(one, vfmaq_f32(s4, vfmaq_f32(s3, vfmaq_f32(s2, vfmaq_f32(s1, s0, x2), x2), x2), x2), x2), b = vfmaq_f32(one, vfmaq_f32(c4, vfmaq_f32(c3, vfmaq_f32(c2, vfmaq_f32(c1, c0, x2), x2), x2), x2), x2);
    *sin = vmulq_f32(a, x); *cos = vmulq_f32(b, sign);
}
inline void MatrixFromEuler(float32x4_t* out, const float32x4_t& radian) {
    float32x4_t s, c; VectorSinCos(&s, &c, radian);
    const float32x2_t sx = vget_low_f32(s), cx = vget_low_f32(c);
    const float32x2_t cy = vdup_lane_f32(cx, 1);
    const float32x2_t sy = vdup_lane_f32(sx, 1);
    const float32x2_t sz = vget_high_f32(s);
    const float32x2_t cz = vget_high_f32(c);
    out[0] = vmulq_f32(vcombine_f32(vset_lane_f32(vgetq_lane_f32(c, 1), cy, 1), float32x2_t{ -1.0f, 0.0f }), vcombine_f32(vzip1_f32(cz, sz), vset_lane_f32(0.0f, sy, 1)));
    const float32x4_t row = vmulq_f32(vcombine_f32(vset_lane_f32(vgetq_lane_f32(s, 1), sy, 1), float32x2_t{ 1.0f, 0.0f }), vcombine_f32(vzip1_f32(cz, sz), vset_lane_f32(0.0f, cy, 1)));
    const float32x4_t side = vcombine_f32(vzip1_f32(sz, cz), vdup_n_f32(0.0f));
    out[1] = vaddq_f32(vmulq_f32(vmulq_laneq_f32(side, c, 0), float32x4_t{ -1.0f, 1.0f, 0.0f, 0.0f }), vmulq_laneq_f32(row, s, 0));
    out[2] = vaddq_f32(vmulq_f32(vmulq_laneq_f32(side, s, 0), float32x4_t{ 1.0f, -1.0f, 0.0f, 0.0f }), vmulq_laneq_f32(row, c, 0));
}
inline float32x4_t VectorLength(float32x4_t v) { const float32x4_t s = vmulq_f32(v, v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum); return vsqrtq_f32(vcombine_f32(sum, sum)); }
inline float VectorNormalize(float32x4_t* out, float32x4_t v) {
    const float32x4_t s = vmulq_f32(v, v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum);
    const float32x4_t length = vcombine_f32(sum, sum); float32x4_t e = vrsqrteq_f32(length);
    e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length))); e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(length, e)));
    *out = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(vmulq_f32(v, e)), vmvnq_u32(vceqzq_f32(length)))); return vgetq_lane_f32(length, 0);
}
inline void MatrixMultiply(Matrix4x3fType* out, const Matrix4x3fType& a, const Matrix4x3fType& matrix) {
    const float32x4_t a0 = a.v[0], a1 = a.v[1], a2 = a.v[2], a3 = a.v[3]; const Matrix4x3fType m = matrix; const float32x4_t r0 = TransformNormal(a0, m), r1 = TransformNormal(a1, m), r2 = TransformNormal(a2, m), r3 = vaddq_f32(m.v[3], TransformNormal(a3, m));
    out->v[0] = r0; out->v[1] = r1; out->v[2] = r2; out->v[3] = r3;
}
inline void MatrixLoad(Matrix4x3fType* out, const float* rows) {          // three rows of four, as in a uniform block
    const float32x4_t x = vld1q_f32(rows), y = vld1q_f32(rows + 4), z = vld1q_f32(rows + 8), zero = vdupq_n_f32(0.0f); const float32x4x2_t xz = vzipq_f32(x, z), y0 = vzipq_f32(y, zero), low = vzipq_f32(xz.val[0], y0.val[0]), high = vzipq_f32(xz.val[1], y0.val[1]);
    out->v[0] = low.val[0]; out->v[1] = low.val[1]; out->v[2] = high.val[0]; out->v[3] = high.val[1];
}
inline void MatrixStore(float* rows, const Matrix4x3fType& m) {
    const float32x4x2_t xz = vzipq_f32(m.v[0], m.v[2]), yw = vzipq_f32(m.v[1], m.v[3]); float32x2x2_t x, y, z;
    x.val[0] = vget_low_f32(xz.val[0]); x.val[1] = vget_low_f32(yw.val[0]); y.val[0] = vget_high_f32(xz.val[0]); y.val[1] = vget_high_f32(yw.val[0]); z.val[0] = vget_low_f32(xz.val[1]); z.val[1] = vget_low_f32(yw.val[1]);
    vst2_f32(rows, x); vst2_f32(rows + 4, y); vst2_f32(rows + 8, z);
}
inline void MatrixScaleBases(Matrix4x3fType* out, const Matrix4x3fType& m, const Vector3fType& scale) {
    const float32x4_t m0 = m.v[0], m1 = m.v[1], m2 = m.v[2], r3 = m.v[3], s = scale.v, r0 = vmulq_laneq_f32(m0, s, 0), r1 = vmulq_laneq_f32(m1, s, 1), r2 = vmulq_laneq_f32(m2, s, 2); out->v[0] = r0; out->v[1] = r1; out->v[2] = r2; out->v[3] = r3;
}
inline void VectorMultiply(Vector3fType* out, const Vector3fType& a, const Vector3fType& b) { out->v = vmulq_f32(a.v, b.v); }
}
namespace g3d {
void CalculateBillboard(u32 kind, util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone);        // 0x113b420
}
}
