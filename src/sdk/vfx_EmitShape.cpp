// nn::vfx: the shapes that give a new particle its place and direction (table 0x1c85d70). Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn {
namespace util {
namespace detail { extern const float FloatUlp; }
struct QuaternionType { float32x4_t v; };
struct TwoVectors { uint8x16x2_t v; };
inline TwoVectors MakeTwo(float32x4_t a, float32x4_t b) { TwoVectors r; r.v.val[0] = vreinterpretq_u8_f32(a); r.v.val[1] = vreinterpretq_u8_f32(b); return r; }
inline float32x2_t PickTwo(const TwoVectors& a, u64 bytes) { return vreinterpret_f32_u8(vqtbl2_u8(a.v, vcreate_u8(bytes))); }
inline float32x2_t LengthSquared(float32x4_t v) { const float32x4_t s = vmulq_f32(v, v); const float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); return vpadd_f32(sum, sum); }
inline bool VectorIsZero(const Vector3fType& a) {
    const uint32x4_t m = vceqzq_f32(a.v); const uint32x2_t both = vand_u32(vget_high_u32(m), vget_low_u32(m));
    return (vget_lane_u32(both, 0) & vget_lane_u32(both, 1)) != 0;
}
inline float32x4_t Normalize(float32x4_t v, float32x2_t squared) {
    const float32x4_t length = vcombine_f32(squared, squared); float32x4_t e = vrsqrteq_f32(length);
    e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length))); e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length)));
    return vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(vmulq_f32(v, e)), vmvnq_u32(vceqzq_f32(length))));
}
inline float32x4_t Normalize(float32x4_t v) {
    const float32x4_t s = vmulq_f32(v, v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum);
    const float32x4_t length = vcombine_f32(sum, sum); float32x4_t e = vrsqrteq_f32(length);
    e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length))); e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length)));
    return vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(vmulq_f32(v, e)), vmvnq_u32(vceqzq_f32(length))));
}
// The turn that brings one direction to another.
inline void QuaternionFromTo(QuaternionType* out, const Vector3fType& from, const Vector3fType& to) {
    const float32x4_t a = from.v, b = to.v;
    const float32x4_t one = vdupq_n_f32(1.0f);
    const float32x4_t a1 = PermuteYZXW(a);
    const float32x4_t b1 = PermuteZXYW(b);
    const float32x4_t first = vmulq_f32(a1, b1);
    const float32x4_t a2 = PermuteZXYW(a);
    const float32x4_t b2 = PermuteYZXW(b);
    const float32x4_t s = vmulq_f32(b, a);
    const float32x4_t cross = vfmsq_f32(first, a2, b2);
    float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s));
    sum = vpadd_f32(sum, sum);
    const float32x4_t dot = vaddq_f32(vcombine_f32(sum, sum), one);
    const float32x4_t twice = vaddq_f32(dot, dot);
    const float32x4_t root = vsqrtq_f32(twice);
    const float32x4_t xyz = vdivq_f32(cross, root);
    const float32x4_t half = vdupq_n_f32(0.5f);
    const float32x4_t w = vmulq_f32(root, half);
    const float32x4_t ulp = vld1q_dup_f32(&detail::FloatUlp);
    const uint32x4_t opposite = vcleq_f32(dot, ulp);
    const float32x4_t q = vcopyq_laneq_f32(xyz, 3, w, 3);
    const float32x4_t turn = float32x4_t{ 1.0f, 0.0f, 0.0f, 0.0f };
    out->v = vbslq_f32(opposite, turn, q);
}
inline float32x2_t SwapLow(float32x4_t v) { const uint8x8_t low = vreinterpret_u8_f32(vget_low_f32(v)); return vreinterpret_f32_u8(vext_u8(low, low, 4)); }
inline void MatrixFromQuaternion(Matrix4x3fType* out, const QuaternionType& quaternion) {
    const float32x4_t q = quaternion.v;
    const float32x4_t v = vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(q), uint32x4_t{ 0xffffffff, 0xffffffff, 0xffffffff, 0 }));
    float32x4_t a = vcombine_f32(SwapLow(v), PickTwo(v, 0x0f0e0d0c03020100)), b = vcombine_f32(PickTwo(v, 0x0b0a09080b0a0908), PickTwo(v, 0x0f0e0d0c07060504));
    float32x4_t c = PermuteYZXW(v);
    float32x4_t d = PermuteZXYW(v);
    a = vmulq_f32(a, a); b = vmulq_f32(b, b);
    c = vmulq_f32(c, v);
    d = vmulq_laneq_f32(d, q, 3);
    a = vaddq_f32(a, a); b = vaddq_f32(b, b);
    c = vaddq_f32(c, c);
    d = vaddq_f32(d, d);

    const float32x4_t diagonal = vsubq_f32(float32x4_t{ 1.0f, 1.0f, 1.0f, 0.0f }, vaddq_f32(b, a));
    const TwoVectors both = MakeTwo(vaddq_f32(d, c), vsubq_f32(c, d));
    const float32x4_t e = vcombine_f32(PickTwo(both, 0x171615140b0a0908), PickTwo(both, 0x1f1e1d1c1f1e1d1c)), f = vcombine_f32(PickTwo(both, 0x1b1a191803020100), PickTwo(both, 0x0706050413121110));
    const TwoVectors df = MakeTwo(diagonal, f), de = MakeTwo(diagonal, e);
    out->v[0] = vcombine_f32(PickTwo(df, 0x1312111003020100), PickTwo(df, 0x0f0e0d0c17161514));
    out->v[1] = vcombine_f32(PickTwo(df, 0x070605041b1a1918), PickTwo(df, 0x0f0e0d0c1f1e1d1c));
    out->v[2] = vcombine_f32(PickTwo(de, 0x1716151413121110), PickTwo(de, 0x0f0e0d0c0b0a0908));
    out->v[3] = vdupq_n_f32(0.0f);
}
}
namespace vfx { namespace detail {
extern util::Float4* g_RandomNormals;                                      // 0x1cd8990, a guess
#define SHAPE(name) bool name(util::Vector3fType* position, util::Vector3fType* direction, Emitter* emitter, int index, int count, const EmitterAnimation* animation, float random)
inline void SetPair(util::Vector3fType* out, float x, float y, float z) { out->v = vcombine_f32(float32x2_t{ x, y }, float32x2_t{ z, 0.0f }); }
inline void SetEach(util::Vector3fType* out, float x, float y, float z) { util::VectorSetX(out, x); util::VectorSetY(out, y); util::VectorSetZ(out, z); }
inline void SetYZ(util::Vector3fType* out, float y, float z) { util::VectorSetY(out, y); util::VectorSetZ(out, z); }
inline float SqrtOrZero(float x) { if (x <= 0.0f) return 0.0f; return sqrtf(x); }
inline float GetStart(const ResEmitterVolume& volume, float random) { return volume.isRandomStart ? util::FloatPi * random * 2.0f : volume.sweepStart; }
inline void RandomNormal(util::Vector3fType* out, Random* random) { out->v = reinterpret_cast<const float32x4_t*>(g_RandomNormals)[random->normalIndex++ & 0x1ff]; }

// 0x1191370 _ZN2nn3vfx6detail9EmitPointEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitPoint) {
    position->v = vdupq_n_f32(0.0f);
    util::Vector3fType normal; RandomNormal(&normal, &emitter->random);
    direction->v = vmulq_n_f32(normal.v, animation->speed);
    return true;
}

// 0x11913b0 _ZN2nn3vfx6detail10EmitCircleEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitCircle) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    const float sweep = volume.sweepLongitude;
    float angle = GetStart(volume, random);
    angle += sweep * emitter->random.GetFloat(); angle -= sweep * 0.5f;
    float sin, cos; util::SinCosEst(&sin, &cos, angle);
    const float sx = volume.radius[0] * animation->scale[0], sz = volume.radius[2] * animation->scale[2];
    SetPair(position, sin * sx, 0.0f, cos * sz);
    SetPair(direction, sin * animation->speed, 0.0f, cos * animation->speed);
    return true;
}

inline int GetDividedIndex(Emitter* emitter, int type, int index, int number) {
    switch (type) {
    case 1: return static_cast<int>(emitter->random.GetFloat() * static_cast<float>(number));
    case 2: { const int result = emitter->emitIndex % number; ++emitter->emitIndex; if (emitter->emitIndex >= number) emitter->emitIndex = 0; return result; }
    }
    return index;
}
// 0x1191590 _ZN2nn3vfx6detail16EmitCircleDivideEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitCircleDivide) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    const float start = GetStart(volume, random);
    int number = volume.circleDivide; const int type = emitter->data->emitter->volume.divideType;
    if (type == 0) number -= static_cast<int>(static_cast<float>(volume.circleDivideRandom) * random * 0.01f * static_cast<float>(static_cast<u32>(number)));
    if (volume.sweepLongitude != util::FloatPi * 2.0f && number > 1) --number;
    index = GetDividedIndex(emitter, type, index, number);
    const float sweep = volume.sweepLongitude; float angle = sweep / static_cast<float>(number) * static_cast<float>(index); angle -= sweep * 0.5f;
    angle += ((emitter->random.GetFloat() - 0.5f) * 2.0f) * volume.surfaceRandom;
    float sin, cos; util::SinCosEst(&sin, &cos, start + angle);
    const float sx = volume.radius[0] * animation->scale[0], sz = volume.radius[2] * animation->scale[2];
    SetPair(position, sin * sx, 0.0f, cos * sz);
    SetPair(direction, sin * animation->speed, 0.0f, cos * animation->speed);
    return true;
}

// 0x1191890 _ZN2nn3vfx6detail14EmitCircleFillEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitCircleFill) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    const float sweep = volume.sweepLongitude;
    float angle = GetStart(volume, random);
    angle += sweep * emitter->random.GetFloat(); angle -= sweep * 0.5f;
    float sin, cos; util::SinCosEst(&sin, &cos, angle);
    const float r = emitter->random.GetFloat(), inner = 1.0f - volume.caliberRatio, inner2 = inner * inner;
    const float radius = SqrtOrZero(r + (1.0f - r) * inner2);
    const float x = sin * radius, z = cos * radius;
    const float rx = volume.radius[0], ax = animation->scale[0], rz = volume.radius[2], az = animation->scale[2], sx = rx * ax, sz = rz * az;
    SetPair(position, x * sx, 0.0f, z * sz);
    util::Vector3fType normal; util::VectorSet(&normal, radius * x, 0.0f, radius * z);
    if (sx > sz) util::VectorSetZ(&normal, util::VectorGetZ(normal) * (sz / sx)); else util::VectorSetX(&normal, util::VectorGetX(normal) * (sx / sz));
    const float32x2_t squared = util::LengthSquared(normal.v);
    if (vget_lane_f32(squared, 0) > 0.0f) normal.v = util::Normalize(normal.v, squared); else util::VectorSet(&normal, 0.0f, 0.0f, 1.0f);
    direction->v = vmulq_n_f32(normal.v, animation->speed);
    return true;
}

// The sine and cosine of an angle within the sweep. 0x1193990
void GetSweepSinCos(const ResEmitterVolume* volume, Random* random, float* sin, float* cos, float sweep, float start);
// OPEN 0x1193990 _ZN2nn3vfx6detail14GetSweepSinCosEPKNS1_16ResEmitterVolumeEPNS1_6RandomEPfS7_ff: same size, registers of the two loads

inline void GetLatitudeAxis(util::Vector3fType* out, int direction) {
    util::VectorSet(out, 0.0f, 0.0f, 0.0f);
    switch (direction) {
    case 0: util::VectorSet(out, 1.0f, 0.0f, 0.0f); break;
    case 1: util::VectorSet(out, -1.0f, 0.0f, 0.0f); break;
    case 2: util::VectorSet(out, 0.0f, 1.0f, 0.0f); break;
    case 3: util::VectorSet(out, 0.0f, -1.0f, 0.0f); break;
    case 4: util::VectorSet(out, 0.0f, 0.0f, 1.0f); break;
    case 5: util::VectorSet(out, 0.0f, 0.0f, -1.0f); break;
    }
}
inline void TurnToLatitudeAxis(util::Vector3fType* normal, int direction) {
    util::Vector3fType axis; GetLatitudeAxis(&axis, direction);
    if (util::VectorGetX(axis) == 0.0f && util::VectorGetY(axis) == 1.0f && util::VectorGetZ(axis) == 0.0f) return;
    util::Vector3fType up; util::VectorSet(&up, 0.0f, 1.0f, 0.0f);
    util::QuaternionType turn; util::QuaternionFromTo(&turn, up, axis);
    util::Matrix4x3fType matrix; util::MatrixFromQuaternion(&matrix, turn);
    util::VectorTransform(normal, *normal, matrix);
}
inline float GetSphereHeight(const ResEmitterVolume& volume, Random* random) {
    if (volume.arcType == 1) { const float range = 1.0f - util::CosEst(volume.sweepLatitude); return -random->GetFloat() * range + 1.0f; }
    return random->GetFloat() * 2.0f - 1.0f;
}
// OPEN 0x1191b70 _ZN2nn3vfx6detail10EmitSphereEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf: same size, the order of the products
SHAPE(EmitSphere) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    util::Vector3fType scale; util::VectorSet(&scale, volume.radius[0] * animation->scale[0], volume.radius[1] * animation->scale[1], volume.radius[2] * animation->scale[2]);
    Random* generator = &emitter->random; float sweep, start;
    if (volume.arcType == 1) { sweep = volume.sweepLatitude; start = GetStart(volume, random); } else { sweep = volume.sweepLongitude; start = GetStart(volume, random); }
    float sin, cos; GetSweepSinCos(&volume, generator, &sin, &cos, sweep, start);
    const float y = GetSphereHeight(volume, &emitter->random), radius = SqrtOrZero(1.0f - y * y);
    util::Vector3fType normal; util::VectorSet(&normal, radius * sin, y, radius * cos);
    if (volume.arcType == 1) TurnToLatitudeAxis(&normal, volume.latitudeDirection);
    position->v = vmulq_f32(scale.v, normal.v);
    direction->v = vmulq_n_f32(normal.v, animation->speed);
    return true;
}

extern const float* const g_SphereTables[]; static const int g_SphereCounts[] = { 2, 3, 4, 6, 8, 12, 20, 32 }; extern const float* const g_SphereTables64[];       // 0x1c85fc8, 0x16ed280, 0x1c86008
__attribute__((always_inline)) inline bool EmitSphereTable(util::Vector3fType* position, util::Vector3fType* direction, const ResEmitterVolume& volume, const util::Vector3fType& scale, const float* points, int index, const EmitterAnimation* animation) {
    util::Vector3fType normal; util::VectorSet(&normal, points[index * 3], points[index * 3 + 1], points[index * 3 + 2]);
    if (!(util::FloatPi - 0.0001f < volume.sweepLatitude) && !(util::CosEst(volume.sweepLatitude) < util::VectorGetY(normal))) return false;
    TurnToLatitudeAxis(&normal, volume.latitudeDirection);
    position->v = vmulq_f32(scale.v, normal.v);
    direction->v = vmulq_n_f32(normal.v, animation->speed);
    return true;
}
// OPEN 0x11920c0 _ZN2nn3vfx6detail16EmitSphereDivideEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf: same size, as 0x1191b70
SHAPE(EmitSphereDivide) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    util::Vector3fType scale; util::VectorSet(&scale, volume.radius[0] * animation->scale[0], volume.radius[1] * animation->scale[1], volume.radius[2] * animation->scale[2]);
    const float* points = g_SphereTables[volume.tableIndex]; const int number = g_SphereCounts[volume.tableIndex];
    index = GetDividedIndex(emitter, emitter->data->emitter->volume.divideType, index, number);
    return EmitSphereTable(position, direction, volume, scale, points, index, animation);
}
// OPEN 0x1192580 _ZN2nn3vfx6detail18EmitSphereDivide64EPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf: same size, as 0x1191b70
SHAPE(EmitSphereDivide64) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    util::Vector3fType scale; util::VectorSet(&scale, volume.radius[0] * animation->scale[0], volume.radius[1] * animation->scale[1], volume.radius[2] * animation->scale[2]);
    const int number = volume.tableIndex64; const float* points = g_SphereTables64[number - 2];
    index = GetDividedIndex(emitter, emitter->data->emitter->volume.divideType, index, number);
    return EmitSphereTable(position, direction, volume, scale, points, index, animation);
}

// OPEN 0x1192a30 _ZN2nn3vfx6detail14EmitSphereFillEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf: same size, as 0x1191b70
SHAPE(EmitSphereFill) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    util::Vector3fType scale; util::VectorSet(&scale, volume.radius[0] * animation->scale[0], volume.radius[1] * animation->scale[1], volume.radius[2] * animation->scale[2]);
    Random* generator = &emitter->random; float sweep, start;
    if (volume.arcType == 1) { sweep = volume.sweepLatitude; start = GetStart(volume, random); } else { sweep = volume.sweepLongitude; start = GetStart(volume, random); }
    float sin, cos; GetSweepSinCos(&volume, generator, &sin, &cos, sweep, start);
    const float y = GetSphereHeight(volume, &emitter->random), radius = SqrtOrZero(1.0f - y * y);
    const float distance = SqrtOrZero(emitter->random.GetFloat()) * volume.caliberRatio + 1.0f - volume.caliberRatio;
    util::Vector3fType normal; util::VectorSet(&normal, radius * sin, y, radius * cos);
    if (volume.arcType == 1) TurnToLatitudeAxis(&normal, volume.latitudeDirection);
    position->v = vmulq_n_f32(vmulq_f32(scale.v, normal.v), distance);
    direction->v = vmulq_n_f32(normal.v, animation->speed);
    return true;
}

// 0x1192ff0 _ZN2nn3vfx6detail12EmitCylinderEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitCylinder) {
    EmitCircle(position, direction, emitter, index, count, animation, random);
    const float sy = emitter->resource->volume.radius[1] * animation->scale[1];
    util::VectorSetY(position, sy * (emitter->random.GetFloat() * 2.0f - 1.0f));
    return true;
}
// 0x1193080 _ZN2nn3vfx6detail16EmitCylinderFillEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitCylinderFill) {
    EmitCircleFill(position, direction, emitter, index, count, animation, random);
    const float sy = emitter->resource->volume.radius[1] * animation->scale[1];
    util::VectorSetY(position, sy * (emitter->random.GetFloat() * 2.0f - 1.0f));
    return true;
}

inline void SetDirection(util::Vector3fType* direction, const util::Vector3fType& position, const EmitterAnimation* animation) {
    util::Vector3fType normal;
    if (util::VectorIsZero(position)) normal.v = vdupq_n_f32(0.0f); else normal.v = util::Normalize(position.v);
    direction->v = vmulq_n_f32(normal.v, animation->speed);
}
// 0x1193110 _ZN2nn3vfx6detail7EmitBoxEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitBox) {
    const u32 side = emitter->random.GetU32();
    const u32 end = emitter->random.GetU32();
    const float rx = emitter->random.GetFloat() * 2.0f - 1.0f;
    const float ry = emitter->random.GetFloat() * 2.0f - 1.0f;
    const float* scale = animation->scale;
    const float rz = emitter->random.GetFloat() * 2.0f - 1.0f;
    const ResEmitterVolume& volume = emitter->resource->volume;
    const u32 third = 0xffffffff / 3, half = 0xffffffff / 2;
    const float sx = volume.radius[0] * scale[0], sy = volume.radius[1] * scale[1], sz = volume.radius[2] * scale[2];
    if (side < third) { util::VectorSetX(position, sx * rx); util::VectorSetY(position, sy * ry); if (end < half) util::VectorSetZ(position, sz); else util::VectorSetZ(position, -sz); }
    else if (side < third * 2) { util::VectorSetX(position, sx * rx); if (end < half) SetYZ(position, sy, sz * rz); else SetYZ(position, -sy, sz * rz); }
    else { if (end < half) SetEach(position, sx, sy * ry, sz * rz); else SetEach(position, -sx, sy * ry, sz * rz); }
    SetDirection(direction, *position, animation);
    return true;
}
// 0x11932c0 _ZN2nn3vfx6detail11EmitBoxFillEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitBoxFill) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    util::Vector3fType scale; util::VectorSet(&scale, volume.radius[0] * animation->scale[0], volume.radius[1] * animation->scale[1], volume.radius[2] * animation->scale[2]);
    float inner = 1.0f - volume.caliberRatio; if (inner == 1.0f) inner = 0.999f;
    const float r = emitter->random.GetFloat();
    const float cube = inner * (inner * inner), part = 1.0f - inner, which = r * (1.0f - cube);
    float x = emitter->random.GetFloat(), y = emitter->random.GetFloat(), z = emitter->random.GetFloat();
    if (which < part) { y = inner + part * y; }
    else if (which < part + inner * part) { x = inner + part * x; y = inner * y; }
    else { x = inner * x; y = inner * y; z = inner + part * z; }
    util::VectorSet(position, x, y, z);
    if (emitter->random.GetFloat() < 0.5f) util::VectorSetX(position, -util::VectorGetX(*position));
    if (emitter->random.GetFloat() < 0.5f) util::VectorSetY(position, -util::VectorGetY(*position));
    if (emitter->random.GetFloat() < 0.5f) util::VectorSetZ(position, -util::VectorGetZ(*position));
    position->v = vmulq_f32(scale.v, position->v);
    SetDirection(direction, *position, animation);
    return true;
}

// 0x11934e0 _ZN2nn3vfx6detail8EmitLineEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitLine) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    const float length = volume.lineLength * animation->scale[2], r = emitter->random.GetFloat();
    SetPair(position, 0.0f, 0.0f, length * r + (length + length * volume.lineCenter) * -0.5f);
    SetPair(direction, 0.0f, 0.0f, animation->speed);
    return true;
}
// 0x1193570 _ZN2nn3vfx6detail14EmitLineDivideEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitLineDivide) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    const float length = volume.lineLength * animation->scale[2];
    int number = volume.lineDivide;
    switch (emitter->data->emitter->volume.divideType) {
    case 0: number -= static_cast<int>(static_cast<float>(volume.lineDivideRandom) * random * 0.01f * static_cast<float>(static_cast<u32>(number))); break;
    case 1: index = static_cast<int>(emitter->random.GetFloat() * static_cast<float>(number)); break;
    case 2: index = emitter->emitIndex % number; ++emitter->emitIndex; if (emitter->emitIndex >= number) emitter->emitIndex = 0; break;
    }
    const int last = number - 1;
    float step = 0.0f, offset = 0.5f; if (last != 0) { step = 1.0f / static_cast<float>(last); offset = 0.0f; }
    SetPair(position, 0.0f, 0.0f, length * (offset + step * static_cast<float>(index)) + (length + length * volume.lineCenter) * -0.5f);
    SetPair(direction, 0.0f, 0.0f, animation->speed);
    return true;
}
// 0x11936a0 _ZN2nn3vfx6detail13EmitRectangleEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitRectangle) {
    const ResEmitterVolume& volume = emitter->resource->volume;
    const float sx = volume.radius[0] * animation->scale[0], sz = volume.radius[2] * animation->scale[2];
    const u32 side = emitter->random.GetU32(), end = emitter->random.GetU32();
    const float rx = emitter->random.GetFloat() * 2.0f - 1.0f, rz = emitter->random.GetFloat() * 2.0f - 1.0f;
    const u32 half = 0xffffffff / 2;
    if (side < half) { util::VectorSetX(position, sx * rx); util::VectorSetY(position, 0.0f); if (end < half) util::VectorSetZ(position, sz); else util::VectorSetZ(position, -sz); }
    else { if (end < half) SetEach(position, sx, 0.0f, sz * rz); else SetEach(position, -sx, 0.0f, sz * rz); }
    SetDirection(direction, *position, animation);
    return true;
}
// 0x11937e0 _ZN2nn3vfx6detail13EmitPrimitiveEPNS_4util12Vector3fTypeES4_PNS1_7EmitterEiiPKNS1_16EmitterAnimationEf
SHAPE(EmitPrimitive) {
    const Primitive* primitive = emitter->data->primitive;
    if (!primitive) return EmitPoint(position, direction, emitter, index, count, animation, random);
    switch (emitter->data->emitter->volume.divideType) {
    case 1: { const float r = emitter->random.GetFloat(); index = static_cast<int>(r * static_cast<float>(primitive->GetCount())); break; }
    case 2: index = emitter->emitIndex % primitive->GetCount(); ++emitter->emitIndex; break;
    }
    util::Vector3fType scale; util::VectorSet(&scale, animation->scale[0], animation->scale[1], animation->scale[2]);
    if (primitive->positionCount >= index) { const util::Float4& p = primitive->positions[index]; util::VectorSet(position, p.x, p.y, p.z); }
    position->v = vmulq_f32(scale.v, position->v);
    if (primitive->normals) { if (primitive->positionCount >= index) { const util::Float4& n = primitive->normals[index]; util::VectorSet(direction, n.x, n.y, n.z); } }
    else direction->v = vdupq_n_f32(0.0f);
    direction->v = vmulq_n_f32(direction->v, animation->speed);
    return true;
}

void GetSweepSinCos(const ResEmitterVolume* volume, Random* random, float* sin, float* cos, float sweep, float start) {
    float angle;
    if (volume->arcType == 1) { angle = random->GetFloat() * util::FloatPi * 2.0f; util::SinCosEst(sin, cos, angle); } else { angle = random->GetFloat() * sweep + start; angle -= sweep * 0.5f; util::SinCosEst(sin, cos, angle); }
}
} } }
