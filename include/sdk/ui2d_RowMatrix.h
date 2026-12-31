// nn::ui2d: a matrix of three rows and its inverse. Names are guesses.
#pragma once
#include <arm_neon.h>
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
struct RowMatrix { float32x4_t v[3]; };
inline float E(const RowMatrix& m, int r, int c) { return m.v[r][c]; }
inline void InvertMatrix(RowMatrix* out, const RowMatrix& m) {
    const float determinant = E(m, 0, 0) * E(m, 1, 1) * E(m, 2, 2) + E(m, 0, 1) * E(m, 1, 2) * E(m, 2, 0) + E(m, 0, 2) * E(m, 1, 0) * E(m, 2, 1) - E(m, 1, 1) * E(m, 2, 0) * E(m, 0, 2) - E(m, 0, 1) * E(m, 1, 0) * E(m, 2, 2) - E(m, 0, 0) * E(m, 2, 1) * E(m, 1, 2);
    const float scale = determinant == 0.0f ? 0.0f : 1.0f / determinant;
    const float r00 = (E(m, 1, 1) * E(m, 2, 2) - E(m, 1, 2) * E(m, 2, 1)) * scale, r01 = (E(m, 0, 2) * E(m, 2, 1) - E(m, 0, 1) * E(m, 2, 2)) * scale, r02 = (E(m, 0, 1) * E(m, 1, 2) - E(m, 0, 2) * E(m, 1, 1)) * scale, r10 = (E(m, 1, 2) * E(m, 2, 0) - E(m, 1, 0) * E(m, 2, 2)) * scale, r11 = (E(m, 0, 0) * E(m, 2, 2) - E(m, 0, 2) * E(m, 2, 0)) * scale, r12 = (E(m, 0, 2) * E(m, 1, 0) - E(m, 0, 0) * E(m, 1, 2)) * scale, r21 = (E(m, 0, 1) * E(m, 2, 0) - E(m, 0, 0) * E(m, 2, 1)) * scale, r20 = (E(m, 1, 0) * E(m, 2, 1) - E(m, 1, 1) * E(m, 2, 0)) * scale, r22 = (E(m, 0, 0) * E(m, 1, 1) - E(m, 0, 1) * E(m, 1, 0)) * scale;
    const float r03 = -(E(m, 0, 3) * r00) - r01 * E(m, 1, 3) - r02 * E(m, 2, 3), r13 = -(E(m, 0, 3) * r10) - r11 * E(m, 1, 3) - r12 * E(m, 2, 3), r23 = -(E(m, 0, 3) * r20) - r21 * E(m, 1, 3) - r22 * E(m, 2, 3);
    const float32x4_t x = { r00, r01, r02, r03 }, y = { r10, r11, r12, r13 }, z = { r20, r21, r22, r23 }; out->v[0] = x; out->v[1] = y; out->v[2] = z;
}
inline void MultiplyMatrix(RowMatrix* out, const RowMatrix& a, const RowMatrix& b) {
    const float32x4_t zero = vdupq_n_f32(0.0f); RowMatrix r;
    for (int i = 0; i < 3; ++i) { const float32x4_t x = a.v[i]; r.v[i] = vaddq_f32(__builtin_shufflevector(zero, vdupq_laneq_f32(x, 3), 0, 1, 2, 5), vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b.v[0], x, 0), b.v[1], x, 1), b.v[2], x, 2)); }
    *out = r;
}
} }
