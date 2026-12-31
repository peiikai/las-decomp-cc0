// nn::g3d: spheres, boxes and view volumes. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Bounding.h"
namespace nn {
namespace g3d {
// 0x112f470 _ZN2nn3g3d6Sphere9TransformERKS1_RKNS_4util14Matrix4x3fTypeE
void Sphere::Transform(const Sphere& sphere, const util::Matrix4x3fType& matrix) { TransformInline(sphere, matrix); }
// 0x112f500 _ZN2nn3g3d6Sphere5MergeERKS1_S3_
void Sphere::Merge(const Sphere& a, const Sphere& b) { MergeInline(a, b); }
// 0x112f600 _ZN2nn3g3d4Aabb5MergeERKS1_S3_
void Aabb::Merge(const Aabb& a, const Aabb& b) {
    Set(&min, Min(util::VectorGetX(a.min), util::VectorGetX(b.min)), Min(util::VectorGetY(a.min), util::VectorGetY(b.min)), Min(util::VectorGetZ(a.min), util::VectorGetZ(b.min)));
    Set(&max, Max(util::VectorGetX(a.max), util::VectorGetX(b.max)), Max(util::VectorGetY(a.max), util::VectorGetY(b.max)), Max(util::VectorGetZ(a.max), util::VectorGetZ(b.max)));
}
namespace {
inline float Tan(float radians) {
    const u32 angle = static_cast<u32>(static_cast<s64>(radians * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatPi)));
    const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24];
    const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f;
    const float sin = sample->sin + sample->sinStep * rate, cos = sample->cos + sample->cosStep * rate; return sin / cos;
}
}
// 0x112f690 _ZN2nn3g3d10ViewVolume14SetPerspectiveEffffRKNS_4util14Matrix4x3fTypeE
void ViewVolume::SetPerspective(float fovy, float aspect, float nearZ, float farZ, const util::Matrix4x3fType& cameraToWorld) {
    const float top = nearZ * Tan(fovy * 0.5f), right = top * aspect; SetFrustum(top, -top, -right, right, nearZ, farZ, cameraToWorld);
}
namespace {
inline util::Vector3fType Subtract(const util::Vector3fType& a, const util::Vector3fType& b) { util::Vector3fType r; r.v = vsubq_f32(a.v, b.v); return r; }
inline util::Vector3fType Cross(const util::Vector3fType& a, const util::Vector3fType& b) {
    util::Vector3fType r; r.v = vfmsq_f32(vmulq_f32(util::PermuteYZXW(a.v), util::PermuteZXYW(b.v)), util::PermuteZXYW(a.v), util::PermuteYZXW(b.v)); return r;
}
inline void Normalize(util::Vector3fType* out, const util::Vector3fType& a) {
    const float32x4_t s = vmulq_f32(a.v, a.v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum);
    const float32x4_t length = vcombine_f32(sum, sum); float32x4_t e = vrsqrteq_f32(length);
    e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length))); e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(length, e)));
    out->v = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(vmulq_f32(a.v, e)), vmvnq_u32(vceqzq_f32(length))));
}
inline void SetPlane(Plane* plane, const util::Vector3fType& point, const util::Vector3fType& a, const util::Vector3fType& b) {
    Normalize(&plane->normal, Cross(Subtract(a, point), Subtract(b, point))); plane->distance = -util::VectorDot(point, plane->normal);
}
enum Corner { Corner_LeftTopNear, Corner_RightTopNear, Corner_RightBottomNear, Corner_LeftBottomNear, Corner_LeftTopFar, Corner_RightTopFar, Corner_RightBottomFar, Corner_LeftBottomFar, Corner_Max };
__attribute__((always_inline)) inline void SetBox(Aabb* box, const util::Vector3fType* points, int count) {
    util::Vector3fType max = points[0], min = points[0];
    #pragma clang loop unroll(disable)
    for (int i = 0; i < count; ++i) {
        Set(&min, Min(util::VectorGetX(min), util::VectorGetX(points[i])), Min(util::VectorGetY(min), util::VectorGetY(points[i])), Min(util::VectorGetZ(min), util::VectorGetZ(points[i])));
        Set(&max, Max(util::VectorGetX(max), util::VectorGetX(points[i])), Max(util::VectorGetY(max), util::VectorGetY(points[i])), Max(util::VectorGetZ(max), util::VectorGetZ(points[i])));
    }
    box->min = min; box->max = max;
}
inline void SetPoint(util::Vector3fType* out, float x, float y, float z, const util::Matrix4x3fType&) { Set(out, x, y, z); 
}
}
// OPEN 0x112f720 _ZN2nn3g3d10ViewVolume10SetFrustumEffffffRKNS_4util14Matrix4x3fTypeE: 63 words, only registers in the far plane
void ViewVolume::SetFrustum(float top, float bottom, float left, float right, float nearZ, float farZ, const util::Matrix4x3fType& cameraToWorld) {
    const float scale = 1.0f / nearZ * farZ; const float farTop = scale * top, farBottom = scale * bottom, farLeft = scale * left, farRight = scale * right; util::Vector3fType corners[Corner_Max];
    SetPoint(&corners[Corner_LeftTopNear], left, top, -nearZ, cameraToWorld); SetPoint(&corners[Corner_RightTopNear], right, top, -nearZ, cameraToWorld); SetPoint(&corners[Corner_RightBottomNear], right, bottom, -nearZ, cameraToWorld); SetPoint(&corners[Corner_LeftBottomNear], left, bottom, -nearZ, cameraToWorld);
    SetPoint(&corners[Corner_LeftTopFar], farLeft, farTop, -farZ, cameraToWorld); SetPoint(&corners[Corner_RightTopFar], farRight, farTop, -farZ, cameraToWorld); SetPoint(&corners[Corner_RightBottomFar], farRight, farBottom, -farZ, cameraToWorld); SetPoint(&corners[Corner_LeftBottomFar], farLeft, farBottom, -farZ, cameraToWorld);
    for (int i = 0; i < Corner_Max; ++i) { corners[i].v = vaddq_f32(cameraToWorld.v[3], util::TransformNormal(corners[i].v, cameraToWorld)); }
    SetBox(&box, corners, Corner_Max);
    const util::Vector3fType position = { cameraToWorld.v[3] };
    SetPlane(&planes[0], position, corners[Corner_LeftTopNear], corners[Corner_LeftBottomNear]);
    SetPlane(&planes[1], position, corners[Corner_RightBottomNear], corners[Corner_RightTopNear]);
    SetPlane(&planes[2], corners[Corner_LeftTopNear], corners[Corner_RightBottomNear], corners[Corner_RightTopNear]);
    SetPlane(&planes[3], corners[Corner_LeftTopFar], corners[Corner_RightBottomFar], corners[Corner_LeftBottomFar]);
    SetPlane(&planes[4], position, corners[Corner_RightTopNear], corners[Corner_LeftTopNear]);
    SetPlane(&planes[5], position, corners[Corner_LeftBottomNear], corners[Corner_RightBottomNear]);
    planeCount = 6; flag = 0;
}
// 0x112fc30 _ZN2nn3g3d10ViewVolume8SetOrthoEffffffRKNS_4util14Matrix4x3fTypeE
void ViewVolume::SetOrtho(float top, float bottom, float left, float right, float nearZ, float farZ, const util::Matrix4x3fType& cameraToWorld) {
    util::Vector3fType corners[Corner_Max];
    SetPoint(&corners[Corner_LeftTopNear], left, top, -nearZ, cameraToWorld); SetPoint(&corners[Corner_RightTopNear], right, top, -nearZ, cameraToWorld);
    SetPoint(&corners[Corner_RightBottomNear], right, bottom, -nearZ, cameraToWorld); SetPoint(&corners[Corner_LeftBottomNear], left, bottom, -nearZ, cameraToWorld);
    SetPoint(&corners[Corner_LeftTopFar], left, top, -farZ, cameraToWorld); SetPoint(&corners[Corner_RightTopFar], right, top, -farZ, cameraToWorld);
    SetPoint(&corners[Corner_RightBottomFar], right, bottom, -farZ, cameraToWorld); SetPoint(&corners[Corner_LeftBottomFar], left, bottom, -farZ, cameraToWorld);
    for (int i = 0; i < Corner_Max; ++i) { corners[i].v = vaddq_f32(cameraToWorld.v[3], util::TransformNormal(corners[i].v, cameraToWorld)); }
    SetBox(&box, corners, Corner_Max);
    SetPlane(&planes[0], corners[Corner_LeftTopNear], corners[Corner_LeftTopFar], corners[Corner_LeftBottomFar]);
    SetPlane(&planes[1], corners[Corner_RightTopNear], corners[Corner_RightBottomFar], corners[Corner_RightTopFar]);
    SetPlane(&planes[2], corners[Corner_LeftTopNear], corners[Corner_RightBottomNear], corners[Corner_RightTopNear]);
    SetPlane(&planes[3], corners[Corner_LeftTopFar], corners[Corner_RightBottomFar], corners[Corner_LeftBottomFar]);
    SetPlane(&planes[4], corners[Corner_LeftTopNear], corners[Corner_RightTopFar], corners[Corner_LeftTopFar]);
    SetPlane(&planes[5], corners[Corner_RightBottomNear], corners[Corner_LeftBottomFar], corners[Corner_RightBottomFar]);
    planeCount = 6; flag = 0;
}
// 0x1130160 _ZNK2nn3g3d10ViewVolume16TestIntersectionERKNS0_6SphereE
bool ViewVolume::TestIntersection(const Sphere& sphere) const {
    for (int i = 0; i < planeCount; ++i) { if (util::VectorDot(planes[i].normal, sphere.center) + planes[i].distance > sphere.radius) { return false; } }
    return true;
}
// 0x11301d0 _ZNK2nn3g3d10ViewVolume18TestIntersectionExERKNS0_6SphereE
int ViewVolume::TestIntersectionEx(const Sphere& sphere) const {
    int result = 1;
    for (int i = 0; i < planeCount; ++i) { const float d = util::VectorDot(planes[i].normal, sphere.center) + planes[i].distance; if (d > sphere.radius) { return -1; } if (d >= -sphere.radius) { result = 0; } }
    return result;
}
// 0x1130250 _ZNK2nn3g3d10ViewVolume16TestIntersectionERKNS0_4AabbE
bool ViewVolume::TestIntersection(const Aabb& b) const { return TestIntersectionInline(b); }
} }
