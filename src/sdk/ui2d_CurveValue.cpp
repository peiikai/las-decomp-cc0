// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the value of a curve at one frame. The names are guesses.
#include <math.h>
#include "sdk/base.h"
namespace nn { namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }
namespace util { extern const float FloatPi; inline float Clamp(float x, float low, float high) { x = __builtin_fmaxf(x, low); return x > high ? high : x; } } }
namespace nn { namespace ui2d {
struct CurveKeyHermite { float frame, value, slope; };
inline bool IsNear(float a, float b) { const float rest = a - b; return -0.001f < rest && rest < 0.001f; }
inline float Interpolate(const CurveKeyHermite* k0, const CurveKeyHermite* k1, float frame) {
    const float t1 = frame - k0->frame, t2 = 1.0f / (k1->frame - k0->frame), v0 = k0->value, v1 = k1->value, s0 = k0->slope, s1 = k1->slope;
    const float t1p2t2 = t1 * t1 * t2, t1p2t2p2 = t1p2t2 * t2, t1p3t2p2 = t1 * t1p2t2p2, t1p3t2p3 = t1p3t2p2 * t2;
    return v0 * (2.0f * t1p3t2p3 - 3.0f * t1p2t2p2 + 1.0f) + v1 * (-2.0f * t1p3t2p3 + 3.0f * t1p2t2p2) + s0 * (t1p3t2p2 - 2.0f * t1p2t2 + t1) + s1 * (t1p3t2p2 - t1p2t2);
}
// 0x1174210 _ZN2nn4ui2d15GetHermiteValueEPKNS0_15CurveKeyHermiteEif
float GetHermiteValue(const CurveKeyHermite* keys, int count, float frame) {
    if (count == 1 || frame <= keys[0].frame) { return keys[0].value; }
    if (keys[count - 1].frame <= frame) { return keys[count - 1].value; }
    int left = 0, right = count - 1;
    while (left != right - 1 && left != right) { const int middle = (left + right) / 2; if (frame <= keys[middle].frame) { right = middle; } else { left = middle; } }
    const u32 first = left, second = right;
    if (IsNear(frame, keys[second].frame)) {
        if (second < static_cast<u32>(count - 1) && keys[second].frame == keys[second + 1].frame) { return keys[second + 1].value; }
        return keys[second].value;
    }
    return Interpolate(&keys[first], &keys[second], frame);
}
struct ResCurveSegment { u8 kind; u32 p4; float from, to, start, length; };        // 0, 8, 0xc, 0x10, 0x14
struct ResCurve { const ResCurveSegment* GetSegment(int i) const { return reinterpret_cast<const ResCurveSegment*>(reinterpret_cast<const u8*>(this) + offsets[i]); } u16 count; u32 offsets[1]; };
float GetEasedValue(int kind, float time, float length, float rate, float from, float to);
// 0x11743a0 _ZN2nn4ui2d13GetCurveValueEPKNS0_8ResCurveEff
float GetCurveValue(const ResCurve* curve, float time, float value) {
    for (int i = 0; i < curve->count; ++i) {
        const ResCurveSegment* segment = curve->GetSegment(i);
        const float start = segment->start, length = segment->length;
        if (start <= time && time <= start + length) {
            const float t = time - start, rate = t / length; return GetEasedValue(segment->kind, util::Clamp(t, 0.0f, length), length, util::Clamp(rate, 0.0f, 1.0f), segment->from, segment->to);
        }
    }
    return value;
}
const float Back = 1.70158f, BackBoth = 1.70158f * 1.525f;
// OPEN 0x1174420 _ZN2nn4ui2d13GetEasedValueEifffff: 11 words, two float registers of kind 15 are swapped
float GetEasedValue(int kind, float t, float d, float r, float b, float to) {
    const float c = to - b;
    switch (static_cast<u8>(kind)) {
    case 0: return c * r + b;
    case 1: return b - c * cosf(util::FloatPi * 0.5f * r) + c;
    case 2: return c * sinf(util::FloatPi * 0.5f * r) + b;
    case 3: return b - c * 0.5f * (cosf(util::FloatPi * r) - 1.0f);
    case 4: return c * r * r * r + b;
    case 5: { const float u = r - 1.0f; return c * (u * u * u + 1.0f) + b; }
    case 6: t /= d * 0.5f; if (t < 1.0f) { return c * 0.5f * t * t * t + b; } t -= 2.0f; return c * 0.5f * (t * t * t + 2.0f) + b;
    case 7: t /= d; return c * (t * t * t * t * t) + b;
    case 8: t = t / d - 1.0f; return c * (t * t * t * t * t + 1.0f) + b;
    case 9: t /= d * 0.5f; if (t < 1.0f) { return c * 0.5f * t * t * t * t * t + b; } t -= 2.0f; return c * 0.5f * (t * t * t * t * t + 2.0f) + b;
    case 10: t /= d; return c * t * t * ((Back + 1.0f) * t - Back) + b;
    case 11: t = t / d - 1.0f; return c * (t * t * ((Back + 1.0f) * t + Back) + 1.0f) + b;
    case 12: t /= d * 0.5f; if (t < 1.0f) { return c * 0.5f * (t * t * ((BackBoth + 1.0f) * t - BackBoth)) + b; } t -= 2.0f; return c * 0.5f * (t * t * ((BackBoth + 1.0f) * t + BackBoth) + 2.0f) + b;
    case 13: {
        if (t == 0.0f) { return b; } t /= d; if (t == 1.0f) { return c + b; }
        const float p = d * 0.3f, s = p * 0.25f; t -= 1.0f; return b - static_cast<float>(c * pow(2.0, 10.0 * t) * sin((t * d - s) * (2.0 * util::FloatPi) / p));
    }
    case 14: {
        if (t == 0.0f) { return b; } t /= d; if (t == 1.0f) { return c + b; }
        const float p = d * 0.3f, s = p * 0.25f; return c * static_cast<float>(pow(2.0, -10.0 * t) * sin((t * d - s) * (2.0 * util::FloatPi) / p)) + b + c;
    }
    case 15: {
        if (t == 0.0f) { return b; } t = t / (d * 0.5f); if (t == 2.0f) { return c + b; }
        const float p = d * 0.3f * 1.5f, s = p * 0.25f; const float u = t - 1.0f;
        float c2; if (t < 1.0f) { c2 = c * static_cast<float>(pow(2.0, 10.0 * u)) * -0.5f; } else { c2 = c * static_cast<float>(pow(2.0, -10.0 * u)); b += c; c2 *= 0.5f; } return b + c2 * static_cast<float>(sin((u * d - s) * (2.0 * util::FloatPi) / p));
    }
    case 16: case 17: case 18: return 0.0f;
    default: nn::detail::UnexpectedDefaultImpl("", "", 0);
    }
}
} }  // namespace nn::ui2d
