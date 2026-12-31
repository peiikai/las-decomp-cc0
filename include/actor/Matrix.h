#pragma once
#include <arm_neon.h>
#include "nn/Vector3f.h"

// A transformation in four rows (the last one is the position) and its making from a rotation. From the SDK or an engine header; names are ours.
typedef nn::util::Vector3f::Lanes Lanes;
typedef nn::util::Vector3f::HalfLanes HalfLanes;
typedef unsigned char Bytes __attribute__((neon_vector_type(16)));
typedef unsigned char HalfBytes __attribute__((neon_vector_type(8)));
template <int A, int B> inline HalfBytes laneTable() { return {4 * A, 4 * A + 1, 4 * A + 2, 4 * A + 3, 4 * B, 4 * B + 1, 4 * B + 2, 4 * B + 3}; }
// Two lanes looked up in a register or in two registers (4 to 7 are those of the second one).
template <int A, int B> inline HalfLanes look(const Lanes& a) { return HalfLanes(__builtin_neon_vqtbl1_v((signed char __attribute__((neon_vector_type(16))))a, laneTable<A, B>(), 16)); }
template <int A, int B> inline HalfLanes look(const Lanes& a, const Lanes& b) {
    typedef signed char Raw __attribute__((neon_vector_type(16)));
    return HalfLanes(__builtin_neon_vqtbl2_v((Raw)a, (Raw)b, laneTable<A, B>(), 16));
}
template <int A, int B, int C, int D> inline Lanes pick(const Lanes& a) { return __builtin_shufflevector(look<A, B>(a), look<C, D>(a), 0, 1, 2, 3); }
template <int A, int B, int C, int D> inline Lanes pick(const Lanes& a, const Lanes& b) { return __builtin_shufflevector(look<A, B>(a, b), look<C, D>(a, b), 0, 1, 2, 3); }
struct Matrix4x3 {
    Lanes mRows[4];

    // Rotation `q` (x, y, z, w), each axis times its part of `scale`.
    static Matrix4x3 make(const Lanes& scale, const Lanes& q, const Lanes& position) {
        typedef unsigned Mask __attribute__((neon_vector_type(4)));
        const Lanes one = {1, 1, 1, 0};
        const Mask xyz = {~0u, ~0u, ~0u, 0};
        Lanes v = Lanes(Mask(q) & xyz);
        Lanes yxx = pick<1, 0, 0, 3>(v), a = yxx * yxx, zzy = pick<2, 2, 1, 3>(v), b = zzy * zzy;
        a = a + a; b = b + b;
        Lanes c = pick<1, 2, 0, 3>(v) * v;
        c = c + c;
        Lanes diagonal = one - (b + a);
        Lanes d = pick<2, 0, 1, 3>(v) * q[3];
        d = d + d;
        Lanes sum = c + d, difference = c - d;
        Lanes f = pick<0, 6, 4, 1>(sum, difference), x = pick<0, 4, 5, 3>(diagonal, f) * scale[0];
        Lanes e = pick<2, 5, 7, 7>(sum, difference), z = pick<4, 5, 2, 3>(diagonal, e), y = pick<6, 1, 7, 3>(diagonal, f) * scale[1];
        Matrix4x3 m;
        m.mRows[0] = x; m.mRows[1] = y; m.mRows[2] = z * scale[2]; m.mRows[3] = position;
        return m;
    }
};

// Product of two rotations. By value: with references the first multiplication comes out the other way round in some callers.
inline Lanes product(Lanes a, Lanes b) {
    const Lanes sign = {1, 1, 1, -1};
    Lanes r = pick<3, 3, 3, 3>(a) * b;
    r = vfmaq_f32(r, sign, pick<0, 1, 2, 0>(a) * pick<3, 3, 3, 0>(b));
    r = vfmaq_f32(r, sign, pick<1, 2, 0, 1>(a) * pick<2, 0, 1, 1>(b));
    return vfmsq_f32(r, pick<2, 0, 1, 2>(a), pick<1, 2, 0, 2>(b));
}
// A vector turned by a rotation.
inline Lanes rotate(const Lanes& q, Lanes v) {
    typedef unsigned Mask __attribute__((neon_vector_type(4)));
    const Lanes conjugate = {-1, -1, -1, 1};
    const Mask xyz = {~0u, ~0u, ~0u, 0};
    return Lanes(Mask(product(q, product(v, q * conjugate))) & xyz);
}

// Sum of the products of the lanes, in both halves of the result.
inline HalfLanes dots(const Lanes& a, const Lanes& b) {
    Lanes product = a * b;
    HalfLanes sum = vget_high_f32(product) + vget_low_f32(product);
    return vpadd_f32(sum, sum);
}
inline float dot(const Lanes& a, const Lanes& b) { return vget_lane_f32(dots(a, b), 0); }
// One step towards 1 / sqrt(s).
inline Lanes refine(const Lanes& e, Lanes s) { return e * vrsqrtsq_f32(e, e * s); }
// `v` with length 1; zero stays zero.
inline Lanes normalized(const Lanes& v) {
    HalfLanes squared = dots(v, v);
    Lanes s = vcombine_f32(squared, squared);
    Lanes e = refine(refine(vrsqrteq_f32(s), s), s);
    return Lanes(vandq_u32(vreinterpretq_u32_f32(v * e), vmvnq_u32(vceqzq_f32(s))));
}

// Cross product.
inline Lanes cross(Lanes a, Lanes b) {
    Lanes r = pick<1, 2, 0, 3>(a) * pick<2, 0, 1, 3>(b);
    return vfmsq_f32(r, pick<2, 0, 1, 3>(a), pick<1, 2, 0, 3>(b));
}
// Product of two transformations: first `a`, then `b`. Everything is loaded first.
inline Matrix4x3 multiply(const Matrix4x3& a, const Matrix4x3& b) {
    Lanes ax = a.mRows[0], ay = a.mRows[1], az = a.mRows[2], aw = a.mRows[3];
    Lanes bx = b.mRows[0], by = b.mRows[1], bz = b.mRows[2], bw = b.mRows[3];
    Lanes x = vmulq_laneq_f32(bx, ax, 0), y = vmulq_laneq_f32(bx, ay, 0), z = vmulq_laneq_f32(bx, az, 0), w = vmulq_laneq_f32(bx, aw, 0);
    x = vfmaq_laneq_f32(x, by, ax, 1); y = vfmaq_laneq_f32(y, by, ay, 1); z = vfmaq_laneq_f32(z, by, az, 1); w = vfmaq_laneq_f32(w, by, aw, 1);
    x = vfmaq_laneq_f32(x, bz, ax, 2); y = vfmaq_laneq_f32(y, bz, ay, 2); z = vfmaq_laneq_f32(z, bz, az, 2); w = vfmaq_laneq_f32(w, bz, aw, 2);
    Matrix4x3 m;
    m.mRows[0] = x; m.mRows[1] = y; m.mRows[2] = z; m.mRows[3] = bw + w;
    return m;
}
