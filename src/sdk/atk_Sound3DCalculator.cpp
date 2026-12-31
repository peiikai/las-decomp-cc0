// nn::atk::Sound3DCalculator: the sums behind the sounds with a place. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Sound3DCalculator.h"
extern "C" { float cosf(float); float atan2f(float, float); float powf(float, float); }   // 0x1431a30, 0x14318f0, 0x1431990
namespace nn { namespace atk {
using namespace detail;
namespace {
inline float CalculateDecay(float distance, float maxDistance, float ratio, float unitDistance, u8 curve) {
    float v = 1.0f;
    if (distance > maxDistance) { switch (curve) { case 1: v = powf(ratio, (distance - maxDistance) / unitDistance); break; case 2: v = 1.0f - (1.0f - ratio) * ((distance - maxDistance) / unitDistance); if (v < 0.0f) { v = 0.0f; } break; } }
    return v;
}
inline float Interpolate(float x, float x1, float y1, float x2, float y2) { if (x1 == x2) { return (y1 + y2) * 0.5f; } const float d = x1 - x2; return (y1 - y2) * x / d + (x1 * y2 - x2 * y1) / d; }
}
// 0x10e18b0 _ZN2nn3atk17Sound3DCalculator15CalculateVolumeEPfPifRKNS0_14Sound3DManagerERKNS0_15Sound3DListenerERKNS0_12Sound3DParamE
void Sound3DCalculator::CalculateVolume(float* volume, int* priority, float distance, const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param) {
    const int reduction = manager.maxPriorityReduction; const float v = CalculateDecay(distance, listener.maxVolumeDistance, param.decayRatio, listener.unitDistance, param.decayCurve);
    const int p = -static_cast<int>((1.0f - v) * reduction); *volume = v; *priority = p;
}
// 0x10e1970 _ZN2nn3atk17Sound3DCalculator12CalculatePanEPfS2_RKNS0_14Sound3DManagerERKNS0_15Sound3DListenerERKNS0_12Sound3DParamERKNS0_13Sound3DEngine8PanParamE
void Sound3DCalculator::CalculatePan(float* pan, float* surroundPan, const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, const Sound3DEngine::PanParam& panParam) {
    const Float32x4 p = param.position.v; Vector3f position; const Float32x4 m0 = listener.matrix.row[0].v, m1 = listener.matrix.row[1].v, m2 = listener.matrix.row[2].v, m3 = listener.matrix.row[3].v;
    Float32x4 r = vmulq_lane_f32(m0, vget_low_f32(p), 0); r = vfmaq_lane_f32(r, m1, vget_low_f32(p), 1); r = vfmaq_lane_f32(r, m2, vget_high_f32(p), 0); position.v = vaddq_f32(m3, r);
    const float length = VectorLength(position.v);
    CalculatePanFromPosition(position, pan, surroundPan, listener.interiorSize, length, manager.panRange, panParam.frontAngle, panParam.rearAngle, panParam.initialPan);
}
// 0x10e19f0 _ZN2nn3atk17Sound3DCalculator14CalculatePitchEPffRKNS0_14Sound3DManagerERKNS0_15Sound3DListenerERKNS0_12Sound3DParamERK13__Float32x4_t
void Sound3DCalculator::CalculatePitch(float* pitch, float distance, const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, const Float32x4& difference) {
    const float sonic = manager.sonicVelocity; if (sonic == 0.0f) { *pitch = 1.0f; return; }
    float source, ear;
    if (distance > 0.0f) { const Float32x4 direction = vmulq_n_f32(difference, 1.0f / distance); source = VectorDot(direction, param.velocity.v); ear = -VectorDot(direction, listener.velocity.v); }
    else { source = VectorLength(param.velocity.v); ear = VectorLength(listener.velocity.v); }
    const float factor = param.dopplerFactor * (1.0f / 32.0f); ear *= factor; source *= factor;
    if (ear > sonic) { *pitch = 0.0f; return; }
    if (sonic <= -source) { *pitch = 65535.0f; return; }
    *pitch = (sonic - ear) / (sonic + source);
}
// OPEN 0x10e1af0 _ZN2nn3atk17Sound3DCalculator15CalculateFilterEPffRKNS0_14Sound3DManagerERKNS0_15Sound3DListenerERKNS0_12Sound3DParamE: 4 of 16 words
// Two registers are swapped (the limit and the factor).
void Sound3DCalculator::CalculateFilter(float* value, float distance, const Sound3DManager&, const Sound3DListener& listener, const Sound3DParam&) {
    float v = 0.0f; if (distance > listener.maxVolumeDistance) { v = (distance - listener.maxVolumeDistance) / listener.unitDistance * listener.unitBiquadValue; if (v > listener.maxBiquadValue) { v = listener.maxBiquadValue; } } *value = v;
}
// 0x10e1b30 _ZN2nn3atk17Sound3DCalculator24CalculatePanFromPositionERKNS0_8Vector3fEPfS5_ffffff
void Sound3DCalculator::CalculatePanFromPosition(const Vector3f& position, float* pan, float* surroundPan, float interiorSize, float length, float panRange, float front, float rear, float initialPan) {
    Vector3f p;
    if (length == 0.0f) { p.v = vdupq_n_f32(0.0f); }
    else {
        const Float32x4 v = position.v; const float vx = vgetq_lane_f32(v, 0); Float32x4 flat = vsetq_lane_f32(0.0f, v, 1); float flatLength = VectorLength(flat);
        if (flatLength > interiorSize) { const float scale = interiorSize / flatLength; const float sx = vx * scale, sz = v[2] * scale; flat = vsetq_lane_f32(sx, flat, 0); flat = vsetq_lane_f32(sz, flat, 2); flat = vsetq_lane_f32(0.0f, flat, 3); flatLength = VectorLength(flat); }
        const float x = vx * flatLength / length, z = v[2] * flatLength / length; const Float32x4 q = { x, 0.0f, z, 0.0f }; p.v = q;
    }
    const float angle = atan2f(p.v[0], -p.v[2]); const float ratio = VectorLength(p.v) / interiorSize; const float pi = util::detail::FloatPi;  float x, y;
    if (angle < -rear) { x = Interpolate(angle, -pi, 0.0f, -rear, -1.0f); y = 1.0f; }
    else if (angle < -pi * 0.5f) { x = -1.0f; y = Interpolate(angle, -rear, 1.0f, -pi * 0.5f, 0.0f); }
    else if (angle < -front) { x = -1.0f; y = Interpolate(angle, -pi * 0.5f, 0.0f, -front, -1.0f); }
    else if (angle < front) { x = Interpolate(angle, -front, -1.0f, front, 1.0f); y = -1.0f; }
    else if (angle < pi * 0.5f) { x = 1.0f; y = Interpolate(angle, front, -1.0f, pi * 0.5f, 0.0f); }
    else if (angle < rear) { x = 1.0f; y = Interpolate(angle, pi * 0.5f, 0.0f, rear, 1.0f); }
    else { x = Interpolate(angle, rear, 1.0f, pi, 0.0f); y = 1.0f; }
    const float center = (cosf(front) + cosf(rear)) * 0.5f; const float middle = center / (center - cosf(rear));
    x *= panRange; y *= panRange; const float rest = 1.0f - ratio; *pan = ratio * x + rest * 0.0f; *surroundPan = ratio * y + rest * middle + 1.0f + initialPan;
}
} }
