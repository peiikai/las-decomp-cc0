// nn::g3d: bones that turn to the viewer. The file and the names are guesses. Four of the functions stand in src/families/actor/billboards.cpp.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Matrix.h"
namespace nn { namespace g3d {
namespace {
typedef void (*BillboardFunction)(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone);
void CalculateBillboardWorldImpl(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone); void CalculateBillboardYAxisImpl(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone);      // 0x113aeb0, 0x113b060
inline void SetUpAxis(util::Matrix4x3fType* out, util::Vector3fType up) {
    up.v = vcombine_f32(vget_low_f32(up.v), vdup_n_f32(0.0f)); if (!(util::VectorNormalize(&up.v, up.v) > 0.0f)) { up.v = float32x4_t{ 0.0f, 1.0f, 0.0f, 0.0f }; }
    out->v[0] = float32x4_t{ up.v[1], -up.v[0], 0.0f, 0.0f }; out->v[1] = vcombine_f32(vget_low_f32(up.v), vdup_n_f32(0.0f)); out->v[2] = float32x4_t{ 0.0f, 0.0f, 1.0f, 0.0f }; out->v[3] = vcombine_f32(vget_low_f32(out->v[3]), vset_lane_f32(0.0f, vget_high_f32(out->v[3]), 1));
}
// 0x113b4f0 _ZN2nn3g3d12_GLOBAL__N_120CalculateScreenWorldEPNS_4util14Matrix4x3fTypeERKS3_S6_S6_
void CalculateScreenWorld(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType&) { util::Vector3fType up; up.v = util::TransformNormal(world.v[1], view); SetUpAxis(out, up); }
// 0x113b5b0 _ZN2nn3g3d12_GLOBAL__N_118CalculateWorldViewEPNS_4util14Matrix4x3fTypeERKS3_S6_S6_
void CalculateWorldView(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone) { CalculateBillboardWorldImpl(out, view, world, bone); }
// 0x113b5c0 _ZN2nn3g3d12_GLOBAL__N_119CalculateScreenViewEPNS_4util14Matrix4x3fTypeERKS3_S6_S6_
void CalculateScreenView(util::Matrix4x3fType* out, const util::Matrix4x3fType&, const util::Matrix4x3fType&, const util::Matrix4x3fType& bone) { util::Vector3fType up = { bone.v[1] }; SetUpAxis(out, up); }
void CalculateWorldViewpoint(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone); void CalculateYAxis(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone);     // 0x113b240, 0x113b660
// 0x113b7c0 _ZN2nn3g3d12_GLOBAL__N_123CalculateYAxisViewpointEPNS_4util14Matrix4x3fTypeERKS3_S6_S6_
void CalculateYAxisViewpoint(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone) { CalculateBillboardYAxisImpl(out, view, world, bone); }
const BillboardFunction s_BillboardFunctions[] = { CalculateScreenWorld, CalculateWorldView, CalculateScreenView, CalculateWorldViewpoint, CalculateYAxis, CalculateYAxisViewpoint };      // 0x1c5e238
}
// 0x113b420 _ZN2nn3g3d18CalculateBillboardEjPNS_4util14Matrix4x3fTypeERKS2_S5_S5_
void CalculateBillboard(u32 kind, util::Matrix4x3fType* out, const util::Matrix4x3fType& view, const util::Matrix4x3fType& world, const util::Matrix4x3fType& bone) {
    const float32x4_t x = util::VectorLength(world.v[0]), y = util::VectorLength(world.v[1]), z = util::VectorLength(world.v[2]); s_BillboardFunctions[(kind - 0x20000) >> 16](out, view, world, bone);
    out->v[0] = vmulq_laneq_f32(out->v[0], x, 0); out->v[1] = vmulq_laneq_f32(out->v[1], y, 0); out->v[2] = vmulq_laneq_f32(out->v[2], z, 0);
}
} }
