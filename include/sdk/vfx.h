// nn::vfx, the effect library: the parts of an emitter and its data that the code of the particles uses. All names are guesses except those of nn::util.
#pragma once
#include "sdk/base.h"
#include "sdk/gfx.h"
#include <arm_neon.h>
#include "sdk/vector.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
#ifndef UNKNOWN
#define UNKNOWN(from, to) char u##from[(to) - 0x##from]
#endif
namespace nn { namespace os { struct MutexType { u64 data[4]; }; void InitializeMutex(MutexType* mutex, bool isRecursive, int lockLevel); void LockMutex(MutexType*); void UnlockMutex(MutexType*); void FinalizeMutex(MutexType*); } }
namespace nn {
namespace gfx { namespace detail { class CommandBuffer; } }
namespace g3d { class ResFile; class ResModel; class ResShape; class ResVertex; class ResMesh; }
namespace util {
extern const float FloatPi;
namespace detail { extern const float Float1Divided2Pi, Float2Pi, FloatPiDivided2, FloatPi, FloatDegree180; extern const float CosCoefficients[5], SinCoefficients[5]; extern const float AtanCoefficients[8]; extern const float FloatQuaternionEpsilon; }
struct Vector4fType { float32x4_t v; };
struct Matrix4x4fType { float32x4_t v[4]; };
inline float VectorGetX(const Vector4fType& a) { return vgetq_lane_f32(a.v, 0); }
inline float VectorGetY(const Vector4fType& a) { return vgetq_lane_f32(a.v, 1); }
inline float VectorGetZ(const Vector4fType& a) { return vgetq_lane_f32(a.v, 2); }
inline float VectorGetW(const Vector4fType& a) { return vgetq_lane_f32(a.v, 3); }
inline void VectorSetX(Vector4fType* a, float x) { a->v = vsetq_lane_f32(x, a->v, 0); }
inline void VectorSetY(Vector4fType* a, float y) { a->v = vsetq_lane_f32(y, a->v, 1); }
inline void VectorSetZ(Vector4fType* a, float z) { a->v = vsetq_lane_f32(z, a->v, 2); }
inline void VectorSetW(Vector4fType* a, float w) { a->v = vsetq_lane_f32(w, a->v, 3); }
inline float VectorGetX(const Vector3fType& a) { return vgetq_lane_f32(a.v, 0); }
inline float VectorGetY(const Vector3fType& a) { return vgetq_lane_f32(a.v, 1); }
inline float VectorGetZ(const Vector3fType& a) { return vgetq_lane_f32(a.v, 2); }
inline void VectorSetX(Vector3fType* a, float x) { a->v = vsetq_lane_f32(x, a->v, 0); }
inline void VectorSetY(Vector3fType* a, float y) { a->v = vsetq_lane_f32(y, a->v, 1); }
inline void VectorSetZ(Vector3fType* a, float z) { a->v = vsetq_lane_f32(0.0f, vsetq_lane_f32(z, a->v, 2), 3); }
inline void VectorSet(Vector3fType* a, float x, float y, float z) { a->v = float32x4_t{ x, y, z, 0.0f }; }
inline float32x4_t LoadFloat3(const void* p) { const float* f = static_cast<const float*>(p); return vcombine_f32(vld1_f32(f), vcreate_f32(*reinterpret_cast<const u32*>(f + 2))); }
inline void StoreFloat3(void* p, float32x4_t v) { float* f = static_cast<float*>(p); vst1_f32(f, vget_low_f32(v)); vst1q_lane_f32(f + 2, v, 2); }
inline float32x2_t PickTwo(float32x4_t v, u64 bytes) {                     // the table instruction of 32-bit ARM, with two halves as the table
    uint8x8x2_t table; table.val[0] = vreinterpret_u8_f32(vget_low_f32(v)); table.val[1] = vreinterpret_u8_f32(vget_high_f32(v));
    return vreinterpret_f32_u8(vtbl2_u8(table, vcreate_u8(bytes)));
}
inline float32x4_t PermuteYZXW(float32x4_t v) { return vcombine_f32(PickTwo(v, 0x0b0a090807060504), PickTwo(v, 0x0f0e0d0c03020100)); }
inline float32x4_t PermuteZXYW(float32x4_t v) { return vcombine_f32(PickTwo(v, 0x030201000b0a0908), PickTwo(v, 0x0f0e0d0c07060504)); }
inline void MatrixTranspose3x3(float32x4_t* r0, float32x4_t* r1, float32x4_t* r2, float32x4_t a, float32x4_t b, float32x4_t c) {
    const float32x4_t zero = vdupq_n_f32(0.0f);
    const float32x4_t ac0 = vzip1q_f32(a, c), ac1 = vzip2q_f32(a, c), b0 = vzip1q_f32(b, zero), b1 = vzip2q_f32(b, zero);
    *r0 = vzip1q_f32(ac0, b0); *r1 = vzip2q_f32(ac0, b0); *r2 = vzip1q_f32(ac1, b1);
}
inline void MatrixInverse(Matrix4x3fType* out, const Matrix4x3fType& m) {  // all zero if there is none
    const float32x4_t a = m.v[0], b = m.v[1], c = m.v[2], position = m.v[3];
    const float32x4_t parts = vsubq_f32(vmulq_f32(vmulq_f32(a, PermuteYZXW(b)), PermuteZXYW(c)), vmulq_f32(vmulq_f32(a, PermuteZXYW(b)), PermuteYZXW(c)));
    const float32x4_t determinant = vdupq_n_f32(vpadds_f32(vpadd_f32(vget_low_f32(parts), vget_high_f32(parts))));
    float32x4_t scale = vrecpeq_f32(determinant); scale = vmulq_f32(scale, vrecpsq_f32(scale, determinant)); scale = vmulq_f32(scale, vrecpsq_f32(scale, determinant));
    float32x4_t t0, t1, t2; MatrixTranspose3x3(&t0, &t1, &t2, a, b, c);
    const float32x4_t r0 = vmulq_f32(scale, vfmsq_f32(vmulq_f32(PermuteYZXW(t1), PermuteZXYW(t2)), PermuteYZXW(t2), PermuteZXYW(t1)));
    const float32x4_t r1 = vmulq_f32(scale, vfmsq_f32(vmulq_f32(PermuteYZXW(t2), PermuteZXYW(t0)), PermuteYZXW(t0), PermuteZXYW(t2)));
    const float32x4_t r2 = vmulq_f32(scale, vfmsq_f32(vmulq_f32(PermuteZXYW(t1), PermuteYZXW(t0)), PermuteYZXW(t1), PermuteZXYW(t0)));
    float32x4_t r3 = vnegq_f32(vmulq_laneq_f32(r0, position, 0));
    r3 = vfmsq_laneq_f32(r3, r1, position, 1);
    r3 = vfmsq_laneq_f32(r3, r2, position, 2);
    out->v[0] = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(r0), vmvnq_u32(vceqzq_f32(determinant))));
    out->v[1] = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(r1), vmvnq_u32(vceqzq_f32(determinant))));
    out->v[2] = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(r2), vmvnq_u32(vceqzq_f32(determinant))));
    out->v[3] = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(r3), vmvnq_u32(vceqzq_f32(determinant))));
}
inline float32x4_t TransformNormal(float32x4_t a, const Matrix4x3fType& m) {
    float32x4_t r = vmulq_f32(m.v[0], vdupq_laneq_f32(a, 0)); r = vfmaq_f32(r, m.v[1], vdupq_laneq_f32(a, 1)); return vfmaq_f32(r, m.v[2], vdupq_laneq_f32(a, 2));
}
inline void VectorTransform(Vector3fType* out, const Vector3fType& a, const Matrix4x3fType& m) { out->v = vaddq_f32(TransformNormal(a.v, m), m.v[3]); }
inline void VectorTransformNormal(Vector3fType* out, const Vector3fType& a, const Matrix4x3fType& m) { out->v = TransformNormal(a.v, m); }
inline void SinCosEst(float* sin, float* cos, float radian) {
    float x = radian;
    const float half = x >= 0.0f ? 0.5f : -0.5f;
    const float turns = static_cast<float>(static_cast<int>(half + x * detail::Float1Divided2Pi));
    x = x - detail::Float2Pi * turns;
    float sign;
    if (x > detail::FloatPiDivided2) { x = detail::FloatPi - x; sign = -1.0f; }
    else if (x < -detail::FloatPiDivided2) { x = -detail::FloatPi - x; sign = -1.0f; }
    else sign = 1.0f;
    const float* s = detail::SinCoefficients; const float* c = detail::CosCoefficients; const float x2 = x * x;
    *sin = x * (x2 * (x2 * (x2 * (x2 * (-s[0] * x2 + s[1]) - s[2]) + s[3]) - s[4]) + 1.0f);
    *cos = sign * (x2 * (x2 * (x2 * (x2 * (c[1] - c[0] * x2) - c[2]) + c[3]) - c[4]) + 1.0f);
}
inline void SinCosEst2(float* sin, float* cos, float radian) {                // folds the angle twice
    float x = radian;
    const float half = x >= 0.0f ? 0.5f : -0.5f;
    const float turns = static_cast<float>(static_cast<int>(x * detail::Float1Divided2Pi + half));
    x = x - detail::Float2Pi * turns;
    float a = x, sign;
    if (x > detail::FloatPiDivided2) a = detail::FloatPi - x; else if (x < -detail::FloatPiDivided2) a = -detail::FloatPi - x;
    { const float* s = detail::SinCoefficients; const float x2 = a * a; *sin = a * (x2 * (x2 * (x2 * (x2 * (-s[0] * x2 + s[1]) - s[2]) + s[3]) - s[4]) + 1.0f); }
    if (x > detail::FloatPiDivided2) { x = detail::FloatPi - x; sign = -1.0f; } else if (x < -detail::FloatPiDivided2) { x = -detail::FloatPi - x; sign = -1.0f; } else sign = 1.0f;
    { const float* c = detail::CosCoefficients; const float x2 = x * x; *cos = sign * (x2 * (x2 * (x2 * (x2 * (c[1] - c[0] * x2) - c[2]) + c[3]) - c[4]) + 1.0f); }
}
inline float VectorLength(const Vector3fType& a) {
    const float32x4_t square = vmulq_f32(a.v, a.v);
    float32x2_t sum = vadd_f32(vget_high_f32(square), vget_low_f32(square)); sum = vpadd_f32(sum, sum);
    return vgetq_lane_f32(vsqrtq_f32(vcombine_f32(sum, sum)), 0);
}
inline float CosEst(float radian) {                                        // a polynomial, after the angle is moved to -90 to 90 degrees
    float x = radian;
    const float half = x >= 0.0f ? 0.5f : -0.5f;
    const float turns = static_cast<float>(static_cast<int>(x * detail::Float1Divided2Pi + half));
    x = x - detail::Float2Pi * turns;
    float sign;
    if (x > detail::FloatPiDivided2) { x = detail::FloatPi - x; sign = -1.0f; }
    else if (x < -detail::FloatPiDivided2) { x = -detail::FloatPi - x; sign = -1.0f; }
    else sign = 1.0f;
    const float* c = detail::CosCoefficients; const float c0 = c[0], x2 = x * x;
    return sign * (((((c[1] - c0 * x2) * x2 - c[2]) * x2 + c[3]) * x2 - c[4]) * x2 + 1.0f);
}
__attribute__((always_inline))
inline float SinEst(float radian) {
    float x = radian;
    const float half = x >= 0.0f ? 0.5f : -0.5f;
    const float turns = static_cast<float>(static_cast<int>(half + x * detail::Float1Divided2Pi));
    x = x - detail::Float2Pi * turns;
    if (x > detail::FloatPiDivided2) x = detail::FloatPi - x;
    else if (x < -detail::FloatPiDivided2) x = -detail::FloatPi - x;
    const float x2 = x * x; return x * (x2 * (x2 * (x2 * (x2 * (-detail::SinCoefficients[0] * x2 + detail::SinCoefficients[1]) - detail::SinCoefficients[2]) + detail::SinCoefficients[3]) - detail::SinCoefficients[4]) + 1.0f);
}
}
namespace vfx { namespace detail {
struct AnimationKey { float x, y, z, time; };
enum ColorType { ColorType_Fixed, ColorType_1, ColorType_Animation, ColorType_Random };
struct ResEmitterVolume {                                                  // the shape that gives new particles their place
    u8 type, isRandomStart, arcType, p3, tableIndex, tableIndex64, latitudeDirection, p7;   // 0
    float sweepLongitude, sweepLatitude, sweepStart, surfaceRandom, caliberRatio, lineCenter, lineLength;       // 8
    float radius[3], formScale[3];                                         // 0x24
    int divideType; s64 primitiveId;                                     // 0x3c: 0 by the emission, 1 random, 2 in turn
    int circleDivide; u32 circleDivideRandom; int lineDivide; u32 lineDivideRandom;   // 0x48
};
struct ResTexturePattern { float tableCount, p4, count, pc; int table[32]; };      // 0x90 bytes, the pictures that follow each other
struct ResTextureSampler { u8 patternType, hasScroll, hasRotate, hasScale; s8 divideType; u8 isScroll, isRotate, isScale; UNKNOWN(8, 0x10); };       // guesses
struct TextureShift { float scroll[2], scrollStart[2], scrollRandom[2], scale[2], scaleStart[2], scaleRandom[2], rotate, rotateStart, rotateRandom, p3c, divide[2], p48[2]; };       // 0x50 bytes: 0, 0x18, 0x30, 0x40
struct EmitterUniforms {                                                   // the part that is given to the shaders
    u32 particleFlags, fieldFlags, p8, p0c;                                // 0
    int color0Count, alpha0Count, color1Count, alpha1Count, scaleCount, parameterCount; UNKNOWN(28, 0x30);    // 0x10
    float loopTime[5], loopRandom[5]; UNKNOWN(58, 0x70);                   // 0x30, 0x44
    float airResist; UNKNOWN(74, 0x90);                                    // 0x70
    float waveAmplitude[2], waveCycle[2], wavePhaseRandom[2], wavePhase[2];   // 0x90
    UNKNOWN(b0, 0x270); TextureShift textureShift[3];                      // 0x270
    float colorScale; UNKNOWN(364, 0x370);                                 // 0x360
    AnimationKey color0[8], alpha0[8], color1[8], alpha1[8]; UNKNOWN(570, 0x5b0); AnimationKey scale[8], parameter[8];   // 0x370, 0x630
    union { util::Float4 rotation[4]; struct { UNKNOWN(6b0, 0x6c0);
    float positionRandom[3], p6cc, velocity[3], resist, velocityRandom[3]; }; }; // 0x6b0, 0x6c0, guesses
};
struct ResEmitter {                                                        // the emitter as it is stored in the file
    union { struct { UNKNOWN(0, 0x110); ResTexturePattern texturePattern[3]; UNKNOWN(2c0, 0x750); }; struct { char unknown0b[0x50]; EmitterUniforms uniforms; }; };        // 0x110, 0x50
    u8 isStoppedByFade, p751, calculationType; u8 followType, p754, isFadeOut, isFadeOutScale; u8 randomSeedType, isDirectionRandom, p759[2], isFadeIn, isFadeInScale, p75d[3];          // 0x750, 0: processor, 1 and 2: graphics chip
    u32 randomSeed; int drawPath, fadeOutTime, fadeInTime; float positionBase[3], positionRandom[3], rotationBase[3], rotationRandom[3], scaleBase[3], color0[4], color1[4]; UNKNOWN(7cc, 0x7d8); u8 inherit[6], inheritAlpha[2], p7e0;      // 0x760, 0x770
    u8 isDrawnFirst, inheritAlphaAlways[2], isPerParticle; float inheritVelocityRate, inheritScaleRate; u8 isOneTime, isWorldGravity, isEmittedByDistance, isWorldDirection; u32 emitStart, emitStartRandom, emitDuration; float emissionRate; int emissionRateRandom, emitInterval, emitIntervalRandom; float positionSpread, gravityScale;                                // 0x7f1
    float gravity[3], emitDistance, emitDistanceMin, emitDistanceMax, emitDistanceMargin; int particleMax;                                 // 0x818
    ResEmitterVolume volume; UNKNOWN(890, 0x89b); u8 p89b; UNKNOWN(89c, 0x8a8); u8 isLifeInfinite, p8a9[3], rotationOrder;                          // 0x838
    u8 mirrorX, mirrorY, mirrorZ, isRotatedX, isRotatedY, isRotated, p8b3, p8b4; UNKNOWN(8b5, 0x8b8);                     // 0x8ad, a guess
    //                                  // 0x753, 0: all, 1: none, 2: position
    int life;                                                              // 0x8b8, a guess
    int lifeRandom; float airResistRandom; UNKNOWN(8c4, 0x8d0); s64 trimmingId;
    u8 loopColor0, loopAlpha0, loopColor1, loopAlpha1, loopScale;          // 0x8d8
    u8 randomColor0, randomAlpha0, randomColor1, randomAlpha1, randomScale;   // 0x8dd
    int loopTimeColor0, loopTimeAlpha0, loopTimeColor1, loopTimeAlpha1, loopTimeScale;   // 0x8e4
    UNKNOWN(8f8, 0x924); int customShaderId; UNKNOWN(928, 0x960); int customActionId; float speed, directionSpeed, direction[3], directionAngle, radialSpeed, speedSpread[3], speedRandom, inheritMovementRate; UNKNOWN(994, 0x99c);      // 0x96c
    u8 colorType[2], alphaType[2];                                         // 0x99c
    float color[2][4];                                                     // 0x9a0
    float particleScale[3], scaleRandom[3]; UNKNOWN(9d8, 0x9e4);         // 0x9cc
    u8 waveAlpha, waveScale, waveScaleY, waveLow : 4, waveType : 4;        // 0x9e4
    UNKNOWN(9e8, 0x9f0); struct { s64 id; UNKNOWN(8, 0x20); } texture[3]; ResTextureSampler textureSampler[3];                // 0xa50
};
struct EmitterResource;
struct Random {                                                            // two places in tables of random vectors, and a random number
    u32 GetU32() { const u32 result = value; value = result * 1103515245 + 12345; return result; }
    float GetFloat() { return GetU32() * (1.0f / 4294967296.0f); }
    int GetS32(int range) { return static_cast<int>(static_cast<u64>(GetU32()) * range >> 32); }
    void Initialize(u32 seed);                                             // 0x1199a90
    Random();                                                              // 0x11997c0
    u16 vectorIndex, normalIndex; u32 value;
};
struct EmitterAnimation { UNKNOWN(0, 0x6c); float speed; UNKNOWN(70, 0x90); float scale[3]; };           // the values of this frame
class Primitive {                                                          // points of a model
public:
    virtual int GetCount() const; virtual void p8(); virtual ptrdiff_t GetStride(int buffer) const; virtual size_t GetSize(int buffer) const; virtual void GetAddress(gfx::detail::GpuAddress* out, int buffer) const; virtual void p28(); virtual int GetBufferCount() const; virtual int GetBufferIndex(int attribute) const; virtual int GetFormat(int attribute) const; virtual void p48(); virtual ptrdiff_t GetOffset(int attribute) const;       // 0x10, 0x30, 0x38, 0x50
    virtual void Draw(gfx::detail::CommandBuffer* commands, int instanceCount, int lod) const; virtual void Draw(gfx::detail::CommandBuffer* commands, int instanceCount, int baseInstance, int lod) const;       // 0x58, 0x60
    UNKNOWN(8, 0x10); int positionCount; UNKNOWN(14, 0x58); const util::Float4 *positions, *normals;     // 0x10, 0x58
};
struct CollisionState { u32 p0; int count; u64 p8, p10, p18; };
struct ParticleArrays { util::Float4 *position, *movement, *oldMovement, *velocity, *random, *p28, *color[2]; util::Float4* matrix[3]; };   // one entry for each particle
inline void LoadParticleMatrix(util::Matrix4x3fType* out, const ParticleArrays& particles, int index) {
    const float a0 = particles.matrix[0][index].x, b0 = particles.matrix[1][index].x, c0 = particles.matrix[2][index].x, a1 = particles.matrix[0][index].y, b1 = particles.matrix[1][index].y, c1 = particles.matrix[2][index].y, a2 = particles.matrix[0][index].z, b2 = particles.matrix[1][index].z, c2 = particles.matrix[2][index].z, a3 = particles.matrix[0][index].w, b3 = particles.matrix[1][index].w, c3 = particles.matrix[2][index].w;
    out->v[0] = vcombine_f32(float32x2_t{ a0, b0 }, float32x2_t{ c0, 0.0f });
    out->v[1] = vcombine_f32(float32x2_t{ a1, b1 }, float32x2_t{ c1, 0.0f });
    out->v[2] = vcombine_f32(float32x2_t{ a2, b2 }, float32x2_t{ c2, 0.0f });
    out->v[3] = vcombine_f32(float32x2_t{ a3, b3 }, float32x2_t{ c3, 0.0f });
}
inline void LoadParticleMatrix(util::Matrix4x3fType* out, const util::Float4* rows0, const util::Float4* rows1, const util::Float4* rows2, int index) {
    const float a0 = rows0[index].x, b0 = rows1[index].x, c0 = rows2[index].x, a1 = rows0[index].y, b1 = rows1[index].y, c1 = rows2[index].y, a2 = rows0[index].z, b2 = rows1[index].z, c2 = rows2[index].z, a3 = rows0[index].w, b3 = rows1[index].w, c3 = rows2[index].w;
    out->v[0] = vcombine_f32(float32x2_t{ a0, b0 }, float32x2_t{ c0, 0.0f });
    out->v[1] = vcombine_f32(float32x2_t{ a1, b1 }, float32x2_t{ c1, 0.0f });
    out->v[2] = vcombine_f32(float32x2_t{ a2, b2 }, float32x2_t{ c2, 0.0f });
    out->v[3] = vcombine_f32(float32x2_t{ a3, b3 }, float32x2_t{ c3, 0.0f });
}
struct CurlNoiseTable {                                                    // directions on a grid of size * size * size points, repeated
    void Calculate(util::Vector3fType* out, float x, float y, float z) const;
    void Get(util::Vector3fType* out, int x, int y, int z) const {
        const int x0 = abs(x) % size, y0 = abs(y) % size, z0 = abs(z) % size;
        const int index = (x0 * size + y0) * size + z0;
        const Value& value = data[index];
        util::VectorSetX(out, value.x / 127.0f); util::VectorSetY(out, value.y / 127.0f); util::VectorSetZ(out, value.z / 127.0f);
    }
    struct Value { s8 x, y, z; };
    int size; const Value* data;
};
struct Emitter;
typedef void (*FieldCallback)(util::Vector3fType* position, util::Vector3fType* velocity, float* killTime, float* life, Emitter* emitter, const ParticleArrays* particles, const void* field, int index);
struct ConstantMemory; struct SortedParticle { float key; int index; }; struct EmitterSet; struct System; struct View; struct DrawArg; typedef void (*DrawPathCallback)(DrawArg* arg); struct EmitterCalculator; struct CallbackSet; struct CustomAction;
struct ParticleProperty { u32 p0, p4; float createTime, life; void *emitterData, *emitterSetData; };   // one entry for each particle, the last two for the code of the game
struct EmitterDynamicUniforms { float32x4_t color[2]; float time, particleCount, p28, p2c, alpha, scale[3], matrix[16], matrixRt[16]; };   // the part of the uniforms that is new in each frame
struct Emitter; struct ParticleRecord { Emitter* child[16]; float p80, life; union { u64 p88[26]; struct { float emitTimer[16], emitRest[16], emitInterval[16]; u8 isEmitted[16]; }; }; };                                 // one for each particle that has children
void* AllocateDynamic(size_t size, size_t alignment, size_t unit); void FreeDelayed(void* p, bool isNow);        // 0x1193d90, 0x1193e00
struct AttributeBuffer {                                                   // vertex data of an emitter, filled from the front
    bool Initialize(struct GpuBuffer* heap, size_t size); void Finalize(); void* Allocate(size_t size);
    void* data; size_t used; struct GpuBuffer* heap; size_t size;
};
struct DynamicPart {                                                       // the points that are new in each frame, seen as in DynamicAttribute
    DynamicPart();                                                         // 0x11afc80
    void* memory; size_t used; struct GpuBuffer* buffer; size_t total; union { gfx::detail::GpuAddress address[5]; }; size_t size; int count;
};
struct Emitter {                                                           // a guess
    Emitter();
    u8 isChild, p1, isEmitting, isVisible, hasLiveChild, isFinished, isFailed, p7, p8, p9, isCalculated, pb; int childParticleCount;   // 0
    int groupId, createIndex, handle, p1c, childIndex, particleMax;        // 0x10
    int particleCount, aliveCount, p30, p34, emitIndex, frame; u32 viewMask;          // 0x28, 0x38
    float time, time48, step;                             // 0x44, 0x4c
    float p50, emitTimer, emitRest, emitInterval, emissionRate[4], fade, fadeIn;           // 0x5c, 0x60, 0x70
    EmitterSet* set;                                                       // 0x78
    Emitter *next, *previous, *nextComputeJob; EmitterCalculator* calculator;          // 0x80, 0x98
    const ResEmitter* resource;                                            // 0xa0
    Random random;                                                         // 0xa8
    union { CollisionState* collisionStates; ParticleProperty* properties; };         // 0xb0
    struct ParticleRecord* records; ParticleArrays* current; ParticleArrays particleBuffers[3];   // 0xc0, 0xc8
    ParticleArrays particles;                                              // 0x1d0
    void* particleBuffer; int particleCapacity, nextIndex;                             // 0x228
    const EmitterResource* data;                                           // 0x238
    const EmitterResource* childResources[16];                             // 0x240
    util::Matrix4x3fType animationMatrix, animationMatrixRt;               // 0x2c0, 0x300
    util::Matrix4x3fType matrix, matrixRt;                                 // 0x340, 0x380
    float32x4_t position, movement;                                            // 0x3c0
    const CallbackSet *customAction, *customShader, *plugin;               // 0x3e0
    void (*drawCallback)(DrawArg* arg); int drawPath; UNKNOWN(404, 0x418); struct StripeList* stripes; float32x4_t color[2];        // 0x3f8, 0x420
    Emitter *firstChild[16], *lastChild[16]; UNKNOWN(540, 0x548); Emitter* parent;    // 0x440, 0x4c0, 0x548
    int parentIndex, parentParticle, p558; float parentLife, p560, parentTime; void *p568, *p570, *p578, *p580, *p588; float32x4_t p590; void *p5a0, *p5a8, *p5b0, *p5b8;   // 0x550
    float32x4_t p5c0, parentMovement; u8 hasCallback; u32 p5e4; const float32x4_t *birthPosition, *birthVelocity; int parentParticleIndex; u8 isFading; UNKNOWN(5fd, 0x600); union { struct { util::Float3 values[14]; bool isFinished[14]; } animation; struct { float animatedScale[3], animatedRotation[3], animatedPosition[3], animatedColor0[3], animatedColor1[3]; float animatedEmissionRate; UNKNOWN(640, 0x648); float animatedLife; UNKNOWN(64c, 0x654); float animatedAlpha0; UNKNOWN(658, 0x660); float animatedAlpha1; UNKNOWN(664, 0x66c); float animatedSpeed; UNKNOWN(670, 0x678); float directionSpeed; UNKNOWN(67c, 0x684); float particleScale[3]; float animatedFormScale[3];   // 0x5e0, 0x5fc, 0x600
    float gravity; }; }; int lastIndex; bool isFull, isWaiting; UNKNOWN(6be, 0x6c0); EmitterDynamicUniforms* uniforms[3]; struct ConstantMemory* dynamicMemory;                                    // 0x69c
    AttributeBuffer buffers; struct GpuBuffer* gpuBuffer;                  // 0x6e0, 0x700
    AttributeBuffer attributes[5]; DynamicPart dynamic; struct DynamicHeap { virtual ~DynamicHeap() { ; } virtual void* Allocate(size_t size, size_t alignment) { void* p = AllocateDynamic(size, alignment, 0x100); if (p == nullptr) { return nullptr; } total += (size + 0xff) & ~static_cast<size_t>(0xff); ++count; return p; } virtual void Free(void* p) { if (p != nullptr) { --count; FreeDelayed(p, true); } } size_t total; int count; } dynamicHeap;          // 0x708, 0x7c0, 0x830
    bool Initialize(void* heap, EmitterSet* set, EmitterResource* resource, int particleMax, void* user, Emitter* parent);         // 0x118f5d0
    void Finalize(void* heap, bool isCalled); bool CreateParticles(void* heap, Emitter* parent); int GetParticleMax(const Emitter* parent) const;   // 0x1190990, 0x118f860, 0x1190430
    bool SelectBuffer(int index); bool IsDrawnFirst() const; bool IsDrawnLast() const; void SetDrawPath(int path);        // 0x1190b00, 0x1190b80, 0x1190c10, 0x1190ca0, guesses
    bool CreateAttribute(int index, size_t size); bool CreateDynamicAttribute(int count, size_t size); void CalculateEmissionRate(float* rate);        // 0x11903c0, 0x1190410
    void CalculateRandomMatrix(); bool IsFinished() const;                       // 0x1190a80, 0x1190650, 0x1190cb0
};
struct ResAnimation { u32 enable; int loop; u32 random; int count, loopTime; AnimationKey keys[8]; };
struct ResEmitterAnimation { u8 p0, isLoop, p2, p3; int count, p8; AnimationKey keys[8]; };       // a guess
struct ResFieldRandom {                                                    // a moving noise that pushes the particles
    u8 unify, detail, airResist;                                           // 0
    util::Float3 power;                                                    // 4
    int period; float speed, range;                                        // 0x10
    float amplitude[4], length[4];                                         // 0x1c
    ResAnimation animation;                                                // 0x3c
};
struct ResFieldMagnet { u8 followEmitter, axis[3]; float power, position[3]; ResAnimation animation; };        // 0x14
struct ResFieldSpin { float angle; int axis; float diffusion; ResAnimation angleAnimation, diffusionAnimation; };   // 0xc, 0xa0
struct ResFieldCollision { u8 type, isWorld; float y, bounce; int count; float friction; };
struct ResFieldConvergence { u8 type; float position[3], power; ResAnimation animation; };                      // 0x14
struct ResFieldAddPosition { u8 isWorld; util::Float3 add; ResAnimation animation; };                           // 0x10
struct ResFieldRandomSimple { util::Float3 power; int interval; ResAnimation animation; };                      // 0x10
struct ResFieldCurlNoise { u8 isSmooth : 1, b0 : 7; struct { u8 isRandomOffset : 1, b : 7; }; u8 isWorld; util::Float3 speed, influence; float scale, offset; };
struct ConstantMemory {                                                    // a piece of memory for constants, filled from the front
    ConstantMemory() : isReady(false), offset(0), data(nullptr) {}
    size_t GetOffset() const { return offset; }
    void* Allocate(size_t n) { const size_t next = offset + util::AlignUp(n, alignment); if (next > size) { return nullptr; } void* p = static_cast<u8*>(data) + offset; offset = next; return p; }
    void GetGpuAddress(gfx::detail::GpuAddress* out, const void* p) const { *out = address; out->data = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - reinterpret_cast<uintptr_t>(data) + reinterpret_cast<uintptr_t>(out->data)); }
    void* Map(ptrdiff_t place) const { return static_cast<u8*>(buffer.Map()) + place; } void Unmap(ptrdiff_t place, size_t n) const { buffer.FlushMappedRange(place, n); buffer.Unmap(); }
    void Reserve(size_t n) { const size_t end = offset + ((n + alignment - 1) & ~(alignment - 1)); if (end <= size) { offset = end; } }
    gfx::detail::Buffer buffer; size_t size; bool isReady; gfx::detail::MemoryPool pool; void* memory; size_t memorySize, alignment; gfx::detail::GpuAddress address; size_t offset; void* data;
    bool Initialize(gfx::detail::Device* device, struct Heap* heap, u32 access, size_t size); void Finalize(gfx::detail::Device* device, struct Heap* heap);        // 0x11afae0, 0x11afc10
             // 0x48, 0x50, 0x58, 0x188, 0x190, 0x1a0
};
struct TemporaryBuffer {                                                   // constants of one frame, two or three buffers in turn, 0x548 bytes
    TemporaryBuffer() { Clear(); } void Clear();                           // 0x11af1e0
    bool Initialize(gfx::detail::Device* device, size_t size, int bufferCount); void Finalize(gfx::detail::Device* device); void Swap(); void* Allocate(gfx::detail::GpuAddress* out, size_t size); void Flush();        // 0x11af0c0, 0x11af200, 0x11af270, 0x11af320, 0x11af440
    int index, bufferCount; size_t usedMax, used[3], size; bool isReady; ConstantMemory memory[3];       // 0, 8, 0x10, 0x28, 0x30, 0x38
};
struct BlendState { BlendState(); u64 data[5]; }; struct DepthStencilState { DepthStencilState(); u32 data[7]; }; struct RasterizerState { RasterizerState(); u32 data[12]; }; struct VertexState { VertexState(); u64 data[4]; };      // 0x1146450, 0x11466b0, 0x1146240, 0x1146900, guesses
struct Slot { Slot() : value(-1) {} s64 value; };
struct TextureSlot; struct ResourceData;
struct ShaderSlots { UNKNOWN(0, 8); const gfx::detail::Shader* shader; UNKNOWN(10, 0x124); int viewVertex, viewPixel, staticVertex, staticPixel, dynamicVertex, dynamicPixel, p13c, p140, pluginVertex, pluginPixel, vertexUniform, pixelUniform; };     // where the shader wants its data, -1: nowhere
struct EmitterResource {
    u8 p0, p1, p2, hasField; u8 isChild; int p8; const ResEmitter* emitter; const EmitterUniforms* uniforms;
    ConstantMemory* memory; ptrdiff_t uniformOffset, pluginOffset, customShaderOffset, fieldOffset; Slot textures[3]; const void* p60[3]; const Primitive* trimming;       // 0x20, 0x78
    const Primitive* primitive; int childCount; EmitterResource* children[16]; EmitterResource* next; UNKNOWN(118, 0x120);    // 0x80
    BlendState blend; DepthStencilState depthStencil; RasterizerState rasterizer; UNKNOWN(194, 0x1c0); util::Matrix4x3fType matrix, matrixRt; bool isFirst; UNKNOWN(241, 0x248);   // 0x120
    const ResFieldRandom* fieldRandom;                                     // 0x248
    const ResFieldRandomSimple* fieldRandomSimple; const ResFieldMagnet* fieldMagnet; const ResFieldSpin* fieldSpin; const ResFieldCollision* fieldCollision;   // 0x250
    const ResFieldConvergence* fieldConvergence; const ResFieldAddPosition* fieldAddPosition; const void* fieldCurlNoise; const void* fieldCustom;   // 0x270
    union { const struct ResEmitterAnimation* animations[14]; struct { const void* p290[5]; const struct ResEmitterAnimation *emissionAnimation, *lifeAnimation; const void* p2c8[7]; }; };                         // 0x2b8
    const void* customShaderData; size_t customShaderSize; const void *customActionData, *p318; union { float rotation[3]; util::Vector3fType rotationVector; }; int pluginType; const void* pluginData;   // 0x300, 0x330
    const ShaderSlots* shaders[4]; void* p360; size_t vertexStateSize; VertexState vertex; int p390[5], positionSlot, movementSlot, oldMovementSlot, velocitySlot, randomSlot, p28Slot, colorSlot[2], matrixSlot[3], p3d0;                    // 0x340
    EmitterResource(); bool ReserveConstants(ConstantMemory* memory); void ReadBlocks(struct ResBlock* emitterBlock);
    bool InitializeVertexState(gfx::detail::Device* device);               // 0x1189220
    void InitializeStates(void* heap); void FinalizeStates(void* heap); void FinalizeUniforms(void* heap); void InitializeUniforms(ResourceData* file); bool BindShaders(ResourceData* file);      // 0x11890f0, 0x1189e50, 0x1189d20
    // 0x1188f70, 0x1189120, 0x118b4b0
};
void CalculateKeyAnimation(const void* system, util::Float3* out, const AnimationKey* keys, int count, float random, float time, float loopTime, float loopRandom, float life);   // 0x11945a0
// The functions of the game that are called for an emitter. Eight for its own actions, nine for shaders, the rest for the parts of the library that draw something else.
struct ParticleRemoveArg {
    ParticleRemoveArg(Emitter* e, float t, float l, int i) : emitterData(nullptr), emitterSetData(nullptr), emitter(e), time(t), life(l), index(i) {}
    void *emitterData, *emitterSetData; Emitter* emitter; float time, life; int index;
};
struct DrawArg {
    gfx::detail::CommandBuffer* commands; Emitter* emitter; u32 shaderKind; void* user; bool isComputed; View* view;       // shaderKind 3: none
    const ShaderSlots* GetShader() const;                                  // 0x1187490
};
typedef bool (*DrawArgCallback)(DrawArg* arg); bool SetRenderStates(DrawArg* arg); typedef bool (*EmitterCallback)(Emitter** arg); typedef void (*ParticleRemoveCallback)(ParticleRemoveArg* arg);
struct CallbackSet { CallbackSet() { memset(this, 0, sizeof(*this)); } void* p0; EmitterCallback initialize; void* p10; EmitterCallback updateMatrices; void* p20[4]; ParticleRemoveCallback removeParticle; void* calculateParticle; DrawArgCallback setRenderState; };    // 8, 0x40, 0x50
struct Statistics {                                                        // what one frame has cost
    int emitterSetCount, emitterCount, calculatedCount, childCount, particleCount[3], emitterCountOf[3], stripeCount[2], pluginCount; UNKNOWN(34, 0x38); size_t constantSize, bufferSize;     // 0, 0x10, 0x1c, 0x28, 0x38
    void Clear() { pluginCount = 0; stripeCount[0] = stripeCount[1] = 0; emitterCountOf[0] = emitterCountOf[1] = emitterCountOf[2] = 0; particleCount[0] = particleCount[1] = particleCount[2] = 0; emitterSetCount = 0; emitterCount = 0; calculatedCount = 0; childCount = 0; constantSize = 0; bufferSize = 0; }
    void Add(Emitter* emitter);                                            // 0x1188de0
};
struct ViewUniforms { UNKNOWN(0, 0xc0); util::Float4 inverseView[4]; UNKNOWN(100, 0x110); float position[3]; };        // what the camera gives to the shaders, 0xc0, 0x110
struct View { int index; const ViewUniforms* uniforms; u32 mask; int kind; void *p18, *p20; const gfx::detail::GpuAddress* address; TemporaryBuffer* memory; void* p38; };                     // 0x10
struct EmitterDrawArg { gfx::detail::CommandBuffer* commands; System* system; void* p10; Emitter* emitter; u8 p20; int viewKind; void* user; int resourceId; bool isCached; View* view;
    EmitterDrawArg(gfx::detail::CommandBuffer* c, System* s, void* p, Emitter* e, u8 q, int k, void* u, int r, bool i, View* v) { commands = c; system = s; p10 = p; emitter = e; p20 = q; viewKind = k; isCached = i; user = u; resourceId = r; view = v; }
};
struct EmitterFilterArg { Emitter* emitter; void* user; };
typedef bool (*EmitterFilter)(EmitterFilterArg* arg); typedef void (*EmitterDrawCallback)(EmitterDrawArg* arg); typedef int (*EmitterCalculateCallback)(Emitter** arg);
struct EmitterSetArg { System* system; EmitterSet* set; }; typedef void (*EmitterSetCallback)(EmitterSetArg* arg);
struct ResBlock { u32 tag, size, child, next, first, data; };             // a piece of the file, the offsets are counted from here, 0xffffffff: none
struct ResEmitterSet { UNKNOWN(0, 0x50); int emitterCount; };
struct EmitterSetData { int emitterCount, resourceCount; ResBlock* block; const struct ResEmitterSet* info; EmitterResource *first, *resources; u8 isDrawnAlways, p29, p2a; UNKNOWN(2b, 0x30); const char* name; };        // 0x38 bytes
struct Heap { virtual ~Heap() {} virtual void* Allocate(size_t size, size_t alignment) = 0; virtual void Free(void* p) = 0; };
struct TrackedHeap : Heap { TrackedHeap() : heap(nullptr), total(0), count(0) {}                                                // counts what it gives out
    void* Allocate(size_t size, size_t alignment) override { void* p = heap->Allocate(size, alignment); total += size; ++count; return p; }
    void Free(void* p) override { --count; heap->Free(p); }
    Heap* heap; size_t total; int count;
};
struct ShaderProgramData { ShaderProgramData() { memset(slots, 0xff, sizeof(slots)); } u8 isValid; UNKNOWN(1, 0x124); int slots[22]; UNKNOWN(17c, 0x180); void Finalize(); void Clear(); bool SetProgram(gfx::ResShaderVariation* variation, u32 codeType); void FindSlots(); void FindMoreSlots(); };     // 0x119caf0, 0x119cb50, 0x119cb60, 0x119cb90, 0x119ce50
struct GraphicsShaders { GraphicsShaders();                                // 0x119d200
                                                 // the shaders of one kind, 0x38 bytes
    u8 isValid; const gfx::ResShaderContainer* container; u32 codeType; gfx::detail::Device* device; ShaderProgramData* programs; void* buffer; int count;     // 0, 8, 0x10, 0x18, 0x20, 0x28, 0x30
    void Initialize(gfx::detail::Device* device, Heap* heap, gfx::ResShaderContainer* container, bool isBindDelayed); void Finalize(gfx::detail::Device* device, Heap* heap); ShaderProgramData* GetProgram(int index);                // 0x119d220, 0x119d450, 0x119d530
};
struct ComputeProgramData { ComputeProgramData() : shader(nullptr) {} void SetShader(const gfx::detail::Shader* shader); const gfx::detail::Shader* shader; UNKNOWN(8, 0x40); };     // 0x119c970
struct ComputeShaders { ComputeShaders(); void Initialize(gfx::detail::Device* device, Heap* heap, gfx::ResShaderContainer* container); void Finalize(gfx::detail::Device* device, Heap* heap); u8 isValid; const gfx::ResShaderContainer* container; u32 codeType; ComputeProgramData* programs; void* buffer; int count; };      // 0x119d680, 0x119d870
struct TextureName { s64 id; u32 next; u32 pc; char name[1]; };            // 0, 8, 0x10
struct ConstantMemory;
class FilePrimitive {                                                      // points of a model in the effect file, 0x98 bytes
public:
    FilePrimitive() : isReady(false) { memset(&bufferCount, 0, 76); }
    static size_t GetSize(const ResBlock* block); bool Initialize(ConstantMemory* memory, const ResBlock* block); bool InitializeBuffers(ConstantMemory* memory, s64 id, int indexCount, int count, const void* positions, const void* normals, const void* tangents, const void* colors, const void* uvs, const void* indices);        // 0x119c130, 0x119c1e0, 0x119c270
    virtual int GetCount() const;
    bool isReady; u32 bufferCount; int count, indexCount; s64 id; size_t stride, vertexSize, indexSize; gfx::detail::GpuAddress vertices, indices; const float *positions, *normals; const void *indexData, *p70; size_t offsets[4];       // 8, 0xc, 0x18, 0x38, 0x58, 0x78
};
class ModelPrimitive {                                                     // points of a model in a model file, 0x90 bytes
public:
    ModelPrimitive() { memset(&shape, 0, 16); isReady = false; }
    bool Initialize(g3d::ResModel* model, const TextureName* name);        // 0x119c5e0
    void Draw(gfx::detail::CommandBuffer* commands, int instanceCount, int lod) const; void Draw(gfx::detail::CommandBuffer* commands, int instanceCount, int baseInstance, int lod) const;     // 0x119c090, 0x119c0e0
    virtual int GetCount() const;
    bool isReady; g3d::ResModel* model; const g3d::ResVertex* vertex; const g3d::ResShape* drawShape; const g3d::ResMesh* mesh; void *shape, *p38; int format[5], bufferIndex[5]; s64 offset[5];       // 8, 0x20, 0x30
};
struct SizeCounter { size_t total, alignment; void Add(size_t n) { total += (n + alignment - 1) & ~(alignment - 1); } };
struct ResourceData {                                                      // one loaded file
    ResourceData(gfx::detail::Device* device, Heap* heap, void* file, gfx::detail::MemoryPool* pool, ptrdiff_t offset, u64 p, int id, System* system, bool isBindDelayed, ResourceData* parent); void Load(ResBlock* first);        // 0x1199d10, 0x1199fa0
    virtual ~ResourceData();                                               // 0x119a4f0, 0x119a840
    int GetEmitterCount(int id) const { const EmitterSetData* d = nullptr; if (setCount > id) { d = replacedSets[id]; if (d == nullptr) { d = &sets[id]; } } return d == nullptr ? 0 : d->emitterCount; }
    void Finalize(Heap* heap); void InitializeTextures(ResBlock* block); void ReadEmitterSets(ResBlock* block, SizeCounter* sizes); void ReadEmitterSet(EmitterSetData* set, SizeCounter* sizes); void ReadPrimitives(ResBlock* block); void ReadModels(ResBlock* block); void ReadShaders(ResBlock* block);    // 0x119a550, 0x119a8b0, 0x119aff0, 0x119b6e0, 0x119aa50, 0x119acf0, 0x119ae90
    void BindEmitter(EmitterResource* emitter); typedef bool (*TextureCallback)(gfx::detail::DescriptorSlot* out, const char* name, void* user); void BindTextures(TextureCallback callback, void* user);     // 0x119b1d0, 0x119b320
    bool FindTexture(Slot* out, s64 id); const Primitive* FindPrimitive(s64 id);      // 0x119b480, 0x119bb20
    bool isBindDelayed; u8 isReady; void* heap; gfx::detail::MemoryPool* pool; ptrdiff_t p20, poolOffset; u64 p30; System* system; u8* file; int id, setCount, emitterCount; EmitterSetData* sets; EmitterSetData** replacedSets;       // 8, 0x10, 0x40, 0x4c, 0x58
    int primitiveCount; void* primitiveBuffer; FilePrimitive* primitives; int modelCount; void* modelBuffer; ModelPrimitive* models; g3d::ResFile* modelFile; int textureCount; gfx::ResTextureFile* textureFile; const TextureName *textureNames, *modelNames; size_t emitterDataSize, textureDataSize, shaderDataSize, computeDataSize, primitiveDataSize, modelDataSize;    // 0x68, 0x78, 0xa0, 0xb0, 0xc0
    ConstantMemory constantMemory, dynamicMemory;                          // 0xf0, 0x2a0
    TrackedHeap trackedHeap; size_t usedSizes[7]; ResourceData* parent; gfx::ResShaderFile* shaderFile; u64 p4b8; GraphicsShaders graphicsShaders; gfx::ResShaderFile* computeFile; u64 p500; ComputeShaders computeShaders; void* p538;       // 0x450, 0x4a8
};
struct StripeHistory { util::Vector4fType position; util::Vector3fType side, normal; StripeHistory *next, *previous; };       // 0x40 bytes, 0x30, 0x38: a ring
struct StripeOption { u32 option, option2; u32 p8[2]; };
struct Stripe { util::Vector4fType color[2], random; util::Vector3fType p30, p40; StripeHistory *history, *newest, *oldest; Stripe* next; int historyCount, index, count; float time, life; u8 isUsed; UNKNOWN(85, 0x88); float lastTime; UNKNOWN(8c, 0x90); };  // a line that is drawn behind a particle
struct StripeVertex; struct ResStripe { int type, isWorld, drawType, rateType; float divideCount, historyMax; UNKNOWN(18, 0x1c); u32 option, option2; UNKNOWN(24, 0x28); float smooth; };       // 0x10, 0x1c, 0x28, guesses
struct StripeList { const StripeOption& GetOption() const { return *reinterpret_cast<const StripeOption*>(this); } u32 option, option2; void* p8; bool hasBuffer; Stripe* volatile first; int vertexMax, vertexCount, stripeMax, stripeIndex, emissionRate, life, bufferIndex; };       // 0x10, 0x18, 0x20, guesses
struct StripeSystem {                                                      // all lines, 0x38 bytes
    StripeSystem(System* s, Heap* h, int b, int m); virtual ~StripeSystem();
    System* system; Heap* heap; int bufferCount, stripeMax; size_t size; int p28, activeCount; void* stripes; static StripeSystem* s_Instance;
    static void Initialize(Heap* heap, System* system, int bufferCount, int stripeMax); Stripe* AllocateStripe(Emitter* emitter); void Calculate(ParticleRemoveArg* arg, Stripe* stripe);        // 0x119e200
    void Free(Emitter* e, Stripe* stripe); void CalculateFree(Emitter* e);  // 0x119f3b0
    void CalculateDividedParts(Stripe* stripe, const ResStripe* r, StripeVertex* vertices, float total, float scale);         // 0x119e430
    bool CreateVertexBuffer(Emitter* e); static void Draw(gfx::detail::CommandBuffer* commands, System* system, Emitter* emitter, u32 kind, void* user, View* view);        // 0x119e040, 0x119e9a0
};
struct GpuBuffer {
    virtual ~GpuBuffer() {}
    struct Block { Block() { delay = 2; address = nullptr; size = 0; } int delay; char* address; size_t size; util::IntrusiveListNode link, waitLink; };                // 0x38 bytes
    struct InitializeArg { gfx::detail::Device* device; u32 poolFlags, bufferAccess; void* blockMemory; size_t blockMemorySize; char* memory; size_t size; };
    typedef util::IntrusiveList<Block, 0x18> UsedList; typedef util::IntrusiveList<Block, 0x28> WaitList;
    GpuBuffer() { blocks = nullptr; memory = nullptr; usedCount = 0; freeBlock = nullptr; }
    bool Initialize(const InitializeArg& arg); void Finalize(gfx::detail::Device* device); void* Allocate(ptrdiff_t size, size_t alignment); void Free(void* address, bool isNow); void Update();
    void GetGpuAddress(gfx::detail::GpuAddress* out, const void* p) const { *out = address; out->data = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - reinterpret_cast<uintptr_t>(memory) + reinterpret_cast<uintptr_t>(out->data)); }
    Block* GetFreeBlock() {
        if (freeBlock == nullptr) {
            const int index = lastBlock + 1 == capacity ? 0 : lastBlock + 1; lastBlock = index;
            if (blocks[index].address == nullptr) { freeBlock = &blocks[index]; }
            else { for (int i = 0; i < capacity; ++i) { if (blocks[i].address == nullptr) { freeBlock = &blocks[i]; lastBlock = i; break; } } }
        }
        return freeBlock;
    }
    void Release(void* address) {
        for (auto it = used.begin(); it != used.end();) { auto c = it++; if (c->address == address) { c->address = nullptr; allocatedSize -= c->size; used.erase(c); freeBlock = &*c; --usedCount; return; } }
    }
    gfx::detail::Buffer buffer; gfx::detail::MemoryPool pool; char* memory; size_t size;             // 8, 0x50, 0x170
    UsedList used; WaitList waiting; int delay; Block* blocks; int usedCount, capacity; size_t allocatedSize; int lastBlock; size_t alignment; Block* freeBlock; gfx::detail::GpuAddress address;   // 0x180
};
inline bool AttributeBuffer::Initialize(GpuBuffer* h, size_t n) { heap = h; size = n; data = heap->Allocate(n, heap->alignment); if (data == nullptr) { return false; } used = 0; return true; }
inline void AttributeBuffer::Finalize() { if (data != nullptr) { heap->Free(data, false); data = nullptr; } }
inline void* AttributeBuffer::Allocate(size_t n) { const size_t next = util::AlignUp(n, heap->alignment) + used; if (next > size) { return nullptr; } void* p = static_cast<u8*>(data) + used; used = next; return p; }
struct DynamicAttribute {                                                  // points that are new in each frame, one part for each buffer, 0x80 bytes
    bool Create(GpuBuffer* buffer, int count, size_t size);                 // 0x11afca0
    void* Allocate(size_t n) { const size_t next = util::AlignUp(n, buffer->alignment) + used; if (next > total) { return nullptr; } void* p = static_cast<u8*>(memory) + used; used = next; return p; }
    void* memory; size_t used; GpuBuffer* buffer; size_t total; gfx::detail::GpuAddress address[3]; void* pointers[3]; UNKNOWN(68, 0x70); size_t size; int count;        // 0, 8, 0x10, 0x18, 0x20, 0x50, 0x70, 0x78
};
struct SortEntry { EmitterSet* set; u32 key; };
struct RenderView {                                                        // what is drawn from one camera, 0x9e8 bytes
    u32 setMask, usedDrawPaths, drawPathMask[64]; int kind; UNKNOWN(10c, 0x110); TemporaryBuffer buffer; util::Float4 matrix[20]; gfx::detail::GpuAddress address; void *p7a8, *p7b0; u32 viewMask[64], mask2[64]; const ShaderSlots* shader; int state; SortEntry* entries; int entryCount; UNKNOWN(9d4, 0x9d8); SortedParticle* sortedParticles; bool isMatrixShared; UNKNOWN(9e1, 0x9e8);        // 0x110, 0x658, 0x798, 0x9b8, 0x9c8, guesses
};
struct EmitterSetHandle { EmitterSet* set; int handle; }; struct SystemConfig { UNKNOWN(0, 8); gfx::detail::Device* device; Heap *heap, *dynamicHeap; int emitterMax, setMax, stripeMax, superStripeMax, resourceMax; size_t temporarySize; int sortedParticleMax; bool isReported; int viewCount; bool isDoubleBuffered; UNKNOWN(4d, 0x4f); bool hasCompute; size_t gpuBufferSize; };       // 8, 0x20, 0x38, 0x40, 0x48, 0x50
struct System {
    System(const SystemConfig& config); virtual ~System(); void Swap(); bool CalculateSet(EmitterSet* set, float step, int bufferIndex); void DrawSets(int view, gfx::detail::CommandBuffer* commands, bool isCached, void* user); void RemoveSet(EmitterSet* set); bool CreateSet(EmitterSetHandle* out, int setId, int resourceId, int groupId, int flags, void* user, bool isDelayed);        // 0x11a52e0, 0x11a5c60, 0x11a5f90, 0x11a6430, 0x11a5a90, 0x11a57a0
    virtual void Initialize(Heap* heap, Heap* dynamicHeap, const SystemConfig& config);        // 0x11a4570, 0x11a46c0
    bool SortParticles(SortedParticle** out, int* count, const Emitter* emitter, int type, int view, float time);        // 0x11a6870
    static void Copy18(const RenderView& b, View& a) { a.p18 = b.p7a8; } static void Copy20(const RenderView& b, View& a) { a.p20 = b.p7b0; }
    View* GetView(int view) { if (viewCount <= view) { return nullptr; } viewArgs[view].mask = views[view].setMask; viewArgs[view].kind = views[view].kind; Copy18(views[view], viewArgs[view]); Copy20(views[view], viewArgs[view]); viewArgs[view].address = views[view].isMatrixShared ? nullptr : &views[view].address; return &viewArgs[view]; }
    void SetShader(int view, const ShaderSlots* shader, int state) { views[view].shader = shader; views[view].state = state; } void SetMatrices(int view, const void* matrices); void SortSets(int view, int groupId, u32 drawPathMask); bool SetRenderState(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 kind, void* user, View* view);        // 0x11a6250, 0x11a6300, 0x11a6c50
    int viewCount; RenderView* views; size_t viewSize; View* viewArgs; size_t viewArgSize; UNKNOWN(30, 0x32); u8 isInitialized, p33, p34; u8 hasCompute, isDoubleBuffered; UNKNOWN(37, 0x38); gfx::detail::Device* device; TrackedHeap trackedHeap; int bufferCount, resourceMax, p68, setMax, emitterMax, setIndex, emitterIndex, createdSetCount, freeEmitterCount, frame; u32 calculatedGroups; int stripeMax, superStripeMax; ResourceData** resources; EmitterSet* sets; Emitter* emitters; EmitterSet *firstSet[64], *lastSet[64], *firstDelayedSet[64], *lastDelayedSet[64]; EmitterSet** deletedSets; int deletedSetCount; EmitterCalculator* calculator;        // 0x35, 0x98
    u8 hasCallback[17]; CallbackSet callbacks[17], pluginCallbacks[8]; CallbackSet* GetPluginCallbacks() { return pluginCallbacks; }                         // 0x8c8, 0x8e0
    EmitterSetCallback initializeCallback, finalizeCallback; u32 drawPathBit[8]; DrawPathCallback drawCallback[8]; EmitterDrawCallback emitterDrawCallback; EmitterCalculateCallback emitterCalculateCallback; EmitterFilter emitterFilter; FieldCallback fieldCallback; void* p1208; size_t randomSize, delayedFreeSize, resourceSize, setSize, deletedSetSize, emitterSize, freeEmitterSize, calculatorSize, constantSize, setSortSize;        // 0x1210
     Statistics statistics; Emitter *firstComputeJob, *lastComputeJob; int sortedParticleMax; size_t particleSortSize; void* p12c8[8]; void *p1308, *p1310;        // 0x12b8
    ConstantMemory constantMemory; GpuBuffer gpuBuffer; void *p16b0, *p16b8; os::MutexType mutex, mutex2; u8 isTimeFixed;              // 0x1178, 0x1200
    bool RegisterResource(Heap* heap, void* file, int id, bool isBindDelayed, ResourceData* parent); void AddDeletedSet(EmitterSet* set);                                   // 0x11a5a00
    Emitter* AllocateEmitter(); void FreeEmitter(Emitter* emitter); void AddEmitter(Emitter* emitter);                        // 0x11a56d0, 0x11a5770, 0x11a5760
    DrawPathCallback GetDrawCallback(u64 bit); void DrawEmitter(gfx::detail::CommandBuffer* commands, Emitter* emitter, bool isCached, void* user, View* view); void AddComputeJob(Emitter* emitter);   // 0x11a6720, 0x11a65e0, 0x11a6820
};
struct EmitterSet {
    bool Initialize(int id, int handle, int resourceId, int groupId, int flags, void* user);           // 0x1187a30
    void CreateEmitters();                                                 // 0x1187cd0
    Emitter* CreateEmitter(EmitterResource* resource, int flags, Emitter* parent, int childIndex);     // 0x1187eb0
    bool RemoveEmitters(Emitter* first);                                   // 0x1188120
    void Calculate(float step, int bufferIndex, bool isForced, EmitterCalculateCallback callback);     // 0x11882f0
    int CalculateEmitter(Emitter* emitter, int bufferIndex, bool isForced, EmitterCalculateCallback callback);        // 0x1188570
    void DrawEmitter(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 mask, bool isCached, void* user, View* view, EmitterFilter filter, EmitterDrawCallback draw);     // 0x11887a0
    void Draw(gfx::detail::CommandBuffer* commands, u32 mask, bool isCached, void* user, View* view, EmitterFilter filter, EmitterDrawCallback draw);      // 0x1188910
    bool Finalize(); void RemoveEmitter(Emitter* emitter);                                  // 0x1188ad0
    void SetMatrix(const util::Matrix4x3fType& matrix);                    // 0x1188bf0
    void* heap; u8 isEndless, isPaused, isCalculated, isVisible, isCreated, pd, isManual, isDelayed, alpha; int groupId; u32 isDirty; System* system;       // 0, 8, 0x14, 0x20
    int id, handle, resourceId; u32 randomSeed; int createCount; u32 viewMask, p40; int flags, p48; float step, speed, emissionRate, p58;                 // 0x28, 0x3c, 0x4c
    util::Matrix4x3fType matrix, matrixRt; float32x4_t pe0, p_f0, p100, p110, p120, p130, scaleTotal;          // 0x60, 0xa0, 0xe0
    Emitter *first, *last; Emitter* delayed; int delay, emitterCount, p170, processedCount; Statistics statistics; u64 p1c0; int livingCount; UNKNOWN(1cc, 0x1d0); EmitterSet *next, *previous; void* user; bool IsLinked() const { return next != nullptr || previous != nullptr; }    // 0x150, 0x160, 0x178, 0x1c0
    float p1e8[2]; float32x4_t p1f0; UNKNOWN(200, 0x210); float p210; UNKNOWN(214, 0x220); float32x4_t p220; u32 drawPathMask; UNKNOWN(234, 0x238);     // 0x1e8, 0x230
    const EmitterSetData* data; EmitterSetCallback initializeCallback, finalizeCallback;                          // 0x238
    struct ManualEmission { UNKNOWN(0, 0x50); u64 count; float rate; UNKNOWN(5c, 0x60); }* emissions; int emissionCapacity, emissionCount, p260; u8 hasFadingEmitter, p265;             // 0x250
};

struct ComputeSlots { const gfx::detail::Shader* shader; int p8, dynamic, uniform, field, curlNoise, attributes[8]; };        // 0xc: where the calculating shader wants its data
struct EmitterCalculator {
    struct SamplerInfo { u64 p0; u8 address[4]; float maxLod, lodBias; UNKNOWN(14, 0x20); };   // guesses
    EmitterCalculator(System* system); ~EmitterCalculator(); void CalculateAnimatedMatrix(const Emitter* emitter, util::Matrix4x3fType* out, util::Matrix4x3fType* outRt) const;               // 0x118ba00, 0x118ba70
    bool Calculate(float step, Emitter* emitter, int bufferIndex, bool isPaused, bool isAutomatic, bool isForced);        // 0x118c650
    void BindTextures(gfx::detail::CommandBuffer* commands, Emitter* emitter, const ShaderSlots* shader, View* view); bool Draw(gfx::detail::CommandBuffer* commands, Emitter* emitter, const ShaderSlots* shader, void* user, View* view); bool DispatchParticles(gfx::detail::CommandBuffer* commands, Emitter* emitter, const struct ComputeSlots* shader, int frame, bool isEnabled, void* user, bool isFlushed);        // 0x119fd40, 0x11a05d0, 0x11a00b0
    bool BindUniforms(gfx::detail::CommandBuffer* commands, Emitter* emitter, const ShaderSlots* shader, View* view); bool DrawSorted(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 kind, const Primitive* primitive, View* view);        // 0x119ff50, 0x11a0ad0
    void UpdateMatrices(Emitter* emitter); void CopyParticles(Emitter* emitter); void UpdateUniforms(float step, float emitterStep, Emitter* emitter);     // 0x118c140, 0x118c040, 0x118da70, guesses
    void CalculateParticles(Emitter* emitter);                             // 0x118cf60
    void EmitParticles(float* timer, float* rest, float* interval, void* arg, Emitter* emitter, float step, bool isForced); bool Emit(void* arg, Emitter* emitter, int count, bool isForced, void* emission);
    int CreateParticles(bool* isCreated, Emitter* emitter, int count, bool isForced, const struct ManualEmission* emission); bool CreateParticle(Emitter* emitter, int index, ParticleProperty* property, ParticleRecord* record, ParticleArrays* arrays, int index2, int number, int count, const struct ManualEmission* emission, float random); void InheritParent(Emitter* emitter, int index);        // 0x118e170, 0x118e5b0, 0x118ddb0        // 0x118bd10, 0x118f5c0
    System* system; void *sampler0, *sampler1; SamplerInfo samplerInfo[2];
};
void Log(const char* format, ...); void OutputError(const char* format, ...); void Warning(const char* format, ...); void ReportEmitter(Emitter* emitter, u32 reason);                          // 0x1193dd0, 0x1193dc0
// The wave that is laid over alpha and scale.
inline float CalculateWave(int type, float amplitude, float cycle, float phaseRandom, float phase, float time, const float& random, float other) {
    switch (type) {
    case 0: {
        const float t = (phase + time) / cycle + phaseRandom * random; return 1.0f + amplitude * ((util::CosEst(2.0f * (util::FloatPi * t)) + 1.0f) * -0.5f);
    }
    case 1: { const float t = (phase + time) / cycle + phaseRandom * random; return fabsf(1.0f - amplitude * (t - floorf(t))); }
    case 2: { const float t = (phase + time) / cycle + phaseRandom * random; return fabsf(1.0f - amplitude * (t - floorf(t) < 0.5f ? 1.0f : 0.0f)); }
    }
    return other;
}
} }
}
