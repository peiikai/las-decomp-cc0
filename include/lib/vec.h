// Vectors of four floats as the game's maths code uses them (ARM NEON). Used by the drafts and by lifted functions.
#pragma once
#include <arm_neon.h>
typedef unsigned VU __attribute__((vector_size(16)));
typedef float V4F __attribute__((vector_size(16)));
typedef float V2F __attribute__((vector_size(8)));
typedef double V2D __attribute__((vector_size(16)));
#define VINLINE static inline __attribute__((always_inline))
// parts of a vector, and vectors of which only a part is set
VINLINE V2F vLow(V4F a) { return __builtin_shufflevector(a, a, 0, 1); }
VINLINE V4F vWide(V2F a) { return __builtin_shufflevector(a, a, 0, 1, -1, -1); }
VINLINE V4F vOne(float f) { V4F v; v[0] = f; return __builtin_shufflevector(v, v, 0, -1, -1, -1); }
VINLINE V4F vOneD(double f) { V2D v; v[0] = f; return (V4F)__builtin_shufflevector(v, v, 0, -1); }
VINLINE double vGetD(V4F a) { return ((V2D)a)[0]; }
VINLINE V4F vAll(float f) { return (V4F)vdupq_n_f32(f); }
VINLINE V4F vAllU(unsigned u) { return (V4F)vdupq_n_u32(u); }
VINLINE V4F vMake(float a, float b, float c, float d) { return V4F{a, b, c, d}; }
VINLINE V4F vMakeU(unsigned a, unsigned b, unsigned c, unsigned d) { return (V4F)VU{a, b, c, d}; }
#define vGet(v, k) ((v)[k])
#define vSet(v, k, f) __builtin_shufflevector(v, vOne(f), (k) == 0 ? 4 : 0, (k) == 1 ? 4 : 1, (k) == 2 ? 4 : 2, (k) == 3 ? 4 : 3)
#define vMix(a, b, i, j, k, l) __builtin_shufflevector(a, b, i, j, k, l)
#define vDup(v, k) __builtin_shufflevector(v, v, k, k, k, k)
// bits and comparisons
VINLINE V4F vAnd(V4F a, V4F b) { return (V4F)((VU)a & (VU)b); }
VINLINE V4F vOr(V4F a, V4F b) { return (V4F)((VU)a | (VU)b); }
VINLINE V4F vXor(V4F a, V4F b) { return (V4F)((VU)a ^ (VU)b); }
VINLINE V4F vNot(V4F a) { return (V4F)~(VU)a; }
VINLINE V4F vPick(V4F m, V4F a, V4F b) { return (V4F)vbslq_f32((uint32x4_t)m, a, b); }
VINLINE V4F vEq(V4F a, V4F b) { return (V4F)(a == b); }
VINLINE V4F vGe(V4F a, V4F b) { return (V4F)(a >= b); }
VINLINE V4F vGt(V4F a, V4F b) { return (V4F)(a > b); }
// arithmetic
VINLINE V4F vAdd(V4F a, V4F b) { return a + b; }
VINLINE V4F vSub(V4F a, V4F b) { return a - b; }
VINLINE V4F vMul(V4F a, V4F b) { return a * b; }
VINLINE V4F vDiv(V4F a, V4F b) { return a / b; }
VINLINE V4F vNeg(V4F a) { return -a; }
VINLINE V4F vFma(V4F c, V4F a, V4F b) { return vfmaq_f32(c, a, b); }
VINLINE V4F vFms(V4F c, V4F a, V4F b) { return vfmsq_f32(c, a, b); }
VINLINE V4F vAbs(V4F a) { return vabsq_f32(a); }
VINLINE V4F vSqrt(V4F a) { return vsqrtq_f32(a); }
VINLINE V4F vMax(V4F a, V4F b) { return vmaxq_f32(a, b); }
VINLINE V4F vMin(V4F a, V4F b) { return vminq_f32(a, b); }
VINLINE V4F vMaxNm(V4F a, V4F b) { return vmaxnmq_f32(a, b); }
VINLINE V4F vMinNm(V4F a, V4F b) { return vminnmq_f32(a, b); }
VINLINE V4F vRsqrte(V4F a) { return vrsqrteq_f32(a); }
VINLINE V4F vRsqrts(V4F a, V4F b) { return vrsqrtsq_f32(a, b); }
VINLINE V4F vRecpe(V4F a) { return vrecpeq_f32(a); }
VINLINE V4F vRecps(V4F a, V4F b) { return vrecpsq_f32(a, b); }
VINLINE float vSum2(V4F a) { return vpadds_f32(vLow(a)); }
VINLINE V4F vPair(V4F a, V4F b) { return vpaddq_f32(a, b); }
VINLINE V4F vToFloat(V4F a) { return vcvtq_f32_s32((int32x4_t)a); }
VINLINE V4F vToFloatU(V4F a) { return vcvtq_f32_u32((uint32x4_t)a); }
VINLINE V4F vToInt(V4F a) { return (V4F)vcvtq_s32_f32(a); }
VINLINE V4F vToFloat2(V4F a) { return vWide(vcvt_f32_s32((int32x2_t)vLow(a))); }
VINLINE V4F vToFloatU2(V4F a) { return vWide(vcvt_f32_u32((uint32x2_t)vLow(a))); }
VINLINE V4F vToInt2(V4F a) { return vWide((V2F)vcvt_s32_f32(vLow(a))); }
VINLINE V4F vSame(V4F a, V4F b) { return (V4F)((VU)a == (VU)b); }
// the same on the first two floats
VINLINE V4F vAdd2(V4F a, V4F b) { return vWide(vLow(a) + vLow(b)); }
VINLINE V4F vSub2(V4F a, V4F b) { return vWide(vLow(a) - vLow(b)); }
VINLINE V4F vMul2(V4F a, V4F b) { return vWide(vLow(a) * vLow(b)); }
VINLINE V4F vDiv2(V4F a, V4F b) { return vWide(vLow(a) / vLow(b)); }
VINLINE V4F vNeg2(V4F a) { return vWide(-vLow(a)); }
VINLINE V4F vPair2(V4F a, V4F b) { return vWide(vpadd_f32(vLow(a), vLow(b))); }
VINLINE V4F vFma2(V4F c, V4F a, V4F b) { return vWide(vfma_f32(vLow(c), vLow(a), vLow(b))); }
VINLINE V4F vFms2(V4F c, V4F a, V4F b) { return vWide(vfms_f32(vLow(c), vLow(a), vLow(b))); }
VINLINE V4F vAbs2(V4F a) { return vWide(vabs_f32(vLow(a))); }
VINLINE V4F vSqrt2(V4F a) { return vWide(vsqrt_f32(vLow(a))); }
VINLINE V4F vRsqrte2(V4F a) { return vWide(vrsqrte_f32(vLow(a))); }
VINLINE V4F vRsqrts2(V4F a, V4F b) { return vWide(vrsqrts_f32(vLow(a), vLow(b))); }
VINLINE V4F vRecpe2(V4F a) { return vWide(vrecpe_f32(vLow(a))); }
VINLINE V4F vRecps2(V4F a, V4F b) { return vWide(vrecps_f32(vLow(a), vLow(b))); }
VINLINE V4F vMax2(V4F a, V4F b) { return vWide(vmax_f32(vLow(a), vLow(b))); }
VINLINE V4F vMin2(V4F a, V4F b) { return vWide(vmin_f32(vLow(a), vLow(b))); }
VINLINE V4F vMaxNm2(V4F a, V4F b) { return vWide(vmaxnm_f32(vLow(a), vLow(b))); }
VINLINE V4F vMinNm2(V4F a, V4F b) { return vWide(vminnm_f32(vLow(a), vLow(b))); }
// two floats looked up in one or two vectors (tbl; the compiler does not turn this into another kind of shuffle)
#define vTable(i, j) vcreate_u8((unsigned long)((i) * 0x04040404u + 0x03020100u) | (unsigned long)((j) * 0x04040404u + 0x03020100u) << 32)
#define vLook(v, i, j) vWide(vreinterpret_f32_u8(vqtbl1_u8((uint8x16_t)(v), vTable(i, j))))
#define vLook2(v, w, i, j) vWide(vreinterpret_f32_u8(vqtbl2_u8(uint8x16x2_t{{(uint8x16_t)(v), (uint8x16_t)(w)}}, vTable(i, j))))
// the same four at a time, as the game's matrix code does it
VINLINE V4F vJoin(V4F a, V4F b) { return __builtin_shufflevector(a, b, 0, 1, 4, 5); }
#define vLooks(v, i, j, k, l) vJoin(vLook(v, i, j), vLook(v, k, l))
#define vLooks2(v, w, i, j, k, l) vJoin(vLook2(v, w, i, j), vLook2(v, w, k, l))
// product of two rotations (x, y, z, w)
VINLINE V4F vTurn(V4F a, V4F b) {
    const V4F sign = {1, 1, 1, -1};
    V4F r = vLooks(a, 3, 3, 3, 3) * b;
    r = vfmaq_f32(r, sign, vLooks(a, 0, 1, 2, 0) * vLooks(b, 3, 3, 3, 0));
    r = vfmaq_f32(r, sign, vLooks(a, 1, 2, 0, 1) * vLooks(b, 2, 0, 1, 1));
    return vfmsq_f32(r, vLooks(a, 2, 0, 1, 2), vLooks(b, 1, 2, 0, 2));
}
// a vector turned by a rotation
VINLINE V4F vRotate(V4F v, V4F q) {
    const V4F conjugate = {-1, -1, -1, 1};
    return vAnd(vTurn(q, vTurn(v, q * conjugate)), vMakeU(~0u, ~0u, ~0u, 0));
}
// the rows of the matrix that makes a rotation; each axis times its part of the scale
struct VRows { V4F x, y, z; };
VINLINE VRows vRows(V4F q, V4F scale) {
    const V4F one = {1, 1, 1, 0};
    V4F v = vAnd(q, vMakeU(~0u, ~0u, ~0u, 0)), yxx = vLooks(v, 1, 0, 0, 3), a = yxx * yxx, zzy = vLooks(v, 2, 2, 1, 3), b = zzy * zzy;
    a = a + a; b = b + b;
    V4F c = vLooks(v, 1, 2, 0, 3) * v;
    c = c + c;
    V4F diagonal = one - (b + a), d = vLooks(v, 2, 0, 1, 3) * q[3];
    d = d + d;
    V4F sum = c + d, difference = c - d;
    V4F f = vLooks2(sum, difference, 0, 6, 4, 1), x = vLooks2(diagonal, f, 0, 4, 5, 3) * scale[0];
    V4F e = vLooks2(sum, difference, 2, 5, 7, 7), z = vLooks2(diagonal, e, 4, 5, 2, 3), y = vLooks2(diagonal, f, 6, 1, 7, 3) * scale[1];
    return {x, y, z * scale[2]};
}
#define vRowX(q, s) vRows(q, s).x
#define vRowY(q, s) vRows(q, s).y
#define vRowZ(q, s) vRows(q, s).z
VINLINE V4F vCross(V4F a, V4F b) { V4F r = vLooks(a, 1, 2, 0, 3) * vLooks(b, 2, 0, 1, 3); return vfmsq_f32(r, vLooks(a, 2, 0, 1, 3), vLooks(b, 1, 2, 0, 3)); }
struct VMatrix { V4F x, y, z, w; };
VINLINE VMatrix vMatrix(V4F q, V4F scale, V4F place) { VRows r = vRows(q, scale); return {r.x, r.y, r.z, place}; }
#define vPlace(at, q, s, p) { V4F s_ = s; VMatrix* a_ = (VMatrix*)(at); V4F p_ = p, q_ = q; *a_ = vMatrix(q_, s_, p_); }
#define vPlaces(at, i, q, s, p) { auto i_ = i; V4F s_ = s; VMatrix* a_ = (VMatrix*)(at); V4F p_ = p, q_ = q; a_[i_] = vMatrix(q_, s_, p_); }
