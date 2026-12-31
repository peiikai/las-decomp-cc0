// nn::g3d::ResAnimCurve: the curves of all animations. Names of the pieces are guesses; the three tables prove which function serves which kind of key.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
#include <math.h>
namespace nn {
namespace g3d {
namespace {
template <typename T> struct Quantized { static T Quantize(float frame) { return static_cast<T>(frame); } static float Dequantize(T frame) { return static_cast<float>(frame); } };
template <> struct Quantized<s16> { static s16 Quantize(float frame) { return static_cast<s16>(floorf(frame * 32.0f)); } static float Dequantize(s16 frame) { return static_cast<float>(frame) * (1.0f / 32.0f); } };
}
template <typename T> void ResAnimCurve::FindFrame(AnimFrameCache* cache, float frame) const {
    const T* array = static_cast<const T*>(frames); T quantized = Quantized<T>::Quantize(frame);
    if (array[keyCount - 1] <= quantized) {
        cache->keyIndex = static_cast<u16>(keyCount - 1); cache->start = Quantized<T>::Dequantize(array[cache->keyIndex]); cache->end = cache->start + 1.0f; return;
    }
    int index = cache->keyIndex;
    if (quantized < array[index]) { do { --index; } while (quantized < array[index]); }
    else { while (array[index + 1] <= quantized) { ++index; } }
    cache->keyIndex = index; cache->start = Quantized<T>::Dequantize(array[index]); cache->end = Quantized<T>::Dequantize(array[index + 1]);
}
inline void ResAnimCurve::UpdateFrameCache(AnimFrameCache* cache, float frame) const {
    if (!(frame < cache->start || cache->end <= frame)) { return; }
    float rcp = 1.0f / (endFrame - startFrame); float position = (frame - startFrame) * rcp * keyCount; cache->keyIndex = static_cast<int>(position);
    if (keyCount <= static_cast<u32>(cache->keyIndex)) { cache->keyIndex = keyCount - 1; }
    (this->*s_FindFrame[flag & FrameType_Mask])(cache, frame);
}
template <typename T> float ResAnimCurve::EvalCubic(float frame, AnimFrameCache* cache) const {
    UpdateFrameCache(cache, frame); float t = GetRatio(frame, cache); const T* key = static_cast<const T*>(keys) + cache->keyIndex * 4;
    float c0 = key[0], c1 = key[1], c2 = key[2], c3 = key[3]; float h = t * (c2 + t * c3); h = t * h; float low = t * c1; return c0 + low + h;
}
template <typename T> float ResAnimCurve::EvalLinear(float frame, AnimFrameCache* cache) const {
    UpdateFrameCache(cache, frame); float t = GetRatio(frame, cache); const T* key = static_cast<const T*>(keys) + cache->keyIndex * 2;
    return key[0] + t * key[1];
}
template <typename T> float ResAnimCurve::EvalBakedFloat(float frame, AnimFrameCache*) const {
    int start = static_cast<int>(startFrame); int whole = static_cast<int>(frame); int index = whole - start; float t = frame - static_cast<float>(whole); const T* key = static_cast<const T*>(keys);
    return key[index + 1] * t + key[index] * (1.0f - t);
}
template <typename T> int ResAnimCurve::EvalStepInt(float frame, AnimFrameCache* cache) const { UpdateFrameCache(cache, frame); return static_cast<const T*>(keys)[cache->keyIndex]; }
template <typename T> int ResAnimCurve::EvalBakedInt(float frame, AnimFrameCache*) const { int start = static_cast<int>(startFrame), index = static_cast<int>(frame) - start; return static_cast<const T*>(keys)[index]; }
int ResAnimCurve::EvalStepBool(float frame, AnimFrameCache* cache) const { UpdateFrameCache(cache, frame); const u32* key = static_cast<const u32*>(keys); int index = cache->keyIndex; return (key[index >> 5] >> (index & 31)) & 1; }
int ResAnimCurve::EvalBakedBool(float frame, AnimFrameCache*) const { int start = static_cast<int>(startFrame); int index = static_cast<int>(frame) - start; return (static_cast<const u32*>(keys)[index >> 5] >> (index & 31)) & 1; }
template <> inline float ResAnimCurve::GetDelta<float>() const { return delta; }
template <> inline int ResAnimCurve::GetDelta<int>() const { return deltaInt; }
template <> inline float ResAnimCurve::GetOffset<float>() const { return offset; }
template <> inline int ResAnimCurve::GetOffset<int>() const { return offsetInt; }
template <typename Offset> inline Offset ResAnimCurve::WrapFrame(float* wrapped) const {
    float frame = *wrapped; Offset base = GetOffset<Offset>();
    float start = startFrame, end = endFrame; if (start <= frame && frame <= end) { return base; }
    float outside = start - frame; int isAfter; u32 mode;
    if (outside > 0.0f) { mode = (flag & 0x300) >> 8; if (mode == WrapMode_Clamp) { *wrapped = start; return base; } isAfter = 0; }
    else { outside = frame - end; mode = (flag & 0x3000) >> 12; if (mode == WrapMode_Clamp) { *wrapped = end; return base; } isAfter = 1; }
    float duration = end - start; int count = static_cast<int>(outside / duration); float rest = outside - duration * static_cast<float>(count); int side = 1;
    switch (mode) { case WrapMode_RelativeRepeat: { Offset turns = static_cast<Offset>(count + 1), d = GetDelta<Offset>() * turns; base += isAfter == 1 ? d : -d; break; } case WrapMode_Mirror: side = count & 1; break; default: break; }
    float back = end - rest, ahead = start + rest; *wrapped = side == isAfter ? ahead : back; return base;
}
// 0x112d050 _ZNK2nn3g3d12ResAnimCurve9EvalFloatEfPNS0_14AnimFrameCacheE
float ResAnimCurve::EvalFloat(float frame, AnimFrameCache* cache) const {
    float base = WrapFrame<float>(&frame);
    return base + (this->*s_EvalFloat[(flag & CurveType_Mask) >> CurveType_Shift][(flag & KeyType_Mask) >> KeyType_Shift])(frame, cache) * scale;
}
// 0x112d180 _ZNK2nn3g3d12ResAnimCurve7EvalIntEfPNS0_14AnimFrameCacheE
int ResAnimCurve::EvalInt(float frame, AnimFrameCache* cache) const {
    int base = WrapFrame<int>(&frame);
    return base + (this->*s_EvalInt[static_cast<u32>((flag & CurveType_Mask) - CurveType_IntBase) >> CurveType_Shift][(flag & KeyType_Mask) >> KeyType_Shift])(frame, cache);
}
// 0x112c340 _ZNK2nn3g3d12ResAnimCurve9FindFrameIfEEvPNS0_14AnimFrameCacheEf
// 0x112c3f0 _ZNK2nn3g3d12ResAnimCurve9FindFrameIsEEvPNS0_14AnimFrameCacheEf
// 0x112c4f0 _ZNK2nn3g3d12ResAnimCurve9FindFrameIhEEvPNS0_14AnimFrameCacheEf
const ResAnimCurve::FindFrameImpl ResAnimCurve::s_FindFrame[] = { &ResAnimCurve::FindFrame<float>, &ResAnimCurve::FindFrame<s16>, &ResAnimCurve::FindFrame<u8> };
// 0x112c5b0 _ZNK2nn3g3d12ResAnimCurve9EvalCubicIfEEffPNS0_14AnimFrameCacheE
// 0x112c6c0 _ZNK2nn3g3d12ResAnimCurve9EvalCubicIsEEffPNS0_14AnimFrameCacheE
// OPEN 0x112c7f0 _ZNK2nn3g3d12ResAnimCurve9EvalCubicIaEEffPNS0_14AnimFrameCacheE: 2 words, the register of the third product
// 0x112c910 _ZNK2nn3g3d12ResAnimCurve10EvalLinearIfEEffPNS0_14AnimFrameCacheE
// 0x112ca00 _ZNK2nn3g3d12ResAnimCurve10EvalLinearIsEEffPNS0_14AnimFrameCacheE
// 0x112cb10 _ZNK2nn3g3d12ResAnimCurve10EvalLinearIaEEffPNS0_14AnimFrameCacheE
// 0x112cc10 _ZNK2nn3g3d12ResAnimCurve14EvalBakedFloatIfEEffPNS0_14AnimFrameCacheE
// 0x112cc50 _ZNK2nn3g3d12ResAnimCurve14EvalBakedFloatIsEEffPNS0_14AnimFrameCacheE
// 0x112cca0 _ZNK2nn3g3d12ResAnimCurve14EvalBakedFloatIaEEffPNS0_14AnimFrameCacheE
const ResAnimCurve::EvalFloatImpl ResAnimCurve::s_EvalFloat[][3] = { { &ResAnimCurve::EvalCubic<float>, &ResAnimCurve::EvalCubic<s16>, &ResAnimCurve::EvalCubic<s8> }, { &ResAnimCurve::EvalLinear<float>, &ResAnimCurve::EvalLinear<s16>, &ResAnimCurve::EvalLinear<s8> }, { &ResAnimCurve::EvalBakedFloat<float>, &ResAnimCurve::EvalBakedFloat<s16>, &ResAnimCurve::EvalBakedFloat<s8> } };
// 0x112ccf0 _ZNK2nn3g3d12ResAnimCurve11EvalStepIntIiEEifPNS0_14AnimFrameCacheE
// 0x112cda0 _ZNK2nn3g3d12ResAnimCurve11EvalStepIntIsEEifPNS0_14AnimFrameCacheE
// 0x112ce50 _ZNK2nn3g3d12ResAnimCurve11EvalStepIntIaEEifPNS0_14AnimFrameCacheE
// 0x112cf00 _ZNK2nn3g3d12ResAnimCurve12EvalBakedIntIiEEifPNS0_14AnimFrameCacheE
// 0x112cf20 _ZNK2nn3g3d12ResAnimCurve12EvalBakedIntIsEEifPNS0_14AnimFrameCacheE
// 0x112cf40 _ZNK2nn3g3d12ResAnimCurve12EvalBakedIntIaEEifPNS0_14AnimFrameCacheE
// 0x112cf60 _ZNK2nn3g3d12ResAnimCurve12EvalStepBoolEfPNS0_14AnimFrameCacheE
// 0x112d020 _ZNK2nn3g3d12ResAnimCurve13EvalBakedBoolEfPNS0_14AnimFrameCacheE
const ResAnimCurve::EvalIntImpl ResAnimCurve::s_EvalInt[][3] = { { &ResAnimCurve::EvalStepInt<int>, &ResAnimCurve::EvalStepInt<s16>, &ResAnimCurve::EvalStepInt<s8> }, { &ResAnimCurve::EvalBakedInt<int>, &ResAnimCurve::EvalBakedInt<s16>, &ResAnimCurve::EvalBakedInt<s8> }, { &ResAnimCurve::EvalStepBool, &ResAnimCurve::EvalStepBool, &ResAnimCurve::EvalStepBool }, { &ResAnimCurve::EvalBakedBool, &ResAnimCurve::EvalBakedBool, &ResAnimCurve::EvalBakedBool } };
}  // namespace g3d
}  // namespace nn
