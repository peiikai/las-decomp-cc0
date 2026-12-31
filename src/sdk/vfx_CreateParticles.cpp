// nn::vfx: how an emitter makes new particles. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn {
namespace util {
namespace detail { extern const float FloatUlp; }
struct QuaternionType { float32x4_t v; };
inline float32x2_t LengthSquared(float32x4_t v) { const float32x4_t s = vmulq_f32(v, v); const float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); return vpadd_f32(sum, sum); }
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
inline void MatrixFromScaledQuaternion(Matrix4x3fType* out, const QuaternionType& quaternion) {        // of any length
    const float32x4_t q = quaternion.v; const float s = 2.0f / (vgetq_lane_f32(q, 0) * vgetq_lane_f32(q, 0) + vgetq_lane_f32(q, 1) * vgetq_lane_f32(q, 1) + vgetq_lane_f32(q, 2) * vgetq_lane_f32(q, 2) + vgetq_lane_f32(q, 3) * vgetq_lane_f32(q, 3));
    const float x = s * vgetq_lane_f32(q, 0), y = s * vgetq_lane_f32(q, 1), z = s * vgetq_lane_f32(q, 2);
    const float xw = x * vgetq_lane_f32(q, 3), yw = y * vgetq_lane_f32(q, 3), zw = z * vgetq_lane_f32(q, 3), xx = x * vgetq_lane_f32(q, 0), xy = y * vgetq_lane_f32(q, 0), xz = z * vgetq_lane_f32(q, 0), yy = y * vgetq_lane_f32(q, 1), yz = z * vgetq_lane_f32(q, 1), zz = z * vgetq_lane_f32(q, 2);
    out->v[0] = float32x4_t{ 1.0f - (yy + zz), xy + zw, xz - yw, 0.0f }; out->v[1] = float32x4_t{ xy - zw, 1.0f - (xx + zz), yz + xw, 0.0f }; out->v[2] = float32x4_t{ xz + yw, yz - xw, 1.0f - (xx + yy), 0.0f }; out->v[3] = vdupq_n_f32(0.0f);
}
inline void MatrixIdentity(Matrix4x3fType* out) { out->v[0] = float32x4_t{ 1.0f, 0.0f, 0.0f, 0.0f }; out->v[1] = float32x4_t{ 0.0f, 1.0f, 0.0f, 0.0f }; out->v[2] = float32x4_t{ 0.0f, 0.0f, 1.0f, 0.0f }; out->v[3] = vdupq_n_f32(0.0f); }
}
namespace vfx { namespace detail {
struct ManualEmission { bool hasMatrix; u64 p8; util::Matrix4x3fType matrix; void* user; u64 p58; };                // 0x60 bytes: 0, 0x10, 0x50
struct EmitterAnimation; typedef bool (*EmitShape)(util::Vector3fType* position, util::Vector3fType* direction, Emitter* emitter, int index, int count, const EmitterAnimation* animation, float random);
extern const EmitShape g_EmitShapes[]; extern util::Float4 *g_RandomNormals, *g_RandomVectors;       // 0x1c85d70, 0x1cd8990, guesses
inline float SqrtOrZero(float x) { if (x <= 0.0f) { return 0.0f; } return sqrtf(x); }
inline void StoreParticleMatrix(ParticleArrays* a, int i, const util::Matrix4x3fType& m) {
    a->matrix[0][i].x = vgetq_lane_f32(m.v[0], 0); a->matrix[0][i].y = vgetq_lane_f32(m.v[1], 0); a->matrix[0][i].z = vgetq_lane_f32(m.v[2], 0); a->matrix[0][i].w = vgetq_lane_f32(m.v[3], 0);
    a->matrix[1][i].x = vgetq_lane_f32(m.v[0], 1); a->matrix[1][i].y = vgetq_lane_f32(m.v[1], 1); a->matrix[1][i].z = vgetq_lane_f32(m.v[2], 1); a->matrix[1][i].w = vgetq_lane_f32(m.v[3], 1);
    a->matrix[2][i].x = vgetq_lane_f32(m.v[0], 2); a->matrix[2][i].y = vgetq_lane_f32(m.v[1], 2); a->matrix[2][i].z = vgetq_lane_f32(m.v[2], 2); a->matrix[2][i].w = vgetq_lane_f32(m.v[3], 2);
}
struct ParticleInherit { u8 p0[0x60]; util::Vector3fType rotation, scale; u8 p80[0x10]; util::Vector4fType color[2]; u8 pb0[0x10]; };       // 0x60, 0x70, 0x90
void CalculateScale(const void* system, util::Vector3fType* out, const EmitterResource* resource, const util::Vector3fType& scale, const util::Float4& random, float life, float time);        // 0x1196040
void CalculateParticlePosition(const void* system, util::Vector3fType* out, const EmitterResource* resource, const util::Vector3fType& base, const util::Vector4fType& random, float time);        // 0x1197570
void CalculateParticleColor0(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, const util::Float4& color, const util::Float3& animated, float alpha, float life, float time);       // 0x1196510
void CalculateParticleColor1(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, const util::Float4& color, const util::Float3& animated, float alpha, float life, float time);       // 0x1196d40
inline float32x4_t LoadLanes(const util::Float4* p) { float32x4_t v = vdupq_n_f32(0.0f); v = vld1q_lane_f32(&p->x, v, 0); v = vld1q_lane_f32(&p->y, v, 1); return vld1q_lane_f32(&p->z, v, 2); }
typedef void (*CreateCallback)(ParticleRemoveArg* arg);
inline CreateCallback GetCreateCallback(const CallbackSet* set) { return set != nullptr ? reinterpret_cast<CreateCallback>(set->p20[3]) : nullptr; }
inline int GetDivide(u32 divide, u32 divideRandom, float random) { return divide - static_cast<int>(random * static_cast<float>(divideRandom) * 0.01f * static_cast<float>(divide)); }
inline void SetColumn(float32x4_t* out, float x, float y, float z) { *out = vcombine_f32(float32x2_t{ x, y }, float32x2_t{ z, 0.0f }); }
static inline void LoadFollowMatrix(util::Matrix4x3fType* out, const Emitter* emitter, const ResEmitter* resource, const util::Float4& r0, const util::Float4& r1, const util::Float4& r2) {
    switch (resource->followType) {
    case 0: out->v[1] = emitter->matrix.v[1]; out->v[0] = emitter->matrix.v[0]; out->v[2] = emitter->matrix.v[2]; out->v[3] = emitter->matrix.v[3]; break;
    case 2: { const float a0 = r0.x, b0 = r1.x, c0 = r2.x, a1 = r0.y, b1 = r1.y, c1 = r2.y, a2 = r0.z, b2 = r1.z, c2 = r2.z; SetColumn(&out->v[0], a0, b0, c0); SetColumn(&out->v[1], a1, b1, c1); SetColumn(&out->v[2], a2, b2, c2); const float32x4_t position = emitter->matrix.v[3]; SetColumn(&out->v[3], vgetq_lane_f32(position, 0), vgetq_lane_f32(position, 1), vgetq_lane_f32(position, 2)); break; }
    default: { const float a0 = r0.x, b0 = r1.x, c0 = r2.x, a1 = r0.y, b1 = r1.y, c1 = r2.y, a2 = r0.z, b2 = r1.z, c2 = r2.z, a3 = r0.w, b3 = r1.w, c3 = r2.w; SetColumn(&out->v[0], a0, b0, c0); SetColumn(&out->v[1], a1, b1, c1); SetColumn(&out->v[2], a2, b2, c2); SetColumn(&out->v[3], a3, b3, c3); break; }
    }
}
// 0x118ddb0 _ZN2nn3vfx6detail17EmitterCalculator13InheritParentEPNS1_7EmitterEi
void EmitterCalculator::InheritParent(Emitter* e, int index) {
    ParticleArrays* a = e->current; if (e->resource->calculationType == 0) { a = &e->particles; }
    ParticleInherit out; util::Vector4fType scale, rotation, random; float32x4_t movement; float life, time;
    if (!e->resource->isPerParticle) {
        const Emitter* p = e->parent; const int i = e->parentParticleIndex; const ParticleProperty& property = p->properties[i]; movement = *e->birthVelocity; scale.v = vld1q_f32(&p->particles.velocity[i].x); rotation.v = vld1q_f32(&p->particles.p28[i].x); random.v = vld1q_f32(&p->particles.random[i].x);
        time = p->time - property.createTime - p->step; life = property.life; util::Float4* position = &a->position[index]; const float32x4_t base = util::LoadFloat3(position); util::StoreFloat3(position, vaddq_f32(*e->birthPosition, base));
    } else { movement = e->parentMovement; scale = *reinterpret_cast<const util::Vector4fType*>(&e->p590); rotation = *reinterpret_cast<const util::Vector4fType*>(&e->p5a0); random = *reinterpret_cast<const util::Vector4fType*>(&e->p5b0); time = e->parentTime; life = e->parentLife; }
    if (e->resource->inherit[0]) { const float rate = e->resource->inheritVelocityRate; util::Float4* to = &a->movement[index]; const float32x4_t own = LoadLanes(to); util::StoreFloat3(to, vaddq_f32(vmulq_n_f32(movement, rate), own)); }
    if (e->resource->inherit[1]) {
        CalculateScale(this, &out.scale, e->parent->data, *reinterpret_cast<const util::Vector3fType*>(&scale), reinterpret_cast<const util::Float4&>(random), life, time); const float rate = e->resource->inheritScaleRate; out.scale.v = vmulq_n_f32(out.scale.v, rate);
        a->velocity[index].x = util::VectorGetX(out.scale); a->velocity[index].y = util::VectorGetY(out.scale); a->velocity[index].z = util::VectorGetZ(out.scale);
    }
    if (e->resource->inherit[2]) {
        CalculateParticlePosition(this, &out.rotation, e->parent->data, *reinterpret_cast<const util::Vector3fType*>(&rotation), random, time);
        a->p28[index].x = util::VectorGetX(out.rotation); a->p28[index].y = util::VectorGetY(out.rotation); a->p28[index].z = util::VectorGetZ(out.rotation);
    }
    if (a->color[0] != nullptr && (e->resource->inherit[4] || e->resource->inheritAlpha[0])) {
        const Emitter* p = e->parent; util::Vector3fType color; color.v = util::LoadFloat3(p->animatedColor0);
        CalculateParticleColor0(this, &out.color[0], p->data, reinterpret_cast<const util::Float4&>(random), *reinterpret_cast<const util::Float4*>(&p->color[0]), *reinterpret_cast<const util::Float3*>(&color), p->animatedAlpha0, life, time);
        if (e->resource->inherit[4]) { a->color[0][index].x = util::VectorGetX(out.color[0]); a->color[0][index].y = util::VectorGetY(out.color[0]); a->color[0][index].z = util::VectorGetZ(out.color[0]); }
        if (e->resource->inheritAlpha[0]) { a->color[0][index].w = util::VectorGetW(out.color[0]); }
    }
    if (a->color[1] != nullptr && (e->resource->inherit[5] || e->resource->inheritAlpha[1])) {
        const Emitter* p = e->parent; util::Vector3fType color; color.v = util::LoadFloat3(p->animatedColor0);
        CalculateParticleColor1(this, &out.color[1], p->data, reinterpret_cast<const util::Float4&>(random), *reinterpret_cast<const util::Float4*>(&p->color[1]), *reinterpret_cast<const util::Float3*>(&color), p->animatedAlpha0, life, time);
        if (e->resource->inherit[5]) { a->color[1][index].x = util::VectorGetX(out.color[1]); a->color[1][index].y = util::VectorGetY(out.color[1]); a->color[1][index].z = util::VectorGetZ(out.color[1]); }
        if (e->resource->inheritAlpha[1]) { a->color[1][index].w = util::VectorGetW(out.color[1]); }
    }
}
// OPEN 0x118e5b0 _ZN2nn3vfx6detail17EmitterCalculator14CreateParticleEPNS1_7EmitterEiPNS1_16ParticlePropertyEPNS1_14ParticleRecordEPNS1_14ParticleArraysEiiiPKNS1_14ManualEmissionEf: 17 of 1,025 words, only the registers of the rows of `place` (game q7, q6, q5; here q5, q6, q7)
bool EmitterCalculator::CreateParticle(Emitter* e, int index, ParticleProperty* property, ParticleRecord* record, ParticleArrays* a, int i, int number, int count, const ManualEmission* emission, float random) {
    const ResEmitter* r = e->resource; EmitterSet* set = e->set; util::Vector3fType position, velocity;
    if (!g_EmitShapes[r->volume.type](&position, &velocity, e, number, count, reinterpret_cast<const EmitterAnimation*>(e->animatedScale), random)) { return false; }
    ++e->p1c; property->p0 = e->p1c;
    if (e->resource->radialSpeed != 0.0f) {
        util::Vector3fType away; util::VectorSet(&away, util::VectorGetX(position), 0.0f, util::VectorGetZ(position));
        if (vget_lane_f32(util::LengthSquared(away.v), 0) <= 1.1920928955078125e-07f) { util::VectorSetX(&away, e->random.GetFloat() * 2.0f - 1.0f); util::VectorSetZ(&away, e->random.GetFloat() * 2.0f - 1.0f); }
        velocity.v = vaddq_f32(velocity.v, vmulq_n_f32(util::Normalize(away.v), e->resource->radialSpeed));
    }
    const float rate = 1.0f - e->random.GetFloat() * (e->resource->speedRandom / 100.0f) * set->p1e8[1], speed = e->directionSpeed * set->p210, angle = e->resource->directionAngle;
    if (e->resource->positionSpread != 0.0f) { const float32x4_t normal = reinterpret_cast<const float32x4_t*>(g_RandomNormals)[e->random.normalIndex++ & 0x1ff]; position.v = vaddq_f32(position.v, vmulq_n_f32(normal, e->resource->positionSpread)); }
    util::Matrix4x3fType place;
    if (emission != nullptr) {
        const bool hasMatrix = emission->hasMatrix; const util::Float4* rows = a->matrix[0];
        if (hasMatrix) {
            if (rows != nullptr) {
                place = emission->matrix;
                if (e->resource->followType == 2) { position.v = vaddq_f32(place.v[3], position.v); place.v[3] = vdupq_n_f32(0.0f); } else { place.v[3] = vaddq_f32(place.v[3], vdupq_n_f32(0.0f)); }
            } else { position.v = vaddq_f32(emission->matrix.v[3], util::TransformNormal(position.v, emission->matrix)); }
        } else {
            const float32x4_t offset = emission->matrix.v[3];
            if (rows != nullptr) {
                util::MatrixIdentity(&place);
                if (e->resource->followType == 2) { position.v = vaddq_f32(offset, position.v); } else { place.v[3] = vaddq_f32(offset, vdupq_n_f32(0.0f)); }
            } else { position.v = vaddq_f32(offset, position.v); }
        }
    } else { place = e->matrix; }
    if (a->matrix[0] != nullptr) { StoreParticleMatrix(a, i, place); }
    util::StoreFloat3(&a->position[i], position.v);
    util::Vector3fType direction; direction.v = util::LoadFloat3(e->resource->direction);
    if (e->resource->isWorldDirection) {
        const util::Float4 &rows0 = e->particles.matrix[0][i], &rows1 = e->particles.matrix[1][i], &rows2 = e->particles.matrix[2][i]; util::Matrix4x3fType m, inverse;
        LoadFollowMatrix(&m, e, e->resource, rows0, rows1, rows2);
        m.v[3] = vdupq_n_f32(0.0f); util::MatrixInverse(&inverse, m); util::VectorTransform(&direction, direction, inverse);
    }
    if (angle == 0.0f) {
        util::VectorSet(&velocity, (util::VectorGetX(velocity) + util::VectorGetX(direction) * speed) * rate, (util::VectorGetY(velocity) + util::VectorGetY(direction) * speed) * rate, (util::VectorGetZ(velocity) + util::VectorGetZ(direction) * speed) * rate);
    } else {
        const float low = 1.0f - angle / 90.0f; float sin, cos; util::SinCosEst(&sin, &cos, e->random.GetFloat() * 2.0f * util::FloatPi);
        const float height = e->random.GetFloat() * (1.0f - low) + low, radius = SqrtOrZero(1.0f - height * height);
        util::Vector3fType up, cone; util::VectorSet(&cone, cos * radius, height, sin * radius); util::VectorSet(&up, 0.0f, 1.0f, 0.0f);
        util::QuaternionType turn; util::QuaternionFromTo(&turn, up, direction); util::Matrix4x3fType m; util::MatrixFromScaledQuaternion(&m, turn); util::VectorTransform(&cone, cone, m);
        velocity.v = vmulq_n_f32(vaddq_f32(velocity.v, vmulq_n_f32(cone.v, speed)), rate);
    }
    const util::Float4& spread = g_RandomVectors[e->random.vectorIndex++ & 0x1ff];
    util::VectorSetX(&velocity, util::VectorGetX(velocity) + spread.x * e->resource->speedSpread[0]); util::VectorSetY(&velocity, util::VectorGetY(velocity) + spread.y * e->resource->speedSpread[1]); util::VectorSetZ(&velocity, util::VectorGetZ(velocity) + spread.z * e->resource->speedSpread[2]);
    const float inheritRate = e->resource->inheritMovementRate; velocity.v = vaddq_f32(velocity.v, vmulq_n_f32(e->movement, inheritRate));
    { util::Matrix4x3fType inverse; util::MatrixInverse(&inverse, e->matrixRt); util::Vector3fType wind; wind.v = util::TransformNormal(set->p1f0, inverse); velocity.v = vaddq_f32(velocity.v, wind.v); }
    util::StoreFloat3(&a->movement[i], velocity.v);
    util::Float4* scale = &a->velocity[i];
    if (r->scaleRandom[0] != r->scaleRandom[1]) {
        const float* setScale = reinterpret_cast<const float*>(&set->p130);
        scale->x = e->particleScale[0] * (1.0f - r->scaleRandom[0] / 100.0f * e->random.GetFloat()) * setScale[0]; scale->y = e->particleScale[1] * (1.0f - r->scaleRandom[1] / 100.0f * e->random.GetFloat()) * setScale[1]; scale->z = e->particleScale[2] * (1.0f - r->scaleRandom[2] / 100.0f * e->random.GetFloat()) * setScale[2];
    } else {
        const float rest = 1.0f - r->scaleRandom[0] / 100.0f * e->random.GetFloat(); const float* setScale = reinterpret_cast<const float*>(&set->p130);
        scale->x = rest * e->particleScale[0] * setScale[0]; scale->y = rest * e->particleScale[1] * setScale[1]; scale->z = rest * e->particleScale[2] * setScale[2];
    }
    property->p4 = 0; { const float k = r->airResistRandom; a->velocity[i].w = (1.0f + k) - k * e->random.GetFloat() * 2.0f; } property->createTime = e->time; a->movement[i].w = property->createTime;
    float life;
    if (r->isLifeInfinite) { life = 268435456.0f; } else { life = e->animatedLife - e->animatedLife * (static_cast<float>(e->random.GetS32(r->lifeRandom)) * 0.01f); life *= e->emissionRate[3]; life *= e->set->p58; }
    property->life = life; a->position[i].w = life;
    if (record != nullptr) { record->p80 = 0.0f; for (int k = 0; k < 26; ++k) { record->p88[k] = 0; } record->life = property->life; }
    a->random[i].x = e->random.GetFloat(); a->random[i].y = e->random.GetFloat(); a->random[i].z = e->random.GetFloat(); a->random[i].w = e->random.GetFloat();
    a->p28[i].x = e->data->rotation[0] + reinterpret_cast<const float*>(&e->set->p110)[0]; a->p28[i].y = e->data->rotation[1] + reinterpret_cast<const float*>(&e->set->p110)[1]; a->p28[i].z = e->data->rotation[2] + reinterpret_cast<const float*>(&e->set->p110)[2]; a->p28[i].w = 0.0f;
    if (a->color[0] != nullptr) { const util::Float4 white = { 1.0f, 1.0f, 1.0f, 1.0f }; a->color[0][i] = white; a->color[1][i] = white; }
    for (int k = 0; k < e->data->childCount; ++k) {
        EmitterResource* child = const_cast<EmitterResource*>(e->childResources[k]);
        if (child == nullptr) { record->child[k] = nullptr; continue; }
        if (!child->emitter->isPerParticle) { record->child[k] = e->firstChild[k]; continue; }
        Emitter* c = set->CreateEmitter(child, 0, e, k); if (c == nullptr) { continue; }
        record->child[k] = c; c->parentIndex = e->createIndex; c->parentParticle = e->p1c; c->parentLife = life; c->p560 = e->time; c->p558 = index;
        *reinterpret_cast<float32x4_t*>(&c->p570) = util::LoadFloat3(&a->position[i]); *reinterpret_cast<float32x4_t*>(&c->p580) = util::LoadFloat3(&a->movement[i]);
        c->p590 = vld1q_f32(&a->velocity[i].x); *reinterpret_cast<float32x4_t*>(&c->p5a0) = vld1q_f32(&a->p28[i].x); *reinterpret_cast<float32x4_t*>(&c->p5b0) = vld1q_f32(&a->random[i].x);
        util::MatrixIdentity(&c->matrix); util::MatrixIdentity(&c->matrixRt);
    }
    return true;
}
// 0x118e170 _ZN2nn3vfx6detail17EmitterCalculator15CreateParticlesEPbPNS1_7EmitterEibPKNS1_14ManualEmissionE
int EmitterCalculator::CreateParticles(bool* isCreated, Emitter* e, int count, bool isForced, const ManualEmission* emission) {
    const float random = e->random.GetFloat(); const CreateCallback plugin = GetCreateCallback(e->plugin), action = GetCreateCallback(e->customAction), shader = GetCreateCallback(e->customShader);
    if (e->data->emitter->volume.divideType == 0) {
        const ResEmitter* r = e->resource;
        switch (e->data->emitter->volume.type) {
        case 2: count *= GetDivide(r->volume.circleDivide, r->volume.circleDivideRandom, random); break;
        case 13: count *= GetDivide(r->volume.lineDivide, r->volume.lineDivideRandom, random); break;
        }
    }
    if (e->isWaiting && *isCreated && e->time - e->properties[0].createTime - e->properties[0].life > 0.0f) { e->isWaiting = false; }
    int last = -1;
    for (int n = 0; n < count; ++n) {
        bool isAdded = true; int index;
        if (e->isWaiting) { index = e->nextIndex; }
        else if (e->isFull || !isForced) { index = e->nextIndex; }
        else {
            index = e->nextIndex; int found = -1;
            if (e->particleCount == 0) { index = 0; }
            else if (e->resource->calculationType != 0) { for (int i = 0; i < e->particleCount; ++i) { const ParticleProperty& p = e->properties[i]; const float rest = e->time - p.createTime - p.life; if (rest > 0.0f) { found = i; isAdded = false; } if (rest > 0.0f) { break; } } }
            else { for (int i = 0; i < e->particleCount; ++i) { if (e->properties[i].p0 == 0) { found = i; isAdded = false; break; } } }
            if (found == -1) { e->isFull = true; } else { index = found; }
        }
        if (e->properties[index].emitterSetData != nullptr || e->properties[index].emitterData != nullptr) { ReportEmitter(e, 4); return last; }
        *isCreated = true; ParticleArrays* a = e->current; if (e->resource->calculationType == 0) { a = &e->particles; }
        ParticleProperty* property = &e->properties[index]; ParticleRecord* record = e->data->childCount != 0 ? &e->records[index] : nullptr;
        if (!CreateParticle(e, index, property, record, a, index, n, count, emission, random)) { continue; }
        e->lastIndex = index; util::Float4* to = &a->oldMovement[index]; const util::Float4* from = &a->movement[index]; to->x = from->x; to->y = from->y; to->z = from->z; if (e->parent != nullptr) { InheritParent(e, index); }
        void* user = emission != nullptr ? emission->user : nullptr; ParticleRemoveArg arg(e, 0.0f, e->properties[index].life, index); arg.emitterData = user;
        if (plugin != nullptr) { plugin(&arg); } if (action != nullptr) { action(&arg); } else if (shader != nullptr) { shader(&arg); }
        e->properties[index].emitterSetData = arg.emitterSetData; e->properties[index].emitterData = arg.emitterData;
        if (isAdded) { const int next = index + 1; e->nextIndex = next == e->particleCapacity ? 0 : next; if (e->particleCount < e->particleCapacity) { ++e->particleCount; } }
        last = index;
    }
    return last;
}
} } }
