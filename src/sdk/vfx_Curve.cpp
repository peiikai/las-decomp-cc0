// nn::vfx: values between keys, and points on a curve. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <math.h>
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
void CalculateEmitterAnimation(util::Float3* out, bool* isFinished, const ResEmitterAnimation* animation, float time);
void CalculateHermite(util::Vector3fType* out, const util::Vector3fType& p0, const util::Vector3fType& t0, const util::Vector3fType& p1, const util::Vector3fType& t1, float t);
// OPEN 0x1193b40 _ZN2nn3vfx6detail25CalculateEmitterAnimationEPNS_4util6Float3EPbPKNS1_19ResEmitterAnimationEf: 2 words: another register for one difference
void CalculateEmitterAnimation(util::Float3* out, bool* isFinished, const ResEmitterAnimation* a, float time) {
    const int count = a->count; const AnimationKey& last = a->keys[count - 1]; const float lastTime = last.time; float t = time; if (count == 0) { return; }
    if (count == 1) { out->x = a->keys[0].x; out->y = a->keys[0].y; out->z = a->keys[0].z; return; }
    if (a->isLoop) { t = fmodf(time, lastTime); }
    if (t < a->keys[0].time) { out->x = a->keys[0].x; out->y = a->keys[0].y; out->z = a->keys[0].z; return; }
    if (last.time <= t) { out->x = last.x; out->y = last.y; out->z = last.z; *isFinished = true; return; }
    for (int i = 0; i < count; ++i) {
        const float t0 = a->keys[i].time, t1 = a->keys[i + 1].time;
        if (t0 <= t && t < t1) {
            util::Vector3fType v0, v1; v0.v = util::LoadFloat3(&a->keys[i].x); v1.v = util::LoadFloat3(&a->keys[i + 1].x);
            const float length = t1 - t0, ratio = (t - t0) / length; const float32x4_t r = vaddq_f32(v0.v, vmulq_n_f32(vsubq_f32(v1.v, v0.v), ratio));
            vst1_f32(&out->x, vget_low_f32(r)); vst1q_lane_f32(&out->z, r, 2); return;
        }
    }
}
// 0x11940a0 _ZN2nn3vfx6detail16CalculateHermiteEPNS_4util12Vector3fTypeERKS3_S6_S6_S6_f
void CalculateHermite(util::Vector3fType* out, const util::Vector3fType& p0, const util::Vector3fType& t0, const util::Vector3fType& p1, const util::Vector3fType& t1, float t) {
    const float32x4_t m0 = { 2.0f, -3.0f, 0.0f, 1.0f }, m1 = { -2.0f, 3.0f, 0.0f, 0.0f }, m2 = { 1.0f, -2.0f, 1.0f, 0.0f }, m3 = { 1.0f, -1.0f, 0.0f, 0.0f };
    const float32x4_t p = p0.v, q = p1.v, u = t0.v, w = t1.v;
    float32x4_t x = vmulq_n_f32(m0, p[0]);
    x = vfmaq_n_f32(x, m1, q[0]);
    x = vfmaq_n_f32(x, m2, u[0]);
    x = vfmaq_n_f32(x, m3, w[0]);
    float32x4_t y = vmulq_n_f32(m0, p[1]);
    y = vfmaq_n_f32(y, m1, q[1]);
    y = vfmaq_n_f32(y, m2, u[1]);
    y = vfmaq_n_f32(y, m3, w[1]);
    float32x4_t z = vmulq_n_f32(m0, p[2]);
    z = vfmaq_n_f32(z, m1, q[2]);
    z = vfmaq_n_f32(z, m2, u[2]);
    z = vfmaq_n_f32(z, m3, w[2]);
    const float t2 = t * t, t3 = t2 * t;
    util::VectorSet(out, t3 * x[0] + t2 * x[1] + t * x[2] + x[3], t3 * y[0] + t2 * y[1] + t * y[2] + y[3], t3 * z[0] + t2 * z[1] + t * z[2] + z[3]);
}
} } }
