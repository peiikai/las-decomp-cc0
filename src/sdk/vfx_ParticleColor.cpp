// nn::vfx: the colour and the size of a particle, worked out on the CPU. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
// 0x11943f0 _ZN2nn3vfx6detail21CalculateAnimationKeyEPKvPNS_4util6Float3EPKNS1_7EmitterEPKNS1_12ResAnimationEif
void CalculateAnimationKey(const void* system, util::Float3* out, const Emitter* emitter, const ResAnimation* animation, int index, float time) {
    if (animation->count == 0) { out->x = out->y = out->z = 0.0f; return; }
    if (animation->count == 1) { out->x = animation->keys[0].x; out->y = animation->keys[0].y; out->z = animation->keys[0].z; return; }
    const int end = animation->count - 1;
    float t;
    if (animation->loop) {
        const float loopTime = static_cast<float>(animation->loopTime), loopRandom = static_cast<float>(animation->random);
        t = fmodf(emitter->particles.random[index].x * loopRandom * loopTime + time, loopTime) / static_cast<float>(animation->loopTime);
    }
    else t = time / static_cast<float>(emitter->resource->life);
    const AnimationKey& last = animation->keys[end];
    if (last.time <= t) { out->x = last.x; out->y = last.y; out->z = last.z; return; }
    if (t < animation->keys[0].time) { out->x = animation->keys[0].x; out->y = animation->keys[0].y; out->z = animation->keys[0].z; return; }
    for (int i = 0; i < animation->count; ++i) {
        const float32x4_t from = util::LoadFloat3(&animation->keys[i]), to = util::LoadFloat3(&animation->keys[i + 1]);
        const float start = animation->keys[i].time, next = animation->keys[i + 1].time;
        if (start <= t) if (t < next) {
            const float32x4_t difference = vsubq_f32(to, from); const float length = next - start, rate = (t - start) / length;
            util::StoreFloat3(out, vaddq_f32(from, vmulq_n_f32(difference, rate)));
            return;
        }
    }
    out->x = 0.0f; out->y = 0.0f; out->z = 0.0f;
}

// 0x11945a0 _ZN2nn3vfx6detail21CalculateKeyAnimationEPKvPNS_4util6Float3EPKNS1_12AnimationKeyEifffff
void CalculateKeyAnimation(const void* system, util::Float3* out, const AnimationKey* keys, int count, float random, float time, float loopTime, float loopRandom, float life) {
    switch (count) {
    case 0: out->x = 1.0f; out->y = 1.0f; out->z = 1.0f; return;
    case 1: out->x = keys[0].x; out->y = keys[0].y; out->z = keys[0].z; return;
    }
    const int end = count - 1;
    float t;
    if (loopTime > 0.0f) t = fmodf(random * loopRandom * loopTime + time, loopTime) / loopTime;
    else t = time / life;
    const AnimationKey& last = keys[end];
    if (last.time <= t) { out->x = last.x; out->y = last.y; out->z = last.z; return; }
    if (t < keys[0].time) { out->x = keys[0].x; out->y = keys[0].y; out->z = keys[0].z; return; }
    for (int i = 0; i < count; ++i) {
        const float32x4_t from = util::LoadFloat3(&keys[i]), to = util::LoadFloat3(&keys[i + 1]);
        const float start = keys[i].time, next = keys[i + 1].time;
        if (start <= t) if (t < next) {
            const float32x4_t difference = vsubq_f32(to, from); const float length = next - start, rate = (t - start) / length;
            util::StoreFloat3(out, vaddq_f32(from, vmulq_n_f32(difference, rate)));
            return;
        }
    }
    out->x = 0.0f; out->y = 0.0f; out->z = 0.0f;
}

inline void CopyParts(util::Vector3fType* out, const util::Vector3fType& a) { util::VectorSetX(out, util::VectorGetX(a)); util::VectorSetY(out, util::VectorGetY(a)); util::VectorSetZ(out, util::VectorGetZ(a)); }
// 0x1194710 _ZN2nn3vfx6detail16ApplyFieldMagnetEPKvRKNS_4util12Vector3fTypeEPS5_PKNS1_7EmitterERKNS1_14ParticleArraysEif
void ApplyFieldMagnet(const void* system, const util::Vector3fType& position, util::Vector3fType* velocity, const Emitter* emitter, const ParticleArrays& particles, int index, float time) {
    const ResFieldMagnet* field = emitter->data->fieldMagnet;
    util::Float3 key;
    if (field->animation.enable) CalculateAnimationKey(system, &key, emitter, &field->animation, index, time);
    else key.x = field->power;
    const float power = key.x;
    if (field->followEmitter) {
        const util::Vector3fType center = { emitter->matrix.v[3] };
        util::Matrix4x3fType inverse;
        if (emitter->resource->followType == 1) {
            util::Matrix4x3fType matrix;
            if (emitter->particles.matrix[0] && emitter->particleCount >= index) LoadParticleMatrix(&matrix, emitter->particles.matrix[0], emitter->particles.matrix[1], emitter->particles.matrix[2], index);
            util::MatrixInverse(&inverse, matrix);
        } else util::MatrixInverse(&inverse, emitter->matrix);
        util::Vector3fType local; util::VectorTransform(&local, center, inverse);
        if (field->axis[0]) util::VectorSetX(velocity, util::VectorGetX(*velocity) + power * (util::VectorGetX(local) + field->position[0] - util::VectorGetX(position) - util::VectorGetX(*velocity)));
        if (field->axis[1]) util::VectorSetY(velocity, util::VectorGetY(*velocity) + power * (util::VectorGetY(local) + field->position[1] - util::VectorGetY(position) - util::VectorGetY(*velocity)));
        if (field->axis[2]) util::VectorSetZ(velocity, util::VectorGetZ(*velocity) + power * (util::VectorGetZ(local) + field->position[2] - util::VectorGetZ(position) - util::VectorGetZ(*velocity)));
    } else {
        if (field->axis[0]) util::VectorSetX(velocity, util::VectorGetX(*velocity) + power * (field->position[0] - util::VectorGetX(position) - util::VectorGetX(*velocity)));
        if (field->axis[1]) util::VectorSetY(velocity, util::VectorGetY(*velocity) + power * (field->position[1] - util::VectorGetY(position) - util::VectorGetY(*velocity)));
        if (field->axis[2]) util::VectorSetZ(velocity, util::VectorGetZ(*velocity) + power * (field->position[2] - util::VectorGetZ(position) - util::VectorGetZ(*velocity)));
    }
}

// 0x1194c20 _ZN2nn3vfx6detail14ApplyFieldSpinEPKvPNS_4util12Vector3fTypeEPKNS1_7EmitterERKNS1_14ParticleArraysEif
void ApplyFieldSpin(const void* system, util::Vector3fType* velocity, const Emitter* emitter, const ParticleArrays& particles, int index, float time) {
    const ResFieldSpin* field = emitter->data->fieldSpin;
    const float step = emitter->step, speed = particles.velocity[index].w;
    util::Float3 angle, diffusion;
    if (field->angleAnimation.enable) { CalculateAnimationKey(system, &angle, emitter, &field->angleAnimation, index, time); angle.x = angle.x * (util::detail::FloatPi / util::detail::FloatDegree180); }
    else angle.x = field->angle;
    if (emitter->data->fieldSpin->diffusionAnimation.enable) { CalculateAnimationKey(system, &diffusion, emitter, &emitter->data->fieldSpin->diffusionAnimation, index, time); diffusion.x = diffusion.x * (util::detail::FloatPi / util::detail::FloatDegree180); }
    else diffusion.x = field->diffusion;
    const float turn = angle.x, spread = diffusion.x;
    float sin, cos; util::SinCosEst(&sin, &cos, step * (speed * turn));
    switch (field->axis) {
        case 0: {
            const float y = cos * util::VectorGetY(*velocity) + sin * util::VectorGetZ(*velocity), z = cos * util::VectorGetZ(*velocity) - sin * util::VectorGetY(*velocity);
            util::VectorSetY(velocity, y); util::VectorSetZ(velocity, z);
            if (spread != 0.0f) {
                const float square = y * y + z * z;
                if (!(square <= 0.0f)) {
                    const float scale = step * (speed * (spread * (1.0f / sqrtf(square))));
                    util::VectorSetY(velocity, util::VectorGetY(*velocity) + y * scale); util::VectorSetZ(velocity, util::VectorGetZ(*velocity) + z * scale);
                }
            }
        } break;
        case 1: {
            const float x = -(sin * util::VectorGetZ(*velocity)) + cos * util::VectorGetX(*velocity), z = cos * util::VectorGetZ(*velocity) + sin * util::VectorGetX(*velocity);
            util::VectorSetX(velocity, x); util::VectorSetZ(velocity, z);
            if (spread != 0.0f) {
                const float square = z * z + x * x;
                if (!(square <= 0.0f)) {
                    const float scale = step * (speed * (spread * (1.0f / sqrtf(square))));
                    util::VectorSetZ(velocity, util::VectorGetZ(*velocity) + z * scale); util::VectorSetX(velocity, util::VectorGetX(*velocity) + x * scale);
                }
            }
        } break;
        case 2: {
            const float x = cos * util::VectorGetX(*velocity) + sin * util::VectorGetY(*velocity), y = cos * util::VectorGetY(*velocity) - sin * util::VectorGetX(*velocity);
            util::VectorSetX(velocity, x); util::VectorSetY(velocity, y);
            if (spread != 0.0f) {
                const float square = x * x + y * y;
                if (!(square <= 0.0f)) {
                    const float scale = step * (speed * (spread * (1.0f / sqrtf(square))));
                    util::VectorSetX(velocity, util::VectorGetX(*velocity) + x * scale); util::VectorSetY(velocity, util::VectorGetY(*velocity) + y * scale);
                }
            }
        } break;
    }
}

// 0x1195060 _ZN2nn3vfx6detail19ApplyFieldCollisionEPKvPNS_4util12Vector3fTypeES6_PfPKNS1_7EmitterERKNS1_14ParticleArraysEiPNS1_14CollisionStateEf
void ApplyFieldCollision(const void* system, util::Vector3fType* position, util::Vector3fType* velocity, float* killTime, const Emitter* emitter, const ParticleArrays& particles, int index, CollisionState* state, float time) {
    const ResFieldCollision* field = emitter->data->fieldCollision;
    if (field->count != -1 && field->count <= state->count) return;
    const float y = field->y;
    if (field->isWorld) {
        util::Matrix4x3fType matrix;
        if (emitter->resource->followType != 0) LoadParticleMatrix(&matrix, particles, index);
        else matrix = emitter->matrix;
        util::Vector3fType world; util::VectorTransform(&world, *position, matrix);
        switch (field->type) {
        case 1:
            if (util::VectorGetY(world) < y) *killTime = time;
            break;
        case 0:
            if (util::VectorGetY(world) < y) {
                util::Vector3fType moved; util::VectorTransformNormal(&moved, *velocity, matrix);
                util::VectorSetY(&moved, util::VectorGetY(moved) * -field->bounce);
                util::Matrix4x3fType inverse; util::MatrixInverse(&inverse, matrix); inverse.v[3] = vdupq_n_f32(0.0f);
                util::VectorTransform(&moved, moved, inverse);
                util::VectorSetX(velocity, field->friction * util::VectorGetX(moved)); util::VectorSetY(velocity, field->friction * util::VectorGetY(moved)); util::VectorSetZ(velocity, field->friction * util::VectorGetZ(moved));
                state->count++;
            }
            break;
        }
    } else {
        switch (field->type) {
        case 1:
            if (util::VectorGetY(*position) < y) { util::VectorSetY(position, y); *killTime = time; }
            break;
        case 0:
            if (util::VectorGetY(*position) < y) {
                util::VectorSetY(position, y);
                util::VectorSetY(velocity, util::VectorGetY(*velocity) * -field->bounce);
                util::VectorSetX(velocity, field->friction * util::VectorGetX(*velocity)); util::VectorSetY(velocity, field->friction * util::VectorGetY(*velocity)); util::VectorSetZ(velocity, field->friction * util::VectorGetZ(*velocity));
                state->count++;
            }
            break;
        }
    }
}

// 0x11953a0 _ZN2nn3vfx6detail21ApplyFieldConvergenceEPKvPNS_4util12Vector3fTypeEPKNS1_7EmitterERKNS1_14ParticleArraysEif
void ApplyFieldConvergence(const void* system, util::Vector3fType* position, const Emitter* emitter, const ParticleArrays& particles, int index, float time) {
    const ResFieldConvergence* field = emitter->data->fieldConvergence;
    const float step = emitter->step, speed = particles.velocity[index].w;
    util::Float3 key;
    if (field->animation.enable) CalculateAnimationKey(system, &key, emitter, &field->animation, index, time);
    else key.x = field->power;
    const float power = key.x;
    if (field->type) {
        const util::Vector3fType center = { emitter->matrixRt.v[3] };
        util::Matrix4x3fType inverse;
        if (emitter->resource->followType == 1) {
            util::Matrix4x3fType matrix;
            if (emitter->particles.matrix[0] && emitter->particleCount >= index) LoadParticleMatrix(&matrix, emitter->particles.matrix[0], emitter->particles.matrix[1], emitter->particles.matrix[2], index);
            util::MatrixInverse(&inverse, matrix);
        } else util::MatrixInverse(&inverse, emitter->matrix);
        util::Vector3fType local; util::VectorTransform(&local, center, inverse);
        util::VectorSetX(position, util::VectorGetX(*position) + step * (speed * (power * (field->position[0] + util::VectorGetX(local) - util::VectorGetX(*position)))));
        util::VectorSetY(position, util::VectorGetY(*position) + step * (speed * (power * (field->position[1] + util::VectorGetY(local) - util::VectorGetY(*position)))));
        util::VectorSetZ(position, util::VectorGetZ(*position) + step * (speed * (power * (field->position[2] + util::VectorGetZ(local) - util::VectorGetZ(*position)))));
    } else {
        util::VectorSetX(position, util::VectorGetX(*position) + step * (speed * (power * (field->position[0] - util::VectorGetX(*position)))));
        util::VectorSetY(position, util::VectorGetY(*position) + step * (speed * (power * (field->position[1] - util::VectorGetY(*position)))));
        util::VectorSetZ(position, util::VectorGetZ(*position) + step * (speed * (power * (field->position[2] - util::VectorGetZ(*position)))));
    }
}

// The axes of the emitter without its scale, as rows: turns a direction of the world into one of the emitter.
static inline void LoadInverseRotation(util::Matrix4x3fType* out, const ParticleArrays& particles, const Emitter* emitter, int index) {
    float32x4_t r0, r1, r2;
    if (emitter->resource->followType == 1) {
        util::Vector3fType x, y, z;
        util::VectorSet(&x, particles.matrix[0][index].x, particles.matrix[1][index].x, particles.matrix[2][index].x); util::VectorSet(&y, particles.matrix[0][index].y, particles.matrix[1][index].y, particles.matrix[2][index].y); util::VectorSet(&z, particles.matrix[0][index].z, particles.matrix[1][index].z, particles.matrix[2][index].z);
        const float sizeX = util::VectorLength(x), sizeY = util::VectorLength(y), sizeZ = util::VectorLength(z);
        util::Vector3fType nx = { vdupq_n_f32(0.0f) }, ny = nx, nz = nx;
        if (sizeX > 0.0f) nx.v = vmulq_n_f32(x.v, 1.0f / sizeX); if (sizeY > 0.0f) ny.v = vmulq_n_f32(y.v, 1.0f / sizeY); if (sizeZ > 0.0f) nz.v = vmulq_n_f32(z.v, 1.0f / sizeZ);
        x = nx; y = ny; z = nz;
        util::MatrixTranspose3x3(&r0, &r1, &r2, x.v, y.v, z.v);
    } else util::MatrixTranspose3x3(&r0, &r1, &r2, emitter->matrixRt.v[0], emitter->matrixRt.v[1], emitter->matrixRt.v[2]);
    out->v[0] = r0; out->v[1] = r1; out->v[2] = r2;
}
// 0x1195830 _ZN2nn3vfx6detail21ApplyFieldAddPositionEPKvPNS_4util12Vector3fTypeEPKNS1_7EmitterERKNS1_14ParticleArraysEif
void ApplyFieldAddPosition(const void* system, util::Vector3fType* position, const Emitter* emitter, const ParticleArrays& particles, int index, float time) {
    const ResFieldAddPosition* field = emitter->data->fieldAddPosition;
    const float step = emitter->step, speed = particles.velocity[index].w;
    util::Float3 key;
    if (field->animation.enable) CalculateAnimationKey(system, &key, emitter, &field->animation, index, time);
    else key = field->add;
    if (field->isWorld) {
        util::Vector3fType move; util::VectorSet(&move, step * (speed * key.x), step * (speed * key.y), step * (speed * key.z));
        util::Matrix4x3fType rotation; LoadInverseRotation(&rotation, particles, emitter, index);
        util::VectorTransformNormal(&move, move, rotation);
        const float oX = util::VectorGetX(*position); const float mX = util::VectorGetX(move); const float sX = mX + oX; const float oY = util::VectorGetY(*position); const float mY = util::VectorGetY(move); const float sY = mY + oY; const float oZ = util::VectorGetZ(*position); const float mZ = util::VectorGetZ(move); const float sZ = mZ + oZ; util::VectorSet(position, sX, sY, sZ);
    } else util::VectorSet(position, util::VectorGetX(*position) + step * (speed * key.x), util::VectorGetY(*position) + step * (speed * key.y), util::VectorGetZ(*position) + step * (speed * key.z));
}

extern util::Float4* g_RandomVectors;                                      // 0x1cd8988, a guess
void ApplyFieldRandom(util::Vector3fType* position, const Emitter* emitter, const ParticleArrays& particles, int index, const util::Vector3fType& power, float time);
void ApplyFieldCurlNoise(util::Vector3fType* position, util::Vector3fType* velocity, const Emitter* emitter, const ParticleArrays& particles, int index);
// 0x1195ae0 _ZN2nn3vfx6detail17CalculateParticleEPKvPNS_4util12Vector3fTypeES6_PfS7_PNS1_7EmitterEiRKS5_SB_f
void CalculateParticle(const void* system, util::Vector3fType* position, util::Vector3fType* velocity, float* life, float* killTime, Emitter* emitter, int index, const util::Vector3fType& initialPosition, const util::Vector3fType& initialVelocity, float time) {
    const float step = emitter->step;
    CollisionState* states = emitter->collisionStates;
    const float move = step * emitter->particles.velocity[index].w;
    position->v = vaddq_f32(initialPosition.v, vmulq_f32(initialVelocity.v, vdupq_n_f32(move)));
    const float resist = emitter->data->uniforms->airResist;
    if (resist != 1.0f) { const float scale = powf(resist, step); velocity->v = vmulq_n_f32(initialVelocity.v, scale); }
    else *velocity = initialVelocity;
    if (emitter->gravity > 0.0f) {
        const ResEmitter* resource = emitter->resource;
        const float x = emitter->gravity * resource->gravity[0], y = emitter->gravity * resource->gravity[1], z = emitter->gravity * resource->gravity[2];
        float x1, y1, z1;
        if (resource->isWorldGravity) {
            util::Vector3fType gravity; util::VectorSet(&gravity, x, y, z);
            util::Matrix4x3fType rotation; LoadInverseRotation(&rotation, emitter->particles, emitter, index);
            util::VectorTransformNormal(&gravity, gravity, rotation); gravity.v = vmulq_n_f32(gravity.v, step);
            util::VectorSet(velocity, util::VectorGetX(*velocity) + util::VectorGetX(gravity), util::VectorGetY(*velocity) + util::VectorGetY(gravity), util::VectorGetZ(*velocity) + util::VectorGetZ(gravity));
        } else { const float oX = util::VectorGetX(*velocity); const float mX = step * x; const float sX = mX + oX; const float oY = util::VectorGetY(*velocity); const float mY = step * y; const float sY = mY + oY; const float oZ = util::VectorGetZ(*velocity); const float mZ = step * z; const float sZ = mZ + oZ; util::VectorSet(velocity, sX, sY, sZ); }
    }
    if (!emitter->data->hasField) return;
    const ParticleArrays& particles = emitter->particles;
    if (emitter->data->fieldCollision) ApplyFieldCollision(system, position, velocity, killTime, emitter, particles, index, &states[index], time);
    if (const ResFieldRandom* field = emitter->data->fieldRandom) {
        util::Float3 key;
        if (field->animation.enable) CalculateAnimationKey(system, &key, emitter, &field->animation, index, time);
        else key = field->power;
        util::Vector3fType power; util::VectorSet(&power, key.x, key.y, key.z);
        ApplyFieldRandom(position, emitter, particles, index, power, time);
    }
    if (const ResFieldRandomSimple* field = emitter->data->fieldRandomSimple) {
        util::Float3 key;
        if (field->animation.enable) CalculateAnimationKey(system, &key, emitter, &field->animation, index, time);
        else key = field->power;
        if (static_cast<u32>(time) % field->interval == 0) {
            const util::Float4& random = g_RandomVectors[emitter->random.vectorIndex++ & 0x1ff];
            util::VectorSetX(velocity, util::VectorGetX(*velocity) + random.x * key.x); util::VectorSetY(velocity, util::VectorGetY(*velocity) + random.y * key.y); util::VectorSetZ(velocity, util::VectorGetZ(*velocity) + random.z * key.z);
        }
    }
    if (emitter->data->fieldMagnet) ApplyFieldMagnet(system, *position, velocity, emitter, particles, index, time);
    if (emitter->data->fieldSpin) ApplyFieldSpin(system, position, emitter, particles, index, time);
    if (emitter->data->fieldConvergence) ApplyFieldConvergence(system, position, emitter, particles, index, time);
    if (emitter->data->fieldCurlNoise) ApplyFieldCurlNoise(position, velocity, emitter, particles, index);
    if (emitter->data->fieldAddPosition) ApplyFieldAddPosition(system, position, emitter, particles, index, time);
    if (const void* field = emitter->data->fieldCustom)
        if (FieldCallback callback = emitter->set->system->fieldCallback) callback(position, velocity, killTime, life, emitter, &particles, field, index);
}

// 0x1196040 _ZN2nn3vfx6detail14CalculateScaleEPKvPNS_4util12Vector3fTypeEPKNS1_15EmitterResourceERKS5_RKNS4_6Float4Eff
void CalculateScale(const void* system, util::Vector3fType* out, const EmitterResource* resource, const util::Vector3fType& base, const util::Float4& random, float life, float time) {
    CopyParts(out, base);
    if (!resource->uniforms) return;
    if (resource->uniforms->scaleCount > 1) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopScale ? static_cast<float>(resource->emitter->loopTimeScale) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->scale, resource->uniforms->scaleCount, random.x, time, loopTime, resource->emitter->randomScale, life);
        util::VectorSet(out, util::VectorGetX(*out) * key.x, util::VectorGetY(*out) * key.y, util::VectorGetZ(*out) * key.z);
    } else {
        util::VectorSetX(out, util::VectorGetX(*out) * resource->uniforms->scale[0].x);
        util::VectorSetY(out, util::VectorGetY(*out) * resource->uniforms->scale[0].y);
        util::VectorSetZ(out, util::VectorGetZ(*out) * resource->uniforms->scale[0].z);
    }
    if (resource->emitter->waveScale) {
        const EmitterUniforms* uniforms = resource->uniforms;
        const float amplitudeX = uniforms->waveAmplitude[0], amplitudeY = uniforms->waveAmplitude[1], cycleX = uniforms->waveCycle[0], cycleY = uniforms->waveCycle[1];
        const float phaseRandomX = uniforms->wavePhaseRandom[0], phaseRandomY = uniforms->wavePhaseRandom[1], phaseX = uniforms->wavePhase[0], phaseY = uniforms->wavePhase[1];
        const float x = CalculateWave(resource->emitter->waveType, amplitudeX, cycleX, phaseRandomX, phaseX, time, random.x, 1.0f);
        const float y = resource->emitter->waveScaleY ? CalculateWave(resource->emitter->waveType, amplitudeY, cycleY, phaseRandomY, phaseY, time, random.x, x) : x;
        util::VectorSetX(out, util::VectorGetX(*out) * x); util::VectorSetY(out, util::VectorGetY(*out) * y);
    }
}

// 0x1196510 _ZN2nn3vfx6detail23CalculateParticleColor0EPKvPNS_4util12Vector4fTypeEPKNS1_15EmitterResourceERKNS4_6Float4ESC_RKNS4_6Float3Efff
void CalculateParticleColor0(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, const util::Float4& color, const util::Float3& scale, float alpha, float life, float time) {
    util::VectorSetX(out, resource->emitter->color[0][0]);
    util::VectorSetY(out, resource->emitter->color[0][1]);
    util::VectorSetZ(out, resource->emitter->color[0][2]);
    util::VectorSetW(out, resource->emitter->color[0][3]);
    if (!resource->uniforms) return;
    if (resource->emitter->colorType[0] == ColorType_Random) {
        const int i = static_cast<int>(random.x * static_cast<float>(resource->uniforms->color0Count));
        util::VectorSetX(out, resource->uniforms->color0[i].x); util::VectorSetY(out, resource->uniforms->color0[i].y); util::VectorSetZ(out, resource->uniforms->color0[i].z);
    }
    if (resource->emitter->colorType[0] == ColorType_Animation && resource->uniforms->color0Count > 0) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopColor0 ? static_cast<float>(resource->emitter->loopTimeColor0) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->color0, resource->uniforms->color0Count, random.x, time, loopTime, resource->emitter->randomColor0, life);
        util::VectorSetX(out, key.x); util::VectorSetY(out, key.y); util::VectorSetZ(out, key.z);
    }
    if (resource->emitter->alphaType[0] == ColorType_Animation && resource->uniforms->alpha0Count > 0) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopAlpha0 ? static_cast<float>(resource->emitter->loopTimeAlpha0) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->alpha0, resource->uniforms->alpha0Count, random.x, time, loopTime, resource->emitter->randomAlpha0, life);
        util::VectorSetW(out, key.x);
    }
    const float colorScale = resource->uniforms->colorScale;
    util::VectorSetX(out, util::VectorGetX(*out) * (color.x * scale.x * colorScale));
    util::VectorSetY(out, util::VectorGetY(*out) * (color.y * scale.y * colorScale));
    util::VectorSetZ(out, util::VectorGetZ(*out) * (color.z * scale.z * colorScale));
    util::VectorSetW(out, util::VectorGetW(*out) * (color.w * alpha));
    if (resource->emitter->waveAlpha) {
        const EmitterUniforms* uniforms = resource->uniforms;
        const float amplitude = uniforms->waveAmplitude[0], cycle = uniforms->waveCycle[0], phaseRandom = uniforms->wavePhaseRandom[0], phase = uniforms->wavePhase[0];
        const float wave = CalculateWave(resource->emitter->waveType, amplitude, cycle, phaseRandom, phase, time, random.x, 1.0f);
        util::VectorSetW(out, util::VectorGetW(*out) * wave);
        if (util::VectorGetW(*out) < 0.0f) util::VectorSetW(out, 0.0f);
        if (util::VectorGetW(*out) > 1.0f) util::VectorSetW(out, 1.0f);
    }
}

// 0x1196970 _ZN2nn3vfx6detail15CalculateColor0EPKvPNS_4util12Vector4fTypeEPKNS1_15EmitterResourceERKNS4_6Float4Eff
void CalculateColor0(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, float life, float time) {
    util::VectorSetX(out, resource->emitter->color[0][0]);
    util::VectorSetY(out, resource->emitter->color[0][1]);
    util::VectorSetZ(out, resource->emitter->color[0][2]);
    util::VectorSetW(out, resource->emitter->color[0][3]);
    if (!resource->uniforms) return;
    if (resource->emitter->colorType[0] == ColorType_Random) {
        const int i = static_cast<int>(random.x * static_cast<float>(resource->uniforms->color0Count));
        util::VectorSetX(out, resource->uniforms->color0[i].x); util::VectorSetY(out, resource->uniforms->color0[i].y); util::VectorSetZ(out, resource->uniforms->color0[i].z);
    }
    if (resource->emitter->colorType[0] == ColorType_Animation && resource->uniforms->color0Count > 0) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopColor0 ? static_cast<float>(resource->emitter->loopTimeColor0) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->color0, resource->uniforms->color0Count, random.x, time, loopTime, resource->emitter->randomColor0, life);
        util::VectorSetX(out, key.x); util::VectorSetY(out, key.y); util::VectorSetZ(out, key.z);
    }
    if (resource->emitter->alphaType[0] == ColorType_Animation && resource->uniforms->alpha0Count > 0) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopAlpha0 ? static_cast<float>(resource->emitter->loopTimeAlpha0) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->alpha0, resource->uniforms->alpha0Count, random.x, time, loopTime, resource->emitter->randomAlpha0, life);
        util::VectorSetW(out, key.x);
    }
    if (resource->emitter->waveAlpha) {
        const EmitterUniforms* uniforms = resource->uniforms;
        const float amplitude = uniforms->waveAmplitude[0], cycle = uniforms->waveCycle[0], phaseRandom = uniforms->wavePhaseRandom[0], phase = uniforms->wavePhase[0];
        const float wave = CalculateWave(resource->emitter->waveType, amplitude, cycle, phaseRandom, phase, time, random.x, 1.0f);
        util::VectorSetW(out, util::VectorGetW(*out) * wave);
        if (util::VectorGetW(*out) < 0.0f) util::VectorSetW(out, 0.0f);
        if (util::VectorGetW(*out) > 1.0f) util::VectorSetW(out, 1.0f);
    }
}

// 0x1196d40 _ZN2nn3vfx6detail23CalculateParticleColor1EPKvPNS_4util12Vector4fTypeEPKNS1_15EmitterResourceERKNS4_6Float4ESC_RKNS4_6Float3Efff
void CalculateParticleColor1(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, const util::Float4& color, const util::Float3& scale, float alpha, float life, float time) {
    util::VectorSetX(out, resource->emitter->color[1][0]);
    util::VectorSetY(out, resource->emitter->color[1][1]);
    util::VectorSetZ(out, resource->emitter->color[1][2]);
    util::VectorSetW(out, resource->emitter->color[1][3]);
    if (!resource->uniforms) return;
    if (resource->emitter->colorType[1] == ColorType_Random) {
        const int i = static_cast<int>(random.x * static_cast<float>(resource->uniforms->color1Count));
        util::VectorSetX(out, resource->uniforms->color1[i].x); util::VectorSetY(out, resource->uniforms->color1[i].y); util::VectorSetZ(out, resource->uniforms->color1[i].z);
    }
    if (resource->emitter->colorType[1] == ColorType_Animation && resource->uniforms->color1Count > 0) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopColor1 ? static_cast<float>(resource->emitter->loopTimeColor1) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->color1, resource->uniforms->color1Count, random.x, time, loopTime, resource->emitter->randomColor1, life);
        util::VectorSetX(out, key.x); util::VectorSetY(out, key.y); util::VectorSetZ(out, key.z);
    }
    if (resource->emitter->alphaType[1] == ColorType_Animation && resource->uniforms->alpha1Count > 0) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopAlpha1 ? static_cast<float>(resource->emitter->loopTimeAlpha1) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->alpha1, resource->uniforms->alpha1Count, random.x, time, loopTime, resource->emitter->randomAlpha1, life);
        util::VectorSetW(out, key.x);
    }
    const float colorScale = resource->uniforms->colorScale;
    util::VectorSetX(out, util::VectorGetX(*out) * (color.x * scale.x * colorScale));
    util::VectorSetY(out, util::VectorGetY(*out) * (color.y * scale.y * colorScale));
    util::VectorSetZ(out, util::VectorGetZ(*out) * (color.z * scale.z * colorScale));
    util::VectorSetW(out, util::VectorGetW(*out) * (color.w * alpha));
    if (resource->emitter->waveAlpha) {
        const EmitterUniforms* uniforms = resource->uniforms;
        const float amplitude = uniforms->waveAmplitude[0], cycle = uniforms->waveCycle[0], phaseRandom = uniforms->wavePhaseRandom[0], phase = uniforms->wavePhase[0];
        const float wave = CalculateWave(resource->emitter->waveType, amplitude, cycle, phaseRandom, phase, time, random.x, 1.0f);
        util::VectorSetW(out, util::VectorGetW(*out) * wave);
        if (util::VectorGetW(*out) < 0.0f) util::VectorSetW(out, 0.0f);
        if (util::VectorGetW(*out) > 1.0f) util::VectorSetW(out, 1.0f);
    }
}

// 0x11971a0 _ZN2nn3vfx6detail15CalculateColor1EPKvPNS_4util12Vector4fTypeEPKNS1_15EmitterResourceERKNS4_6Float4Eff
void CalculateColor1(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, float life, float time) {
    util::VectorSetX(out, resource->emitter->color[1][0]);
    util::VectorSetY(out, resource->emitter->color[1][1]);
    util::VectorSetZ(out, resource->emitter->color[1][2]);
    util::VectorSetW(out, resource->emitter->color[1][3]);
    if (!resource->uniforms) return;
    if (resource->emitter->colorType[1] == ColorType_Random) {
        const int i = static_cast<int>(random.x * static_cast<float>(resource->uniforms->color1Count));
        util::VectorSetX(out, resource->uniforms->color1[i].x); util::VectorSetY(out, resource->uniforms->color1[i].y); util::VectorSetZ(out, resource->uniforms->color1[i].z);
    }
    if (resource->emitter->colorType[1] == ColorType_Animation && resource->uniforms->color1Count > 0) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopColor1 ? static_cast<float>(resource->emitter->loopTimeColor1) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->color1, resource->uniforms->color1Count, random.x, time, loopTime, resource->emitter->randomColor1, life);
        util::VectorSetX(out, key.x); util::VectorSetY(out, key.y); util::VectorSetZ(out, key.z);
    }
    if (resource->emitter->alphaType[1] == ColorType_Animation && resource->uniforms->alpha1Count > 0) {
        util::Float3 key;
        const float loopTime = resource->emitter->loopAlpha1 ? static_cast<float>(resource->emitter->loopTimeAlpha1) : 0.0f;
        CalculateKeyAnimation(system, &key, resource->uniforms->alpha1, resource->uniforms->alpha1Count, random.x, time, loopTime, resource->emitter->randomAlpha1, life);
        util::VectorSetW(out, key.x);
    }
    if (resource->emitter->waveAlpha) {
        const EmitterUniforms* uniforms = resource->uniforms;
        const float amplitude = uniforms->waveAmplitude[0], cycle = uniforms->waveCycle[0], phaseRandom = uniforms->wavePhaseRandom[0], phase = uniforms->wavePhase[0];
        const float wave = CalculateWave(resource->emitter->waveType, amplitude, cycle, phaseRandom, phase, time, random.x, 1.0f);
        util::VectorSetW(out, util::VectorGetW(*out) * wave);
        if (util::VectorGetW(*out) < 0.0f) util::VectorSetW(out, 0.0f);
        if (util::VectorGetW(*out) > 1.0f) util::VectorSetW(out, 1.0f);
    }
}

} } }
