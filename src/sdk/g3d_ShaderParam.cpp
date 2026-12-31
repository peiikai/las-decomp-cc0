// nn::g3d::ResShaderParam: turns the parameters of a material into the form the shader wants. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Matrix.h"
#include <string.h>
namespace nn {
namespace g3d {
namespace {
struct Srt2d { util::Float2 scale; float rotate; util::Float2 translate; };
struct TexSrt { enum Mode { Mode_Maya, Mode_3dsMax, Mode_Softimage }; u32 mode; util::Float2 scale; float rotate; util::Float2 translate; };      // 0, 4, 0xc, 0x10
struct TexSrtEx : TexSrt { const float (*effect)[4]; };                    // 0x18
struct SinCos { float cos, sin; };
inline SinCos GetSinCos(float radians) {
    const u32 angle = static_cast<u32>(static_cast<s64>(radians * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatPi)));
    const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24];
    const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; SinCos r;
    r.sin = sample->sin + sample->sinStep * rate; r.cos = sample->cos + sample->cosStep * rate; return r;
}
template <bool IsBNegative, bool IsDNegative> __attribute__((always_inline)) inline size_t StoreEx(float (*out)[4], const TexSrtEx* src, float a, float b, float c, float d, float e, float f) {
    if (const float (*m)[4] = src->effect) {
        out[0][0] = (IsBNegative ? a * m[0][0] - b * m[1][0] : a * m[0][0] + b * m[1][0]) + c * m[2][0]; out[1][0] = (IsDNegative ? -d : d) * m[0][0] + e * m[1][0] + f * m[2][0];
        out[0][1] = (IsBNegative ? a * m[0][1] - b * m[1][1] : a * m[0][1] + b * m[1][1]) + c * m[2][1]; out[1][1] = (IsDNegative ? -d : d) * m[0][1] + e * m[1][1] + f * m[2][1];
        out[0][2] = (IsBNegative ? a * m[0][2] - b * m[1][2] : a * m[0][2] + b * m[1][2]) + c * m[2][2]; out[1][2] = (IsDNegative ? -d : d) * m[0][2] + e * m[1][2] + f * m[2][2];
        out[0][3] = (IsBNegative ? a * m[0][3] - b * m[1][3] : a * m[0][3] + b * m[1][3]) + c * m[2][3]; out[1][3] = (IsDNegative ? -d : d) * m[0][3] + e * m[1][3] + f * m[2][3];
        *reinterpret_cast<util::Float4*>(out[2]) = *reinterpret_cast<const util::Float4*>(m[2]);
    } else {
        out[0][0] = a; out[1][0] = IsDNegative ? -d : d; out[0][1] = IsBNegative ? -b : b; out[1][1] = e; out[0][2] = c; out[1][2] = f; out[2][3] = 0.0f; out[2][2] = 1.0f; out[2][1] = 0.0f; out[2][0] = 0.0f; out[1][3] = 0.0f; out[0][3] = 0.0f;
    }
    return sizeof(float[3][4]);
}
}
// 0x112ad20 _ZN2nn3g3d18ConvertShaderParamEPKNS0_14ResShaderParamEPvPKv
void ConvertShaderParam(const ResShaderParam* param, void* dest, const void* source) {
    const int type = param->type;
    if (type < 16) { memcpy(dest, source, ((type & 3) + 1) * sizeof(float)); }
    else if (type <= ResShaderParam::Type_Float4x4) {
        const int count = ((type - 16) >> 2) + 2; const size_t size = ((type & 3) + 1) * sizeof(float); u8* out = static_cast<u8*>(dest); const u8* in = static_cast<const u8*>(source);
        for (int i = 0; i < count; ++i) { memcpy(out, in, size); out += sizeof(float[4]); in += size; }
    }
}
// 0x112adc0 _ZN2nn3g3d12ConvertSrt2DEPvPKvPKNS0_14ResShaderParamES3_
size_t ConvertSrt2D(void* dest, const void* source, const ResShaderParam*, const void*) {
    float* out = static_cast<float*>(dest); const Srt2d* src = static_cast<const Srt2d*>(source); const SinCos r = GetSinCos(src->rotate);
    out[0] = src->scale.x * r.cos; out[1] = src->scale.x * r.sin; out[2] = -src->scale.y * r.sin; out[3] = src->scale.y * r.cos; out[4] = src->translate.x; out[5] = src->translate.y; return sizeof(float[6]);
}
inline float32x4_t LoadLanes(const float* p) { float32x4_t v = vdupq_n_f32(0.0f); v = vld1q_lane_f32(p, v, 0); v = vld1q_lane_f32(p + 1, v, 1); return vld1q_lane_f32(p + 2, v, 2); }
inline float32x4_t LoadLanes2(const float* p) { float32x4_t v = vdupq_n_f32(0.0f); v = vsetq_lane_f32(p[0], v, 0); v = vsetq_lane_f32(p[1], v, 1); return vsetq_lane_f32(p[2], v, 2); }
struct Srt3d { util::Float3 scale, rotate, translate; };
// OPEN 0x112ae70 _ZN2nn3g3d12ConvertSrt3DEPvPKvPKNS0_14ResShaderParamES3_: the same instructions, loads and angles in another order
size_t ConvertSrt3D(void* dest, const void* source, const ResShaderParam*, const void*) {
    const Srt3d* src = static_cast<const Srt3d*>(source); util::Vector3fType scale, rotate, translate; scale.v = LoadLanes(&src->scale.x); rotate.v = LoadLanes(&src->rotate.x); translate.v = LoadLanes(&src->translate.x); util::Matrix4x3fType matrix; util::MatrixFromEuler(matrix.v, rotate.v); util::MatrixScaleBases(&matrix, matrix, scale); matrix.v[3] = translate.v; util::MatrixStore(static_cast<float*>(dest), matrix); return sizeof(float[3][4]);
}
// 0x112b410 _ZN2nn3g3d17ConvertTexSrtMayaEPvPKv
size_t ConvertTexSrtMaya(void* dest, const void* source) {
    float* out = static_cast<float*>(dest); const TexSrt* src = static_cast<const TexSrt*>(source); const SinCos r = GetSinCos(src->rotate);
    const float s = r.sin * 0.5f - 0.5f, c = r.cos * -0.5f; out[0] = src->scale.x * r.cos; out[1] = -src->scale.y * r.sin; out[2] = src->scale.x * r.sin; out[3] = src->scale.y * r.cos; out[4] = src->scale.x * (c - s - src->translate.x); out[5] = src->scale.y * (c + s + src->translate.y) + 1.0f; return sizeof(float[6]);
}
// 0x112b500 _ZN2nn3g3d19ConvertTexSrt3dsMaxEPvPKv
size_t ConvertTexSrt3dsMax(void* dest, const void* source) {
    float* out = static_cast<float*>(dest); const TexSrt* src = static_cast<const TexSrt*>(source); const SinCos r = GetSinCos(src->rotate);
    const float xc = src->scale.x * r.cos, xs = src->scale.x * r.sin, yc = src->scale.y * r.cos, ys = src->scale.y * r.sin;
    out[0] = xc; out[1] = -ys; out[2] = xs; out[3] = yc;
    out[4] = -xc * (src->translate.x + 0.5f) + xs * (src->translate.y - 0.5f) + 0.5f; out[5] = ys * (src->translate.x + 0.5f) + yc * (src->translate.y - 0.5f) + 0.5f; return sizeof(float[6]);
}
// 0x112b5e0 _ZN2nn3g3d22ConvertTexSrtSoftimageEPvPKv
size_t ConvertTexSrtSoftimage(void* dest, const void* source) {
    float* out = static_cast<float*>(dest); const TexSrt* src = static_cast<const TexSrt*>(source); const SinCos r = GetSinCos(src->rotate);
    const float xc = src->scale.x * r.cos, xs = src->scale.x * r.sin, yc = src->scale.y * r.cos, ys = src->scale.y * r.sin;
    out[0] = xc; out[1] = ys; out[2] = -xs; out[3] = yc;
    out[4] = xs - xc * src->translate.x - xs * src->translate.y; out[5] = -yc - ys * src->translate.x + yc * src->translate.y + 1.0f; return sizeof(float[6]);
}
// 0x112b6b0 _ZN2nn3g3d19ConvertTexSrtExMayaEPvPKv
size_t ConvertTexSrtExMaya(void* dest, const void* source) {
    const TexSrtEx* src = static_cast<const TexSrtEx*>(source); const SinCos r = GetSinCos(src->rotate); const float sx = src->scale.x, sy = src->scale.y;
    const float xc = sx * r.cos, xs = sx * r.sin, yc = sy * r.cos, ys = sy * r.sin;
    return StoreEx<false, true>(static_cast<float (*)[4]>(dest), src, xc, xs, (xc + xs - sx) * -0.5f - sx * src->translate.x, ys, yc, (yc - ys + sy) * -0.5f + sy * src->translate.y + 1.0f);
}
// 0x112b8d0 _ZN2nn3g3d21ConvertTexSrtEx3dsMaxEPvPKv
size_t ConvertTexSrtEx3dsMax(void* dest, const void* source) {
    const TexSrtEx* src = static_cast<const TexSrtEx*>(source); const SinCos r = GetSinCos(src->rotate); const float sx = src->scale.x, sy = src->scale.y;
    const float x = src->translate.x, y = src->translate.y, xc = sx * r.cos, xs = sx * r.sin, yc = sy * r.cos, ys = sy * r.sin; return StoreEx<false, true>(static_cast<float (*)[4]>(dest), src, xc, xs, -xc * (x + 0.5f) + xs * (y - 0.5f) + 0.5f, ys, yc, ys * (x + 0.5f) + yc * (y - 0.5f) + 0.5f);
}
// 0x112baf0 _ZN2nn3g3d24ConvertTexSrtExSoftimageEPvPKv
size_t ConvertTexSrtExSoftimage(void* dest, const void* source) {
    const TexSrtEx* src = static_cast<const TexSrtEx*>(source); const SinCos r = GetSinCos(src->rotate); const float sx = src->scale.x, sy = src->scale.y;
    const float xc = sx * r.cos, xs = sx * r.sin, yc = sy * r.cos, ys = sy * r.sin, tx = src->translate.x, ty = src->translate.y;
    return StoreEx<true, false>(static_cast<float (*)[4]>(dest), src, xc, xs, xs - xc * tx - xs * ty, ys, yc, -yc - ys * tx + yc * ty + 1.0f);
}
typedef size_t (*TexSrtCallback)(void* dest, const void* source);
static const TexSrtCallback s_TexSrt[] = { ConvertTexSrtMaya, ConvertTexSrt3dsMax, ConvertTexSrtSoftimage }; static const TexSrtCallback s_TexSrtEx[] = { ConvertTexSrtExMaya, ConvertTexSrtEx3dsMax, ConvertTexSrtExSoftimage };
// 0x112b0d0 _ZN2nn3g3d13ConvertTexSrtEPvPKvPKNS0_14ResShaderParamES3_
size_t ConvertTexSrt(void* dest, const void* source, const ResShaderParam*, const void*) { return s_TexSrt[static_cast<const TexSrt*>(source)->mode](dest, source); }
// 0x112b0f0 _ZN2nn3g3d15ConvertTexSrtExEPvPKvPKNS0_14ResShaderParamES3_
size_t ConvertTexSrtEx(void* dest, const void* source, const ResShaderParam*, const void*) { return s_TexSrtEx[static_cast<const TexSrt*>(source)->mode](dest, source); }
}  // namespace g3d
}  // namespace nn
