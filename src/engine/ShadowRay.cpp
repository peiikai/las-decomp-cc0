// build: lto
// flags: -g
// level: O3
// Follows the shadow of a sphere to the edge of the box around a view.
#include <math.h>
#include "engine/ShadowCaster.h"

namespace engine {

// Whether the way to the limit is behind the point already.
static inline bool isPast(float distance, float direction) { return (direction > 0 && distance < 0) || (direction < 0 && distance > 0); }

// Where a ray leaves the box, on the side that it runs to most of all. False if it is past that side already.
static inline bool leave(Point* to, const ViewFrustum& box, const Point& from, float32x4_t direction) {
    float32x4_t min = box.mMin, max = box.mMax;
    float x = vgetq_lane_f32(direction, 0), y = vgetq_lane_f32(direction, 1), z = vgetq_lane_f32(direction, 2);
    float px, py, pz;
    if (fabsf(y) < fabsf(x) && fabsf(z) < fabsf(x)) {
        px = x < 0 ? vgetq_lane_f32(min, 0) : vgetq_lane_f32(max, 0);
        if (isPast(px - from[0], x)) return false;
        float a = y / x, b = z / x;
        py = (from[1] - a * from[0]) + a * px;
        pz = (from[2] - b * from[0]) + b * px;
    } else if (fabsf(z) < fabsf(y)) {
        py = y < 0 ? vgetq_lane_f32(min, 1) : vgetq_lane_f32(max, 1);
        if (isPast(py - from[1], y)) return false;
        float a = x / y, b = z / y;
        px = (from[0] - a * from[1]) + a * py;
        pz = (from[2] - b * from[1]) + b * py;
    } else {
        pz = z < 0 ? vgetq_lane_f32(min, 2) : vgetq_lane_f32(max, 2);
        if (isPast(pz - from[2], z)) return false;
        float a = x / z, b = y / z;
        px = (from[0] - a * from[2]) + a * pz;
        py = (from[1] - b * from[2]) + b * pz;
    }
    *to = {vsetq_lane_f32(pz, vsetq_lane_f32(py, vsetq_lane_f32(px, vdupq_n_f32(0), 0), 1), 2)};
    return true;
}

__attribute__((always_inline)) bool castsShadow(const ViewFrustum& frustum, float32x4_t center, float radius, float32x4_t direction) noexcept {
    Point from = {vsubq_f32(center, vmulq_n_f32(direction, radius))}, to;
    if (!leave(&to, frustum, from, direction)) return false;
    return !isOutside(frustum, from, to);
}

}  // namespace engine
