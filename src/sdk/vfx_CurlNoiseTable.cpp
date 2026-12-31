// nn::vfx: noise between the points of the curl noise grid. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
// 0x11990a0 _ZNK2nn3vfx6detail14CurlNoiseTable9CalculateEPNS_4util12Vector3fTypeEfff
void CurlNoiseTable::Calculate(util::Vector3fType* out, float x, float y, float z) const {
    const int ix = static_cast<int>(x), iy = static_cast<int>(y), iz = static_cast<int>(z);
    const float fx = x - static_cast<float>(ix), fy = y - static_cast<float>(iy), fz = z - static_cast<float>(iz);
    util::Vector3fType v000, v100, v010, v110, v001, v101, v011, v111;
    Get(&v000, ix, iy, iz); Get(&v100, ix + 1, iy, iz); Get(&v010, ix, iy + 1, iz); Get(&v110, ix + 1, iy + 1, iz);
    Get(&v001, ix, iy, iz + 1); Get(&v101, ix + 1, iy, iz + 1); Get(&v011, ix, iy + 1, iz + 1); Get(&v111, ix + 1, iy + 1, iz + 1);
#define LERP(a, b, t) vfmaq_n_f32(a, vsubq_f32(b, a), t)
    const float32x4_t a = LERP(v000.v, v100.v, fx), b = LERP(v010.v, v110.v, fx), near = LERP(a, b, fy), c = LERP(v001.v, v101.v, fx), d = LERP(v011.v, v111.v, fx), far = LERP(c, d, fy);
    out->v = LERP(near, far, fz);
#undef LERP
}

// 0x1194180 _ZN2nn3vfx6detail16RotateAroundAxisEPNS_4util12Vector3fTypeERKS3_S6_f
void RotateAroundAxis(util::Vector3fType* out, const util::Vector3fType& a, const util::Vector3fType& axis, float angle) {
    const float x = util::VectorGetX(axis), y = util::VectorGetY(axis), z = util::VectorGetZ(axis);
    const float c = util::CosEst(angle), s = util::SinEst(angle), t = 1.0f - c;
    util::Matrix4x3fType m;
    util::VectorSet(reinterpret_cast<util::Vector3fType*>(&m.v[0]), c + x * x * t, x * y * t - z * s, z * x * t + y * s);
    util::VectorSet(reinterpret_cast<util::Vector3fType*>(&m.v[1]), x * y * t + z * s, c + y * y * t, y * z * t - x * s);
    util::VectorSet(reinterpret_cast<util::Vector3fType*>(&m.v[2]), z * x * t - y * s, y * z * t + x * s, c + z * z * t);
    m.v[3] = vdupq_n_f32(0.0f);
    util::VectorTransform(out, a, m);
}
} } }
