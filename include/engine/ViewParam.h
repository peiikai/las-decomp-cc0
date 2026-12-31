#pragma once
// The camera as the effect library wants it (nn::vfx::ViewParam in the operating system's library; member names are ours).
#include <arm_neon.h>

namespace engine {

// The camera of the scene, only the parts that are used here.
struct Camera {
    uint8_t mUnknown0[0x20];
    float32x4_t mView[4];           // +0x20: rotation and position, one axis of the world per row
    uint8_t mUnknown60[0x30];
    float32x4_t mPosition;          // +0x90
    float32x4_t mProjection[4];     // +0xa0
    uint8_t mUnknowne0[0xf4];
    float mNear;                    // +0x1d4
    float mFar;                     // +0x1d8
};

inline float32x4x4_t transpose(const float32x4x4_t& m) {
    float32x4x2_t a = vzipq_f32(m.val[0], m.val[2]), b = vzipq_f32(m.val[1], m.val[3]);
    float32x4x2_t c = vzipq_f32(a.val[0], b.val[0]), d = vzipq_f32(a.val[1], b.val[1]);
    return {{c.val[0], c.val[1], d.val[0], d.val[1]}};
}

inline float32x4x4_t multiply(const float32x4x4_t& a, const float32x4x4_t& b) {
    float32x4x4_t r;
    for (int i = 0; i < 4; i++) {
        r.val[i] = vmulq_laneq_f32(a.val[0], b.val[i], 0);
        r.val[i] = vfmaq_laneq_f32(r.val[i], a.val[1], b.val[i], 1);
        r.val[i] = vfmaq_laneq_f32(r.val[i], a.val[2], b.val[i], 2);
        r.val[i] = vfmaq_laneq_f32(r.val[i], a.val[3], b.val[i], 3);
    }
    return r;
}

inline float32x4_t withW(float32x4_t v, float w) {
    return vcombine_f32(vget_low_f32(v), vset_lane_f32(vgetq_lane_f32(v, 2), vdup_n_f32(w), 0));
}


extern const float cDepthOffset;       // 0x172b424, 0.01, in the library
struct Vector4f { float x, y, z, w; };

struct ViewParam {                  // size 0x140
    explicit ViewParam(const Camera& c) {
        float32x4_t position = c.mPosition;
        float nearZ = c.mNear;
        float farZ = c.mFar;
        mFovScale = Vector4f{1.0f, 1.0f, cDepthOffset, 0.0f};
        float32x4x4_t projection = {{c.mProjection[0], c.mProjection[1], c.mProjection[2], c.mProjection[3]}};
        float32x4x4_t p = transpose(projection);
        mProjection = p;
        float32x4x4_t view = {{c.mView[0], c.mView[1], c.mView[2], c.mView[3]}};
        float32x4x4_t rows = {{withW(view.val[0], 0.0f), withW(view.val[1], 0.0f), withW(view.val[2], 0.0f), withW(view.val[3], 1.0f)}};
        float32x4x4_t v = transpose(rows);
        float32x4x4_t both = multiply(v, p);
        mView = v;
        mViewProjection = both;
        mBillboard[0] = rows.val[0];
        mBillboard[1] = rows.val[1];
        mBillboard[2] = rows.val[2];
        mLastRow = Vector4f{0.0f, 0.0f, 0.0f, 1.0f};
        mDirection = {view.val[0][2], view.val[1][2], view.val[2][2], 0.0f};
        vst1_f32(&mPosition.x, vget_low_f32(position));
        vst1q_lane_f32(&mPosition.z, position, 2);
        mPosition.w = 0.0f;
        mNear = nearZ;
        mFar = farZ;
        mNearTimesFar = nearZ * farZ;
        mDepth = farZ - nearZ;
    }
    float32x4x4_t mView, mProjection, mViewProjection;
    float32x4_t mBillboard[3];
    Vector4f mLastRow;
    Vector4f mDirection, mPosition;
    float mNear, mFar, mNearTimesFar, mDepth;
    Vector4f mFovScale;
};
static_assert(sizeof(ViewParam) == 0x140, "");

}  // namespace engine
