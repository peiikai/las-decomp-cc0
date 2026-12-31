// nn::vfx: the curl noise field, the turn of an emitter and the place of a particle. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn {
namespace util {

}
namespace vfx { namespace detail {
static inline void SetColumn(float32x4_t* out, float x, float y, float z) { *out = vcombine_f32(float32x2_t{ x, y }, float32x2_t{ z, 0.0f }); }
// The place of a particle after a time, from its start and its random numbers: the curve of the shader, worked out on the CPU.
// 0x1197570 _ZN2nn3vfx6detail25CalculateParticlePositionEPKvPNS_4util12Vector3fTypeEPKNS1_15EmitterResourceERKS5_RKNS4_12Vector4fTypeEf
void CalculateParticlePosition(const void* system, util::Vector3fType* out, const EmitterResource* data, const util::Vector3fType& start, const util::Vector4fType& random, float time) {
    util::VectorSetX(out, util::VectorGetX(start)); util::VectorSetY(out, util::VectorGetY(start)); util::VectorSetZ(out, util::VectorGetZ(start));
    const EmitterUniforms* uniforms = data->uniforms;
    if (uniforms == nullptr) return;
    const float resist = uniforms->resist;
    float px = util::VectorGetX(start), py = util::VectorGetY(start), pz = util::VectorGetZ(start);
    const float c0 = uniforms->positionRandom[0], c1 = uniforms->positionRandom[1], c2 = uniforms->positionRandom[2];
    const float v0 = uniforms->velocity[0], v1 = uniforms->velocity[1], v2 = uniforms->velocity[2];
    const float r0 = uniforms->velocityRandom[0], r1 = uniforms->velocityRandom[1], r2 = uniforms->velocityRandom[2];
    const float rx = util::VectorGetX(random), ry = util::VectorGetY(random), rz = util::VectorGetZ(random);
    const ResEmitter* emitter = data->emitter;
    const float hx = (rx + ry) * 0.5f, hy = (ry + rz) * 0.5f, hz = (rz + rx) * 0.5f;
    float vx = v0 + r0 * hx;
    float vy = v1 + r1 * hy;
    float vz = v2 + r2 * hz;
    if (emitter->mirrorX && ry >= 0.5f) { vx = -vx; px = -px; }
    if (emitter->mirrorY && rz >= 0.5f) { vy = -vy; py = -py; }
    if (emitter->mirrorZ && rx >= 0.5f) { vz = -vz; pz = -pz; }
    const float x = c0 * rx + px;
    const float y = c1 * ry + py;
    const float z = c2 * rz + pz;
    const float power = powf(resist, time);
    const float t = resist == 1.0f ? time : (1.0f - power) / (1.0f - resist);
    util::VectorSet(out, x + vx * t, y + vy * t, z + vz * t);
}

// OPEN 0x1197740 _ZN2nn3vfx6detail15MatrixRotateXyzEPNS_4util14Matrix4x4fTypeERKNS2_12Vector3fTypeE: the order of the products (12 words)
void MatrixRotateXyz(util::Matrix4x4fType* out, const util::Vector3fType& rotation) {
    float sx, cx, sy, cy, sz, cz;
    util::SinCosEst2(&sx, &cx, util::VectorGetX(rotation)); util::SinCosEst2(&sy, &cy, util::VectorGetY(rotation)); util::SinCosEst2(&sz, &cz, util::VectorGetZ(rotation));
    SetColumn(&out->v[0], cy * cz, cy * sz, -sy); SetColumn(&out->v[1], sx * sy * cz - cx * sz, sx * sy * sz + cx * cz, sx * cy); SetColumn(&out->v[2], cx * sy * cz + sx * sz, cx * sy * sz - sx * cz, cx * cy);
    out->v[3] = float32x4_t{ 0.0f, 0.0f, 0.0f, 1.0f };
}

extern CurlNoiseTable g_CurlNoise;                                         // 0x1cd8710

static inline void LoadFollowMatrix(util::Matrix4x3fType* out, const Emitter* emitter, const ResEmitter* resource, const util::Float4& r0, const util::Float4& r1, const util::Float4& r2) {
    switch (resource->followType) {
    case 0: *out = emitter->matrix; break;
    case 2: { const float a0 = r0.x, b0 = r1.x, c0 = r2.x, a1 = r0.y, b1 = r1.y, c1 = r2.y, a2 = r0.z, b2 = r1.z, c2 = r2.z; SetColumn(&out->v[0], a0, b0, c0); SetColumn(&out->v[1], a1, b1, c1); SetColumn(&out->v[2], a2, b2, c2); const float32x4_t position = emitter->matrix.v[3]; SetColumn(&out->v[3], vgetq_lane_f32(position, 0), vgetq_lane_f32(position, 1), vgetq_lane_f32(position, 2)); break; }
    default: { const float a0 = r0.x, b0 = r1.x, c0 = r2.x, a1 = r0.y, b1 = r1.y, c1 = r2.y, a2 = r0.z, b2 = r1.z, c2 = r2.z, a3 = r0.w, b3 = r1.w, c3 = r2.w; SetColumn(&out->v[0], a0, b0, c0); SetColumn(&out->v[1], a1, b1, c1); SetColumn(&out->v[2], a2, b2, c2); SetColumn(&out->v[3], a3, b3, c3); break; }
    }
}
// 0x1198bc0 _ZN2nn3vfx6detail19ApplyFieldCurlNoiseEPNS_4util12Vector3fTypeES4_PKNS1_7EmitterERKNS1_14ParticleArraysEi
void ApplyFieldCurlNoise(util::Vector3fType* position, util::Vector3fType* velocity, const Emitter* emitter, const ParticleArrays& particles, int index) {
    const ResFieldCurlNoise* field = static_cast<const ResFieldCurlNoise*>(emitter->data->fieldCurlNoise);
    const float step = emitter->step, time = emitter->time;
    util::Vector3fType influence, speed; influence.v = util::LoadFloat3(&field->influence); speed.v = util::LoadFloat3(&field->speed);
    const float scale = field->scale;
    float offset = field->offset;
    if (field->isRandomOffset) offset *= particles.random[index].x;
    util::Vector3fType offsets; util::VectorSet(&offsets, offset, offset, offset);
    util::Vector3fType at = *position;
    if (field->isWorld) { util::Matrix4x3fType matrix; LoadFollowMatrix(&matrix, emitter, emitter->resource, emitter->particles.matrix[0][index], emitter->particles.matrix[1][index], emitter->particles.matrix[2][index]); 
        at.v = vaddq_f32(matrix.v[3], util::TransformNormal(at.v, matrix));
    }
    at.v = vmulq_n_f32(at.v, scale);
    at.v = vaddq_f32(offsets.v, vaddq_f32(vmulq_n_f32(speed.v, time), at.v));
    util::Vector3fType noise;
    if (field->isSmooth) g_CurlNoise.Calculate(&noise, util::VectorGetX(at), util::VectorGetY(at), util::VectorGetZ(at));
    else g_CurlNoise.Get(&noise, static_cast<int>(util::VectorGetX(at)), static_cast<int>(util::VectorGetY(at)), static_cast<int>(util::VectorGetZ(at)));
    if (field->isWorld) {
        util::Matrix4x3fType matrix, inverse; LoadFollowMatrix(&matrix, emitter, emitter->resource, emitter->particles.matrix[0][index], emitter->particles.matrix[1][index], emitter->particles.matrix[2][index]);
        matrix.v[3] = vdupq_n_f32(0.0f);
        util::MatrixInverse(&inverse, matrix); util::VectorTransform(&noise, noise, inverse);
    }
    velocity->v = vaddq_f32(velocity->v, vmulq_n_f32(vmulq_f32(influence.v, noise.v), step));
}
} } }
