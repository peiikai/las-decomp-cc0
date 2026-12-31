// Lengths of vectors as calls on plain vectors, for lifted functions: the same as dots() and normalized() in actor/Matrix.h.
#pragma once
#include "lib/vec.h"

#define vMix2(a, b, i, j) vWide(__builtin_shufflevector(a, b, i, j))          // two of the lanes
VINLINE V4F vNext(V4F a, V4F b) { return vWide(vext_f32(vLow(a), vLow(b), 1)); }          // the second of a, the first of b
VINLINE float32x2_t vSum(const float32x4_t& a, const float32x4_t& b) {
    float32x4_t product = a * b;
    float32x2_t sum = vget_high_f32(product) + vget_low_f32(product);
    return vpadd_f32(sum, sum);
}
VINLINE V4F vDot(const V4F& a, const V4F& b) { return vWide(vSum(a, b)); }          // the sum of the products of the lanes, in the first two lanes
VINLINE V4F vDots(const V4F& a, const V4F& b) { float32x2_t sum = vSum(a, b); return vcombine_f32(sum, sum); }          // in all lanes
VINLINE float32x4_t vCloser(const float32x4_t& e, float32x4_t s) { return e * vrsqrtsq_f32(e, e * s); }          // one step towards 1 / sqrt(s)
VINLINE V4F vLongV(const V4F& v, const V4F& length) {          // the vector with another length
    float32x2_t squared = vSum(v, v);
    float32x4_t s = vcombine_f32(squared, squared);
    float32x4_t e = vCloser(vCloser(vrsqrteq_f32(s), s), s);
    return vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(v * e * length), vmvnq_u32(vceqzq_f32(s))));
}
VINLINE V4F vLong(const V4F& v, float length) { return vLongV(v, vAll(length)); }
VINLINE V4F vUnit(const V4F& v) {          // the vector with length 1; zero stays zero
    float32x2_t squared = vSum(v, v);
    float32x4_t s = vcombine_f32(squared, squared);
    float32x4_t e = vCloser(vCloser(vrsqrteq_f32(s), s), s);
    return vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(v * e), vmvnq_u32(vceqzq_f32(s))));
}
VINLINE V4F vXYZ(float x, float y, float z) { return vcombine_f32(vset_lane_f32(y, vdup_n_f32(x), 1), vset_lane_f32(z, vdup_n_f32(0.0f), 0)); }          // the way nn::util::Vector3f is set (sdk/g3d_Bounding.h)
