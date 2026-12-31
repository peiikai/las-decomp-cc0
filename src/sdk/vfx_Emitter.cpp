// nn::vfx: one emitter, how it gets its first values, and how many particles it needs. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <string.h>
#include "sdk/gfx.h"
#include "sdk/vfx.h"
#include "sdk/g3d_Matrix.h"
namespace nn { namespace vfx { namespace detail {
struct RandomXorshift { u32 x, y, z, w; u32 GetU32() { u32 t = x ^ (x << 11); x = y; y = z; z = w; w = (w ^ (w >> 19)) ^ (t ^ (t >> 8)); return w; } };
RandomXorshift* GetGlobalRandom();                                         // 0x11997b0
bool InitializeEmitter(Emitter** arg);                                     // 0x1187760
inline void SetIdentity(util::Matrix4x3fType* m) { const float32x4_t x = { 1.0f, 0.0f, 0.0f, 0.0f }, y = { 0.0f, 1.0f, 0.0f, 0.0f }, z = { 0.0f, 0.0f, 1.0f, 0.0f }; m->v[0] = x; m->v[1] = y; m->v[2] = z; m->v[3] = vdupq_n_f32(0.0f); }
// 0x118f5d0 _ZN2nn3vfx6detail7Emitter10InitializeEPvPNS1_10EmitterSetEPNS1_15EmitterResourceEiS3_PS2_
bool Emitter::Initialize(void* heap, EmitterSet* set_, EmitterResource* data_, int particleMax_, void* user, Emitter* parent_) {
    set = set_; resource = data_->emitter; data = data_; fade = 1.0f;
    if (data->emitter->isFadeIn) { fadeIn = 0.0f; } else { fadeIn = data->emitter->isFadeInScale ? 0.0f : 1.0f; }
    particleMax = particleMax_; particleBuffer = nullptr; p5e4 = 1; SetIdentity(&matrix); SetIdentity(&matrixRt);
    if (data_->isChild && !data_->emitter->isPerParticle && data_->pluginData != nullptr && (data_->pluginType == 2 || data_->pluginType == 3)) {
        Warning("Lightweight child emitter and history based stripe cannot be combined.\n"); ReportEmitter(this, 0x20000); isFailed = true; return false;
    }
    if (data_->children[0] != nullptr) { for (int i = 0; i < 16; ++i) { childResources[i] = data_->children[i]; } }
    emissionRate[0] = 1.0f; emissionRate[1] = 1.0f; emissionRate[3] = 1.0f; groupId = set_->groupId; p30 = 0; isChild = data_->isChild; isEmitting = true; isVisible = true; viewMask = 0xffffffff; isFull = false; isWaiting = true; isCalculated = true;
    RandomXorshift* global = GetGlobalRandom();
    switch (resource->randomSeedType) {
    case 0: random.Initialize(global->GetU32()); break;
    case 1: random.Initialize(set->randomSeed); break;
    case 2: random.Initialize(resource->randomSeed * 0xdfdc1c35u); break;
    }
    if (!CreateParticles(heap, parent_)) { isFailed = true; return false; }
    emitInterval = 0.0f; position = set->matrix.v[3]; movement = vdupq_n_f32(0.0f); handle = set->handle; color[0] = vdupq_n_f32(1.0f); color[1] = vdupq_n_f32(1.0f);
    Emitter* arg = this; return InitializeEmitter(&arg);
}
inline bool HasCalculateCallback(const Emitter* e) {
    const ResEmitter* r = e->resource; if (r->calculationType != 0) { return false; } if (r->customActionId > 0 && e->customAction != nullptr && e->customAction->calculateParticle != nullptr) { return true; } if (r->customShaderId != 0 && e->customShader != nullptr && e->customShader->calculateParticle != nullptr) { return true; } if (e->data->pluginType > 0 && e->plugin != nullptr) { return e->plugin->calculateParticle != nullptr; } return false;
}
inline size_t GetAttributeAlignment(gfx::detail::Device* device) { gfx::detail::BufferInfo info; info.SetDefault(); info.GetAccess() = 0x44; return gfx::detail::Buffer::GetBufferAlignment(device, info); }
void RemoveAllParticles(Emitter* emitter);                                 // 0x1187810
// 0x118f860 _ZN2nn3vfx6detail7Emitter15CreateParticlesEPvPS2_
bool Emitter::CreateParticles(void* device, Emitter* parent_) {
    hasCallback = HasCalculateCallback(this); int max = particleMax; if (max == 0) { max = GetParticleMax(parent_); if (max == 0) { ReportEmitter(this, 2); return false; } }
    if (particleCapacity != max) {
        RemoveAllParticles(this); if (particleBuffer != nullptr) { dynamicHeap.Free(particleBuffer); particleBuffer = nullptr; } buffers.Finalize();
        const u8 type = resource->calculationType; const bool isDouble = set->system->isDoubleBuffered; int count = max; if (count % 2 == 1) { ++count; } if (type == 2) { count = (count + 31) & ~31; }
        const size_t alignment = GetAttributeAlignment(static_cast<gfx::detail::Device*>(device)); const size_t size = count * sizeof(util::Float4), aligned = util::AlignUp(size, alignment);
        size_t total = aligned * 5; if (type == 0) { total = aligned * 10; if (isDouble) { total = aligned * 15; } } total += aligned; if (isChild) { total += aligned; total += aligned; if (type == 0) { total += aligned; total += aligned; if (isDouble) { total += aligned; total += aligned; } } } if (resource->followType != 0) { total += aligned * 2; total += aligned; } if (!buffers.Initialize(gpuBuffer, total)) { return false; }
        particleBuffers[0].position = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[0].movement = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[0].oldMovement = static_cast<util::Float4*>(buffers.Allocate(size));
        if (type == 0) {
            particleBuffers[1].position = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[1].movement = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[1].oldMovement = static_cast<util::Float4*>(buffers.Allocate(size));
            if (isDouble) { particleBuffers[2].position = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[2].movement = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[2].oldMovement = static_cast<util::Float4*>(buffers.Allocate(size)); }
        } else {
            particleBuffers[1].position = particleBuffers[0].position; particleBuffers[1].movement = particleBuffers[0].movement; particleBuffers[1].oldMovement = particleBuffers[0].oldMovement;
            particleBuffers[2].position = particleBuffers[0].position; particleBuffers[2].movement = particleBuffers[0].movement; particleBuffers[2].oldMovement = particleBuffers[0].oldMovement;
        }
        particleBuffers[0].velocity = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[0].p28 = static_cast<util::Float4*>(buffers.Allocate(size));
        if (type == 0) {
            particleBuffers[1].velocity = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[1].p28 = static_cast<util::Float4*>(buffers.Allocate(size));
            if (isDouble) { particleBuffers[2].velocity = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[2].p28 = static_cast<util::Float4*>(buffers.Allocate(size)); }
        } else {
            particleBuffers[1].velocity = particleBuffers[0].velocity; particleBuffers[1].p28 = particleBuffers[0].p28; particleBuffers[2].velocity = particleBuffers[0].velocity; particleBuffers[2].p28 = particleBuffers[0].p28;
        }
        particleBuffers[0].random = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[1].random = particleBuffers[0].random; particleBuffers[2].random = particleBuffers[0].random;
        if (isChild) {
            particleBuffers[0].color[0] = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[0].color[1] = static_cast<util::Float4*>(buffers.Allocate(size));
            if (type == 0) {
                particleBuffers[1].color[0] = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[1].color[1] = static_cast<util::Float4*>(buffers.Allocate(size));
                if (isDouble) { particleBuffers[2].color[0] = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[2].color[1] = static_cast<util::Float4*>(buffers.Allocate(size)); }
            }
            else { particleBuffers[1].color[0] = particleBuffers[0].color[0]; particleBuffers[1].color[1] = particleBuffers[0].color[1]; particleBuffers[2].color[0] = particleBuffers[0].color[0]; particleBuffers[2].color[1] = particleBuffers[0].color[1]; }
        } else { particleBuffers[0].color[0] = nullptr; particleBuffers[0].color[1] = nullptr; particleBuffers[1].color[0] = nullptr; particleBuffers[1].color[1] = nullptr; }
        if (resource->followType != 0) {
            particleBuffers[0].matrix[0] = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[0].matrix[1] = static_cast<util::Float4*>(buffers.Allocate(size)); particleBuffers[0].matrix[2] = static_cast<util::Float4*>(buffers.Allocate(size));
            particleBuffers[1].matrix[0] = particleBuffers[0].matrix[0]; particleBuffers[1].matrix[1] = particleBuffers[0].matrix[1]; particleBuffers[1].matrix[2] = particleBuffers[0].matrix[2];
            particleBuffers[2].matrix[0] = particleBuffers[0].matrix[0]; particleBuffers[2].matrix[1] = particleBuffers[0].matrix[1]; particleBuffers[2].matrix[2] = particleBuffers[0].matrix[2];
        } else {
            particleBuffers[0].matrix[0] = nullptr; particleBuffers[0].matrix[1] = nullptr; particleBuffers[0].matrix[2] = nullptr; particleBuffers[1].matrix[0] = nullptr; particleBuffers[1].matrix[1] = nullptr; particleBuffers[1].matrix[2] = nullptr;
            particleBuffers[2].matrix[0] = nullptr; particleBuffers[2].matrix[1] = nullptr; particleBuffers[2].matrix[2] = nullptr;
        }
        current = &particleBuffers[static_cast<u32>(p30)];
        const size_t propertySize = count * sizeof(ParticleProperty), recordSize = data->childCount != 0 ? count * sizeof(ParticleRecord) : 0; int arrayCount = 0;
        if (type == 0) { arrayCount = 6; if (isChild) { arrayCount = 8; } if (resource->followType != 0) { arrayCount += 6; } }
        u8* p = static_cast<u8*>(dynamicHeap.Allocate(propertySize + recordSize + arrayCount * size, 32)); particleBuffer = p; if (p == nullptr) { return false; }
        size_t offset = 0; properties = reinterpret_cast<ParticleProperty*>(p); memset(properties, 0, propertySize); offset += propertySize;
        if (type != 0) {
            particles.position = particleBuffers[0].position; particles.movement = particleBuffers[0].movement; particles.oldMovement = particleBuffers[0].oldMovement; particles.velocity = particleBuffers[0].velocity; particles.random = particleBuffers[0].random; particles.p28 = particleBuffers[0].p28;
            particles.color[0] = particleBuffers[0].color[0]; particles.color[1] = particleBuffers[0].color[1]; particles.matrix[0] = particleBuffers[0].matrix[0]; particles.matrix[1] = particleBuffers[0].matrix[1]; particles.matrix[2] = particleBuffers[0].matrix[2];
        } else {
            { u8* q = p + offset; offset += size; particles.position = reinterpret_cast<util::Float4*>(q); } { u8* q = p + offset; offset += size; particles.movement = reinterpret_cast<util::Float4*>(q); } { u8* q = p + offset; offset += size; particles.oldMovement = reinterpret_cast<util::Float4*>(q); }
            { u8* q = p + offset; offset += size; particles.velocity = reinterpret_cast<util::Float4*>(q); } { u8* q = p + offset; offset += size; particles.random = reinterpret_cast<util::Float4*>(q); } { u8* q = p + offset; offset += size; particles.p28 = reinterpret_cast<util::Float4*>(q); }
            if (isChild) { { u8* q = p + offset; offset += size; particles.color[0] = reinterpret_cast<util::Float4*>(q); } { u8* q = p + offset; offset += size; particles.color[1] = reinterpret_cast<util::Float4*>(q); } }
            if (resource->followType != 0) { { u8* q = p + offset; offset += size; particles.matrix[0] = reinterpret_cast<util::Float4*>(q); } { u8* q = p + offset; offset += size; particles.matrix[1] = reinterpret_cast<util::Float4*>(q); } { u8* q = p + offset; offset += size; particles.matrix[2] = reinterpret_cast<util::Float4*>(q); } }
        }
        if (data->childCount != 0) { records = reinterpret_cast<ParticleRecord*>(p + offset); memset(records, 0, recordSize); } else { records = nullptr; }
        particleCapacity = max; nextIndex = 0; particleCount = 0;
    }
    CalculateRandomMatrix(); util::Float3* values = reinterpret_cast<util::Float3*>(animatedScale);
    values[0] = *reinterpret_cast<const util::Float3*>(data->emitter->scaleBase); values[1] = *reinterpret_cast<const util::Float3*>(data->emitter->rotationBase); values[2] = *reinterpret_cast<const util::Float3*>(data->emitter->positionBase);
    { const float* c = data->emitter->color0; animatedColor0[0] = c[0]; animatedColor0[1] = c[1]; animatedColor0[2] = c[2]; } { const float* c = data->emitter->color1; animatedColor1[0] = c[0]; animatedColor1[1] = c[1]; animatedColor1[2] = c[2]; }
    values[11] = *reinterpret_cast<const util::Float3*>(data->emitter->particleScale); values[12] = *reinterpret_cast<const util::Float3*>(data->emitter->volume.formScale); animatedEmissionRate = data->emitter->emissionRate; animatedLife = static_cast<float>(data->emitter->life);
    animatedAlpha0 = data->emitter->color0[3]; animatedAlpha1 = data->emitter->color1[3]; animatedSpeed = data->emitter->speed; directionSpeed = data->emitter->directionSpeed; gravity = data->emitter->gravityScale; return true;
}
inline float GetMaximum(const ResEmitterAnimation* animation, float value) { const int count = animation->count; for (int i = 0; i < count; ++i) { if (value < animation->keys[i].x) { value = animation->keys[i].x; } } return value; }
inline int GetDivideCount(const ResEmitterVolume& volume, int divideType, int count) { if (divideType == 0) { switch (volume.type) { case 2: count *= volume.circleDivide; break; case 13: count *= volume.lineDivide; break; } } return count; }
inline int GetCount(const ResEmitterVolume& volume, float rate, int life, int duration, int interval, bool isOnce, bool isInfinite, u8 calculationType) {
    const float l = static_cast<float>(life); float d = static_cast<float>(duration); if (duration == 0) { d = 1.0f; } const float step = static_cast<float>(interval + 1);
    const int a = static_cast<int>(ceilf(d / step)), b = static_cast<int>(ceilf(l / step)); int times = b; if ((a < b || isInfinite) && isOnce) { times = a; }
    const float first = ceilf(rate * static_cast<float>(times)), more = ceilf(rate); int count = GetDivideCount(volume, volume.divideType, static_cast<int>(more + first));
    if (calculationType == 2 && !isOnce) { count += GetDivideCount(volume, volume.divideType, static_cast<int>(more)); } return count;
}
// 0x1190430 _ZNK2nn3vfx6detail7Emitter14GetParticleMaxEPKS2_
int Emitter::GetParticleMax(const Emitter* parent_) const {
    const ResEmitter* r = resource; int count;
    if (r->isEmittedByDistance) { count = r->particleMax; }
    else {
        float rate = r->emissionRate; if (data->emissionAnimation != nullptr) { rate = GetMaximum(data->emissionAnimation, rate); if (rate < 1.0f) { rate = 1.0f; } }
        const ResEmitterAnimation* animation = data->lifeAnimation; int life = r->life; if (animation != nullptr) { life = static_cast<int>(GetMaximum(animation, static_cast<float>(life))); }
        count = GetCount(r->volume, rate, life, r->emitDuration, r->emitInterval, r->isOneTime, r->isLifeInfinite, r->calculationType);
    }
    if (isChild && !r->isPerParticle) { count *= parent_->particleCapacity; }
    return count;
}
// OPEN 0x1190650 _ZN2nn3vfx6detail7Emitter21CalculateRandomMatrixEv: the order of the instructions is far off, the calculation is right
void Emitter::CalculateRandomMatrix() {
    const ResEmitter* r = resource; util::Vector3fType rotation, scale, translation; 
    { const float x = r->rotationBase[0] + r->rotationRandom[0] * (2.0f * random.GetFloat() - 1.0f), y = r->rotationBase[1] + r->rotationRandom[1] * (2.0f * random.GetFloat() - 1.0f), z = r->rotationBase[2] + r->rotationRandom[2] * (2.0f * random.GetFloat() - 1.0f); util::VectorSet(&rotation, x, y, z); }
    { const float x = r->positionBase[0] + r->positionRandom[0] * (2.0f * random.GetFloat() - 1.0f), y = r->positionBase[1] + r->positionRandom[1] * (2.0f * random.GetFloat() - 1.0f), z = r->positionBase[2] + r->positionRandom[2] * (2.0f * random.GetFloat() - 1.0f); util::VectorSet(&translation, x, y, z); }
    util::VectorSet(&scale, r->scaleBase[0], r->scaleBase[1], r->scaleBase[2]);
    float32x4_t m[3]; util::MatrixFromEuler(m, rotation.v);
    animationMatrixRt.v[0] = m[0]; animationMatrixRt.v[1] = m[1]; animationMatrixRt.v[2] = m[2]; animationMatrixRt.v[3] = translation.v;
    util::MatrixScaleBases(&animationMatrix, animationMatrixRt, scale);
}
// 0x1190a80 _ZN2nn3vfx6detail7Emitter21CalculateEmissionRateEPf
void Emitter::CalculateEmissionRate(float* rate) {
    *rate = static_cast<float>(resource->emitInterval) + 1.0f + static_cast<float>(random.GetS32(resource->emitIntervalRandom)); *rate *= emissionRate[1]; *rate *= set->emissionRate;
    if (resource->isDirectionRandom) { CalculateRandomMatrix(); }
}
// 0x1190cb0 _ZNK2nn3vfx6detail7Emitter10IsFinishedEv
bool Emitter::IsFinished() const {
    if (!set->isManual) { return false; } if (set->p260 < 0) { return false; }
    if (time < emissionRate[2] + static_cast<float>(resource->life) + static_cast<float>(set->p260)) { return false; }
    if (resource->calculationType == 0) { if (aliveCount > 0) { return false; } } return true;
}
} } }
