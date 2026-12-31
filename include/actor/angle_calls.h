// Sines, cosines and turns made of angles as calls on plain vectors, for lifted functions: tools/angles.py puts them in the place of the inlined code.
// A source that uses vFromAngles is linked with src/families/actor/angles.cpp.
#pragma once
#include "lib/vec.h"
#include "actor/sin_cos.h"

float32x4_t turnOfAngles(const float32x4_t& angles);
VINLINE V4F vFromAngles(float x, float y, float z) { return (V4F)turnOfAngles(float32x4_t{x, y, z, 0.0f}); }
VINLINE V4F vSinCos(float x) {          // the sine, then the cosine
    float sin, cos;
    nn::util::sinCos(&sin, &cos, x);
    return V4F{sin, cos, 0.0f, 0.0f};
}
VINLINE float32x4_t vRefine(const float32x4_t& e, float32x4_t s) { return e * vrsqrtsq_f32(e, e * s); }
VINLINE V4F vAroundAxis(V4F axis, float angle) {          // the same as aroundAxis in actor/Angles.h
    float32x4_t v = axis, squares = v * v;
    float32x2_t sum = vget_high_f32(squares) + vget_low_f32(squares);
    sum = vpadd_f32(sum, sum);
    float32x4_t s = vcombine_f32(sum, sum), e = vRefine(vRefine(vrsqrteq_f32(s), s), s);
    float32x4_t unit = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(v * e), vmvnq_u32(vceqzq_f32(s))));
    float sin, cos;
    nn::util::sinCos(&sin, &cos, angle * 0.5f);
    float32x4_t turn = unit * sin;
    turn[3] = cos;
    return turn;
}
