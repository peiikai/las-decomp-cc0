// nn::g3d: volumes to test what is in view. Names after nn::g3d as far as known, others are guesses.
#pragma once
#include "sdk/vfx.h"
namespace nn {
namespace util {
inline float VectorDot(const Vector3fType& a, const Vector3fType& b) { const float32x4_t s = vmulq_f32(a.v, b.v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum); return vget_lane_f32(sum, 0); }
}
namespace g3d {
struct Sphere {                                                            // 0x20 bytes
    void Transform(const Sphere& sphere, const util::Matrix4x3fType& matrix); void Merge(const Sphere& a, const Sphere& b); void TransformInline(const Sphere& sphere, const util::Matrix4x3fType& matrix); void MergeInline(const Sphere& a, const Sphere& b);       // 0x112f470, 0x112f500
    util::Vector3fType center; float radius;                               // 0, 0x10
};
struct Aabb {                                                              // 0x20 bytes
    void Merge(const Aabb& a, const Aabb& b);                              // 0x112f600
    util::Vector3fType min, max;
};
struct Plane { util::Vector3fType normal; float distance; };               // 0x20 bytes: 0, 0x10
class ViewVolume {                                                         // 0xf0 bytes
public:
    enum { Flag_TestAabb = 1 };
    void SetPerspective(float fovy, float aspect, float nearZ, float farZ, const util::Matrix4x3fType& cameraToWorld);       // 0x112f690
    void SetFrustum(float top, float bottom, float left, float right, float nearZ, float farZ, const util::Matrix4x3fType& cameraToWorld);       // 0x112f720
    void SetOrtho(float top, float bottom, float left, float right, float nearZ, float farZ, const util::Matrix4x3fType& cameraToWorld);         // 0x112fc30
    bool TestIntersection(const Sphere& sphere) const; int TestIntersectionEx(const Sphere& sphere) const; bool TestIntersection(const Aabb& box) const; bool TestIntersectionInline(const Aabb& box) const;       // 0x1130160, 0x11301d0, 0x1130250
    Aabb box; Plane planes[6]; int planeCount; u32 flag;                   // 0, 0x20, 0xe0, 0xe4
};
// The functions below are also expanded in the code of shapes and models.
inline float Max(float a, float b) { return a < b ? b : a; } inline float Min(float a, float b) { return b < a ? b : a; }
inline float AxisLength(const util::Matrix4x3fType& m, int i) { return util::VectorLength(reinterpret_cast<const util::Vector3fType*>(m.v)[i]); }
inline void Set(util::Vector3fType* v, float x, float y, float z) { v->v = vcombine_f32(vset_lane_f32(y, vdup_n_f32(x), 1), vset_lane_f32(z, vdup_n_f32(0.0f), 0)); }
inline void Sphere::TransformInline(const Sphere& sphere, const util::Matrix4x3fType& matrix) {
    { const float32x4_t v = sphere.center.v; const float32x4_t a = matrix.v[0], b = matrix.v[1], c = matrix.v[2], d = matrix.v[3]; const util::Matrix4x3fType m = { { a, b, c, d } }; center.v = vaddq_f32(d, util::TransformNormal(v, m)); }
    const float x = AxisLength(matrix, 0), y = AxisLength(matrix, 1), z = AxisLength(matrix, 2), scale = Max(Max(x, y), z);
    radius = sphere.radius * scale;
}
inline void Sphere::MergeInline(const Sphere& a, const Sphere& b) {
    util::Vector3fType move; move.v = vsubq_f32(b.center.v, a.center.v);
    const float squared = util::VectorDot(move, move), difference = b.radius - a.radius;
    if (squared < Max(difference * difference, 0.0001f)) { *this = a.radius > b.radius ? a : b; return; }
    const float distance = squared * (1.0f / sqrtf(squared));
    const float newRadius = (distance + (a.radius + b.radius)) * 0.5f;
    util::Vector3fType newCenter; newCenter.v = vaddq_f32(a.center.v, vmulq_n_f32(move.v, (newRadius - a.radius) / distance)); center = newCenter; radius = newRadius;
}
inline bool ViewVolume::TestIntersectionInline(const Aabb& b) const {
    if (flag != 0) {
        if (util::VectorGetX(box.min) > util::VectorGetX(b.max) || util::VectorGetX(b.min) > util::VectorGetX(box.max) || util::VectorGetY(box.min) > util::VectorGetY(b.max) || util::VectorGetY(b.min) > util::VectorGetY(box.max) || util::VectorGetZ(box.min) > util::VectorGetZ(b.max) || util::VectorGetZ(b.min) > util::VectorGetZ(box.max)) { return false; }
    }
    for (int i = 0; i < planeCount; ++i) {
        const Plane& plane = planes[i]; util::Vector3fType corner;
        util::VectorSet(&corner, util::VectorGetX(plane.normal) >= 0.0f ? util::VectorGetX(b.min) : util::VectorGetX(b.max), util::VectorGetY(plane.normal) >= 0.0f ? util::VectorGetY(b.min) : util::VectorGetY(b.max), util::VectorGetZ(plane.normal) >= 0.0f ? util::VectorGetZ(b.min) : util::VectorGetZ(b.max));
        if (util::VectorDot(plane.normal, corner) + plane.distance > 0.0f) { return false; }
    }
    return true;
}
} }
