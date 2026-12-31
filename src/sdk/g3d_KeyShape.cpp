// nn::g3d: adds a key shape, times its weight, to the vertices of a shape. All names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <arm_neon.h>
#include <string.h>
#include "sdk/base.h"
namespace nn {
namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }
#define NN_UNEXPECTED_DEFAULT ::nn::detail::UnexpectedDefaultImpl("", "", 0)
namespace g3d {
typedef void (*AddKeyShapeFunction)(void* dest, ptrdiff_t destOffset, ptrdiff_t destStride, const void* source, ptrdiff_t sourceOffset, ptrdiff_t sourceStride, float weight, int elementCount, u32 vertexCount);
struct Half { u16 bits; };
// 0x1130360 _ZN2nn3g3d15GetElementCountEi
int GetElementCount(int format) {
    switch (format) {
    case 0x201: case 0x202: case 0x203: case 0xa01: case 0xa05: case 0x1405: return 1;
    case 0x901: case 0x902: case 0x903: case 0x1201: case 0x1202: case 0x1205: case 0x1705: return 2;
    case 0xe02: case 0x1805: return 3;
    case 0xb01: case 0xb02: case 0xb03: case 0x1501: case 0x1505: case 0x1905: return 4;
    default: NN_UNEXPECTED_DEFAULT;
    }
}
inline float ToFloat(const Half& h) {
    const int v = static_cast<s16>(h.bits); const u32 sign = v << 16 & 0x80000000, e = v & 0x7c00; u32 r;
    const u32 m = (v & 0x3ff) << 13; if (e == 0) { r = sign; } else if (e == 0x7c00) { r = sign | m | 0x7f800000; } else { r = (e << 13) + 0x38000000 | (m | sign); }
    float f; memcpy(&f, &r, sizeof(f)); return f;
}
inline Half ToHalf(float f) {
    u32 v; memcpy(&v, &f, sizeof(v)); const u32 high = v >> 16, sign = high & 0x8000, e = v & 0x7f800000; u32 r;
    if (e == 0x7f800000) { const u32 m = v & 0x7fffff; if (m != 0) { r = m > 0x3fffff ? high | 0x7fff : sign | 0x7dff; } else { r = sign | 0x7c00; } }
    else if (e > 0x47000000) { r = sign | 0x7c00; } else if (e <= 0x38000000) { r = sign; } else { const u32 x = (e >> 13) + 0x4000 & 0x7c00; r = (v >> 13 & 0x3ff) | sign | x; }
    Half h = { static_cast<u16>(r) }; return h;
}
inline void Add(Half* d, const Half* s, float w) { *d = ToHalf(ToFloat(*s) * w + ToFloat(*d)); }
template <typename T> inline void Add(T* d, const T* s, float w) { *d += static_cast<T>(static_cast<int>(static_cast<float>(*s) * w)); }
inline void Add(float* d, const float* s, float w) { *d += *s * w; }
template <typename T> void AddKeyShape(void* dest, ptrdiff_t destOffset, ptrdiff_t destStride, const void* source, ptrdiff_t sourceOffset, ptrdiff_t sourceStride, float weight, int elementCount, u32 vertexCount) {
    u8* d = static_cast<u8*>(dest) + destOffset; const u8* s = static_cast<const u8*>(source) + sourceOffset; for (u32 i = 0; i < vertexCount; ++i, d += destStride, s += sourceStride) { T* out = reinterpret_cast<T*>(d); const T* in = reinterpret_cast<const T*>(s); for (int k = 0; k < elementCount; ++k) { Add(out++, in++, weight); } }
}
template <> inline void AddKeyShape<util::Float3>(void* dest, ptrdiff_t destOffset, ptrdiff_t destStride, const void* source, ptrdiff_t sourceOffset, ptrdiff_t sourceStride, float weight, int, u32 vertexCount) {
    const u8* s = static_cast<const u8*>(source) + sourceOffset; u8* d = static_cast<u8*>(dest) + destOffset;
    for (u32 i = 0; i < vertexCount; ++i, d += destStride, s += sourceStride) {
        util::Float3* out = reinterpret_cast<util::Float3*>(d); const util::Float3* in = reinterpret_cast<const util::Float3*>(s);
        const float x = out->x, y = out->y, z = out->z; const float a = in->x, b = in->y, c = in->z; out->x = x + a * weight; out->y = y + b * weight; out->z = z + c * weight;
    }
}
template <> inline void AddKeyShape<util::Float4>(void* dest, ptrdiff_t destOffset, ptrdiff_t destStride, const void* source, ptrdiff_t sourceOffset, ptrdiff_t sourceStride, float weight, int, u32 vertexCount) {
    const u8* s = static_cast<const u8*>(source) + sourceOffset; u8* d = static_cast<u8*>(dest) + destOffset;
    for (u32 i = 0; i < vertexCount; ++i, d += destStride, s += sourceStride) {
        util::Float4* out = reinterpret_cast<util::Float4*>(d); const util::Float4* in = reinterpret_cast<const util::Float4*>(s);
        const float x = out->x, y = out->y, z = out->z, w = out->w; const float a = in->x, b = in->y, c = in->z, e = in->w; out->x = x + a * weight; out->y = y + b * weight; out->z = z + c * weight; out->w = w + e * weight;
    }
}
namespace {
struct Snorm10 { s32 x : 10, y : 10, z : 10, w : 2; };
inline float Decode10(int v) { const float f = static_cast<float>(v) / 511.0f; return f + 1.0f >= 0.0f ? f : -1.0f; }
inline int Encode10(float f) { f = -1.0f - f >= 0.0f ? -1.0f : f; return static_cast<int>(1.0f - f >= 0.0f ? f * 511.0f : 511.0f); }
// 0x1130d00 _ZN2nn3g3d12_GLOBAL__N_118AddKeyShapeSnorm10EPvllPKvllfij
void AddKeyShapeSnorm10(void* dest, ptrdiff_t destOffset, ptrdiff_t destStride, const void* source, ptrdiff_t sourceOffset, ptrdiff_t sourceStride, float weight, int, u32 vertexCount) {
    u8* d = static_cast<u8*>(dest) + destOffset; const u8* s = static_cast<const u8*>(source) + sourceOffset;
    for (u32 i = 0; i < vertexCount; ++i, d += destStride, s += sourceStride) {
        Snorm10* out = reinterpret_cast<Snorm10*>(d); const Snorm10* in = reinterpret_cast<const Snorm10*>(s);
        const float x0 = Decode10(out->x), y0 = Decode10(out->y), z0 = Decode10(out->z), x1 = Decode10(in->x), y1 = Decode10(in->y), z1 = Decode10(in->z);
        const float x = x0 + x1 * weight, y = y0 + y1 * weight, z = z0 + z1 * weight;
        *reinterpret_cast<u32*>(out) = (Encode10(x) & 0x3ff) | (Encode10(y) & 0x3ff) << 10 | (Encode10(z) & 0x3ff) << 20 | 1u << 30;
    }
}
}
// 0x11306c0 _ZN2nn3g3d13BlendKeyShapeEPvllPKvllifj
void BlendKeyShape(void* dest, ptrdiff_t destOffset, ptrdiff_t destStride, const void* source, ptrdiff_t sourceOffset, ptrdiff_t sourceStride, int format, float weight, u32 vertexCount) {
    const int elementCount = GetElementCount(format); AddKeyShapeFunction function;
    switch (format) {
    case 0x201: case 0x203: case 0x901: case 0x903: case 0xb01: case 0xb03: function = AddKeyShape<u8>; break;
    case 0x202: case 0x902: case 0xb02: function = AddKeyShape<s8>; break;
    case 0xa01: case 0x1201: case 0x1501: function = AddKeyShape<u16>; break;
    case 0x1202: function = AddKeyShape<s16>; break;
    case 0xa05: case 0x1205: case 0x1505: function = AddKeyShape<Half>; break;
    case 0x1405: case 0x1705: function = AddKeyShape<float>; break;
    case 0x1805: function = AddKeyShape<util::Float3>; break;
    case 0x1905: function = AddKeyShape<util::Float4>; break;
    case 0xe02: function = AddKeyShapeSnorm10; break;
    default: NN_UNEXPECTED_DEFAULT;
    }
    function(dest, destOffset, destStride, source, sourceOffset, sourceStride, weight, elementCount, vertexCount);
}
// 0x11308e0 _ZN2nn3g3d11AddKeyShapeIhEEvPvllPKvllfij
// 0x11309a0 _ZN2nn3g3d11AddKeyShapeIaEEvPvllPKvllfij
// 0x1130a60 _ZN2nn3g3d11AddKeyShapeItEEvPvllPKvllfij
// 0x1130b30 _ZN2nn3g3d11AddKeyShapeIsEEvPvllPKvllfij
// OPEN 0x1130490 _ZN2nn3g3d11AddKeyShapeINS0_4HalfEEEvPvllPKvllfij: 6 words, one instruction is placed two words too early, twice
// 0x1130c10 _ZN2nn3g3d11AddKeyShapeIfEEvPvllPKvllfij
// 0x1130600 _ZN2nn3g3d11AddKeyShapeINS_4util6Float3EEEvPvllPKvllfij
// 0x1130660 _ZN2nn3g3d11AddKeyShapeINS_4util6Float4EEEvPvllPKvllfij
} }
