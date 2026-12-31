// build: lto
// flags: -g
// level: O3
// Planes around a view against the way of a shadow.
#include "engine/ShadowCaster.h"

namespace engine {

static inline float dot(float32x4_t a, float32x4_t b) {
    float32x4_t product = vmulq_f32(a, b);
    float32x2_t sum = vadd_f32(vget_high_f32(product), vget_low_f32(product));
    return vget_lane_f32(vpadd_f32(sum, sum), 0);
}

__attribute__((always_inline)) bool isOutside(const ViewFrustum& frustum, Point from, Point to) noexcept {
    for (int i = 0; i < 6; i++) {
        const Plane& plane = frustum.mPlanes[i];
        bool first = dot(from.v, plane.mNormal) + plane.mDistance > 0, second = plane.mDistance + dot(to.v, plane.mNormal) > 0;
        if (first && second) return true;
    }
    return false;
}

}  // namespace engine
