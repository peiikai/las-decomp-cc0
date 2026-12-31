// nn::vfx: the parts of the calculation of an emitter that do not touch single particles. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include <string.h>
#include <math.h>
#include "sdk/gfx.h"
#include "sdk/vfx.h"
#include "sdk/g3d_Matrix.h"
namespace nn { namespace vfx { namespace detail {
void* GetSamplerSlot(EmitterCalculator::SamplerInfo* info);                // 0x11af940
void CalculateEmitterAnimation(util::Float3* out, bool* isFinished, const ResEmitterAnimation* animation, float time);
inline void SetIdentity(util::Matrix4x3fType* m) { const float32x4_t x = { 1.0f, 0.0f, 0.0f, 0.0f }, y = { 0.0f, 1.0f, 0.0f, 0.0f }, z = { 0.0f, 0.0f, 1.0f, 0.0f }; m->v[0] = x; m->v[1] = y; m->v[2] = z; m->v[3] = vdupq_n_f32(0.0f); }
inline void Copy(util::Matrix4x3fType* out, const util::Matrix4x3fType& m) { *out = m; }
// 0x118ba00 _ZN2nn3vfx6detail17EmitterCalculatorC1EPNS1_6SystemE
EmitterCalculator::EmitterCalculator(System* s) {
    system = s; samplerInfo[0].address[0] = 1; samplerInfo[0].address[1] = 1; samplerInfo[0].address[2] = 0; samplerInfo[0].address[3] = 0; samplerInfo[0].maxLod = 15.99f; samplerInfo[0].lodBias = 0.0f; sampler0 = GetSamplerSlot(&samplerInfo[0]);
    samplerInfo[1].address[0] = 2; samplerInfo[1].address[1] = 2; samplerInfo[1].address[2] = 0; samplerInfo[1].address[3] = 0; samplerInfo[1].maxLod = 15.99f; samplerInfo[1].lodBias = 0.0f; sampler1 = GetSamplerSlot(&samplerInfo[1]);
}
// OPEN 0x118ba70 _ZNK2nn3vfx6detail17EmitterCalculator23CalculateAnimatedMatrixEPKNS1_7EmitterEPNS_4util14Matrix4x3fTypeES8_: the calculation is right, the order of the instructions is far off
void EmitterCalculator::CalculateAnimatedMatrix(const Emitter* e, util::Matrix4x3fType* out, util::Matrix4x3fType* outRt) const {
    SetIdentity(out); SetIdentity(outRt); util::Vector3fType scale, rotation, translation; scale.v = util::LoadFloat3(e->animatedScale);
    if (e->data->p290[1] != nullptr) { const float unit = util::detail::FloatPi / util::detail::FloatDegree180; util::VectorSet(&rotation, e->animatedRotation[0] * unit, e->animatedRotation[1] * unit, e->animatedRotation[2] * unit); }
    else { rotation.v = util::LoadFloat3(e->animatedRotation); }
    translation.v = util::LoadFloat3(e->animatedPosition); util::MatrixFromEuler(outRt->v, rotation.v); outRt->v[3] = translation.v; util::MatrixScaleBases(out, *outRt, scale);
}
// 0x118c040 _ZN2nn3vfx6detail17EmitterCalculator13CopyParticlesEPNS1_7EmitterE
void EmitterCalculator::CopyParticles(Emitter* e) {
    if (e->resource->calculationType != 0) { return; }
    ParticleArrays* to = e->current; const size_t size = e->particleCount * sizeof(util::Float4);
    memcpy(to->position, e->particles.position, size); memcpy(to->movement, e->particles.movement, size); memcpy(to->oldMovement, e->particles.oldMovement, size);
    memcpy(to->random, e->particles.random, size); memcpy(to->velocity, e->particles.velocity, size); memcpy(to->p28, e->particles.p28, size);
    if (to->color[0] != nullptr) { memcpy(to->color[0], e->particles.color[0], size); memcpy(to->color[1], e->particles.color[1], size); }
    if (to->matrix[0] != nullptr) { memcpy(to->matrix[0], e->particles.matrix[0], size); memcpy(to->matrix[1], e->particles.matrix[1], size); memcpy(to->matrix[2], e->particles.matrix[2], size); }
}
inline void CallUpdateMatrices(Emitter* emitter) {
    Emitter* arg = emitter; const CallbackSet *plugin = emitter->plugin, *action = emitter->customAction, *shader = emitter->customShader;
    if (plugin != nullptr && plugin->updateMatrices != nullptr) { plugin->updateMatrices(&arg); } if (action != nullptr && action->updateMatrices != nullptr) { action->updateMatrices(&arg); } if (shader != nullptr && shader->updateMatrices != nullptr) { shader->updateMatrices(&arg); }
}
// 0x118c140 _ZN2nn3vfx6detail17EmitterCalculator14UpdateMatricesEPNS1_7EmitterE
void EmitterCalculator::UpdateMatrices(Emitter* e) {
    if (e->isChild) {
        if (e->resource->isPerParticle) {
            if (e->data->p2) { util::Matrix4x3fType m, rt; CalculateAnimatedMatrix(e, &m, &rt); Copy(&e->matrix, m); Copy(&e->matrixRt, rt); } else { Copy(&e->matrix, e->animationMatrix); Copy(&e->matrixRt, e->animationMatrixRt); }
            const Emitter* parent = e->parent; e->matrix.v[3] = vaddq_f32(e->matrix.v[3], e->p5c0); e->matrixRt.v[3] = e->matrix.v[3];
            if (parent->resource->followType != 1) { util::MatrixMultiply(&e->matrix, e->matrix, parent->matrix); util::MatrixMultiply(&e->matrixRt, e->matrixRt, parent->matrixRt); }
        } else {
            if (e->data->p2) { util::Matrix4x3fType m, rt; CalculateAnimatedMatrix(e, &m, &rt); Copy(&e->matrix, m); Copy(&e->matrixRt, rt); } else { Copy(&e->matrix, e->animationMatrix); Copy(&e->matrixRt, e->animationMatrixRt); }
            const Emitter* parent = e->parent; if (parent->resource->followType != 1) { util::MatrixMultiply(&e->matrix, e->matrix, parent->matrix); util::MatrixMultiply(&e->matrixRt, e->matrixRt, parent->matrixRt); }
        }
    } else {
        const EmitterSet* set = e->set;
        if (e->data->p2) { util::Matrix4x3fType m, rt; CalculateAnimatedMatrix(e, &m, &rt); util::MatrixMultiply(&e->matrix, m, set->matrix); util::MatrixMultiply(&e->matrixRt, rt, set->matrixRt); }
        else if (set->isDirty) { util::MatrixMultiply(&e->matrix, e->animationMatrix, set->matrix); util::MatrixMultiply(&e->matrixRt, e->animationMatrixRt, set->matrixRt); }
    }
    CallUpdateMatrices(e);
}
inline void StoreMatrix4x4(float* rows, const util::Matrix4x3fType& m) {
    float32x4x2_t xz, yw; const float32x4_t r0 = vcombine_f32(vget_low_f32(m.v[0]), float32x2_t{ m.v[0][2], 0.0f }), r1 = vcombine_f32(vget_low_f32(m.v[1]), float32x2_t{ m.v[1][2], 0.0f }), r2 = vcombine_f32(vget_low_f32(m.v[2]), float32x2_t{ m.v[2][2], 0.0f }), r3 = vcombine_f32(vget_low_f32(m.v[3]), float32x2_t{ m.v[3][2], 1.0f }); xz.val[0] = vzip1q_f32(r0, r2); xz.val[1] = vzip2q_f32(r0, r2); yw.val[0] = vzip1q_f32(r1, r3); yw.val[1] = vzip2q_f32(r1, r3);
    { float32x2x2_t x; x.val[0] = vget_low_f32(xz.val[0]); x.val[1] = vget_low_f32(yw.val[0]); vst2_f32(rows, x); } { float32x2x2_t x; x.val[0] = vget_high_f32(xz.val[0]); x.val[1] = vget_high_f32(yw.val[0]); vst2_f32(rows + 4, x); }
    { float32x2x2_t x; x.val[0] = vget_low_f32(xz.val[1]); x.val[1] = vget_low_f32(yw.val[1]); vst2_f32(rows + 8, x); } { float32x2x2_t x; x.val[0] = vget_high_f32(xz.val[1]); x.val[1] = vget_high_f32(yw.val[1]); vst2_f32(rows + 12, x); }
}
inline float GetFadeAlpha(const Emitter* e) { float a = e->data->emitter->isFadeIn ? e->fadeIn : 1.0f; if (e->data->emitter->isFadeOut) { a *= e->fade; } return a; }
inline float GetFadeScale(const Emitter* e) { float a = e->data->emitter->isFadeInScale ? e->fadeIn : 1.0f; if (e->data->emitter->isFadeOutScale) { a *= e->fade; } return a; }
// OPEN 0x118da70 _ZN2nn3vfx6detail17EmitterCalculator14UpdateUniformsEffPNS1_7EmitterE: 2 words: the order in which the three parts of the colour are multiplied
void EmitterCalculator::UpdateUniforms(float step_, float emitterStep, Emitter* e) {
    const EmitterSet* set = e->set;
    const float32x4_t c0 = e->color[0];
    float32x4_t color0 = { e->animatedColor0[0] * c0[0] * set->p100[0], e->animatedColor0[1] * c0[1] * set->p100[1], e->animatedColor0[2] * c0[2] * set->p100[2], e->animatedAlpha0 * c0[3] };
    float32x4_t color1 = { e->animatedColor1[0] * e->color[1][0] * set->p100[0], e->animatedColor1[1] * e->color[1][1] * set->p100[1], e->animatedColor1[2] * e->color[1][2] * set->p100[2], e->animatedAlpha1 * e->color[1][3] };
    EmitterDynamicUniforms* u = e->uniforms[static_cast<u32>(e->p30)];
    if (e->isChild) {
        const Emitter* parent = e->parent; const ResEmitter* r = e->data->emitter;
        if (r->inheritAlpha[0] && r->inheritAlphaAlways[0]) { color0[3] *= parent->animatedAlpha0; } if (r->inheritAlpha[1] && r->inheritAlphaAlways[1]) { color1[3] *= parent->animatedAlpha1; }
    }
    u->color[0] = color0; u->color[1] = color1;
    float alpha = set->p100[3] * GetFadeAlpha(e); const ResEmitter* r = e->data->emitter;
    if ((r->inheritAlpha[0] && r->inheritAlphaAlways[0]) || (r->inheritAlpha[1] && r->inheritAlphaAlways[1])) { alpha *= GetFadeAlpha(e->parent); }
    const float scale = GetFadeScale(e);
    if (e->set->system->isTimeFixed) { u->time = e->time48; } else { u->time = e->time; } u->particleCount = static_cast<float>(e->particleCount); u->p28 = emitterStep; u->p2c = step_;
    if (step_ == 0.0f && e->time > 0.0f) { if (!e->set->system->isTimeFixed) { u->time = e->time - e->step; } u->p2c = e->step; }
    u->alpha = alpha; u->scale[0] = scale * set->scaleTotal[0]; u->scale[1] = scale * set->scaleTotal[1]; u->scale[2] = scale * set->scaleTotal[2];
    StoreMatrix4x4(u->matrix, e->matrix); StoreMatrix4x4(u->matrixRt, e->matrixRt);
}
// 0x118bd10 _ZN2nn3vfx6detail17EmitterCalculator13EmitParticlesEPfS3_S3_PvPNS1_7EmitterEfb
void EmitterCalculator::EmitParticles(float* timer, float* rest, float* interval, void* arg, Emitter* e, float step, bool isForced) {
    const ResEmitter* r = e->resource; EmitterSet* set = e->set;
    if (r->isEmittedByDistance) {
        if (!set->p265) { return; }
        const util::Vector3fType movement = { e->movement }; const float length = util::VectorLength(movement); float left = *rest; float moved = length < r->emitDistanceMargin ? 0.0f : length;
        if (moved == 0.0f) { moved = r->emitDistanceMin; } else if (moved < r->emitDistanceMin) { moved = length * r->emitDistanceMin / length; } else if (r->emitDistanceMax < moved) { moved = length * r->emitDistanceMax / length; }
        left += moved;
        if (r->emitDistance != 0.0f) {
            const int count = static_cast<int>(left / r->emitDistance);
            if (count > 0) {
                const float32x4_t from = e->position, to = e->matrix.v[3], delta = vsubq_f32(from, to);
                for (int i = 0; i < count; ++i) {
                    left -= e->resource->emitDistance; const float ratio = moved != 0.0f ? left / moved : 0.0f; const float32x4_t p = vfmaq_n_f32(to, delta, ratio);
                    e->matrixRt.v[3] = p; e->matrix.v[3] = p; Emit(arg, e, 1, isForced, nullptr); e->matrixRt.v[3] = to; e->matrix.v[3] = to;
                }
                e->emissionRate[2] = e->time;
            }
        }
        *rest = left; return;
    }
    if (*timer >= *interval) {
        const float over = *timer - *interval; const float percent = static_cast<float>(r->emissionRateRandom) / -100.0f; const float change = r->emissionRate * percent * e->random.GetFloat(); float rate = (static_cast<u32>(r->volume.type - 5) < 2 ? r->emissionRate : e->animatedEmissionRate); rate += change; rate = rate * e->emissionRate[0] * set->speed; const float sum = *rest + rate; *rest = sum < 0.0f ? 0.0f : sum; const int count = static_cast<int>(*rest); if (count == 0) { *timer = 0.0f; return; }
        Emit(arg, e, count, isForced, nullptr); e->CalculateEmissionRate(interval); e->set->isDirty = 1; *rest -= static_cast<float>(count); *timer = over + step; e->emissionRate[2] = e->time;
    } else { *timer += step; }
}
void CalculateParticle(const void* system, util::Vector3fType* position, util::Vector3fType* velocity, float* createTime, float* life, Emitter* emitter, int index, const util::Vector3fType& initialPosition, const util::Vector3fType& initialVelocity, float time);        // 0x1195ae0
inline void GetParticleCallbacks(ParticleRemoveCallback* remove, ParticleRemoveCallback* calculate, const CallbackSet* set) { if (set != nullptr) { *remove = set->removeParticle; *calculate = reinterpret_cast<ParticleRemoveCallback>(set->calculateParticle); } else { *calculate = nullptr; *remove = nullptr; } }
inline void ResetMatrices(Emitter* e) { Copy(&e->matrix, e->animationMatrix); Copy(&e->matrixRt, e->animationMatrixRt); }
// OPEN 0x118cf60 _ZN2nn3vfx6detail17EmitterCalculator18CalculateParticlesEPNS1_7EmitterE: 12 words, two pairs of registers are exchanged
void EmitterCalculator::CalculateParticles(Emitter* e) {
    ParticleRemoveCallback remove0, remove1, remove2, calculate0, calculate1, calculate2; GetParticleCallbacks(&remove0, &calculate0, e->plugin); GetParticleCallbacks(&remove1, &calculate1, e->customAction); GetParticleCallbacks(&remove2, &calculate2, e->customShader);
    const bool hasRemove = remove0 != nullptr || remove1 != nullptr || remove2 != nullptr, hasCalculate = calculate0 != nullptr || calculate1 != nullptr || calculate2 != nullptr; int alive = 0;
    for (int i = 0; i < e->particleCount; ++i) {
        ParticleProperty* p = &e->properties[i]; if (p->p0 == 0) { continue; }
        ParticleRecord* records = e->records; const float time = e->time - p->createTime, oldLife = p->life;
        if (time >= oldLife) {
            if (hasRemove) {
                ParticleRemoveArg arg(e, time, oldLife, i); arg.emitterData = p->emitterData; arg.emitterSetData = p->emitterSetData;
                if (remove0 != nullptr) { remove0(&arg); } if (remove1 != nullptr) { remove1(&arg); } if (remove2 != nullptr) { remove2(&arg); }
                e->properties[i].emitterSetData = nullptr; e->properties[i].emitterData = nullptr;
            }
            p->p0 = 0;
        } else {
            float createTime, life; util::Vector3fType position, velocity, oldPosition; oldPosition.v = util::LoadFloat3(&e->particles.position[i]); createTime = p->createTime; life = p->life;
            position.v = util::LoadFloat3(&e->particles.position[i]); velocity.v = util::LoadFloat3(&e->particles.movement[i]);
            CalculateParticle(this, &position, &velocity, &createTime, &life, e, i, position, velocity, time);
            util::StoreFloat3(&e->particles.position[i], position.v); util::StoreFloat3(&e->particles.movement[i], velocity.v); p->createTime = createTime; p->life = life;
            if (hasCalculate) {
                ParticleRemoveArg arg(e, time, oldLife, i); arg.emitterData = e->properties[i].emitterData; arg.emitterSetData = e->properties[i].emitterSetData;
                if (calculate0 != nullptr) { calculate0(&arg); } if (calculate1 != nullptr) { calculate1(&arg); } if (calculate2 != nullptr) { calculate2(&arg); }
                e->properties[i].emitterData = arg.emitterData;
            }
            e->particles.position[i].w = p->life; e->particles.movement[i].w = p->createTime;
            const float32x4_t moved = vsubq_f32(position.v, oldPosition.v);
            if (fabsf(vgetq_lane_f32(moved, 0)) > 0.0001f || fabsf(vgetq_lane_f32(moved, 1)) > 0.0001f || fabsf(vgetq_lane_f32(moved, 2)) > 0.0001f) { util::StoreFloat3(&e->particles.oldMovement[i], moved); }
            for (int k = 0; k < e->data->childCount; ++k) {
                Emitter* child = records[i].child[k]; if (child == nullptr) { break; }
                if (child->calculator == nullptr) { continue; } const ResEmitter* r = child->resource; if (r->isPerParticle) { continue; } if (p->p0 == 0) { continue; }
                const float t = records[i].p80;
                if (child->time == 0.0f) { if (child->data->p2) { util::Matrix4x3fType m, rt; CalculateAnimatedMatrix(child, &m, &rt); Copy(&child->matrix, m); Copy(&child->matrixRt, rt); } else { ResetMatrices(child); } }
                const float start = p->life * (static_cast<float>(r->emitStartRandom) / 100.0f); if (!(start <= t)) { continue; }
                u8* isEmitted = &records[i].isEmitted[k];
                if (r->isOneTime ? start + static_cast<float>(r->emitDuration) <= t : (p->life <= t && child->isChild)) { if (*isEmitted) { continue; } }
                util::Vector3fType birthPosition, birthVelocity; birthPosition.v = util::LoadFloat3(&e->particles.position[i]); birthVelocity.v = util::LoadFloat3(&e->particles.movement[i]);
                if (e->resource->followType == 1) {
                    { util::Matrix4x3fType m; LoadParticleMatrix(&m, e->particles, i); util::VectorTransform(&birthPosition, birthPosition, m); }
                    { util::Matrix4x3fType m; LoadParticleMatrix(&m, e->particles, i); m.v[3] = vdupq_n_f32(0.0f); util::VectorTransform(&birthVelocity, birthVelocity, m); }
                }
                child->birthPosition = &birthPosition.v; child->birthVelocity = &birthVelocity.v; child->parentParticleIndex = i;
                if (t != 0.0f && r->isEmittedByDistance) { child->movement = util::LoadFloat3(&e->particles.oldMovement[i]); }
                float *timer = &records[i].emitTimer[k], *rest = &records[i].emitRest[k], *interval = &records[i].emitInterval[k]; const float step = e->step;
                if (child->resource->followType == 1 && e->resource->followType != 1) { ResetMatrices(child); util::MatrixMultiply(&child->matrix, child->matrix, e->matrix); util::MatrixMultiply(&child->matrixRt, child->matrixRt, e->matrixRt); }
                child->calculator->EmitParticles(timer, rest, interval, isEmitted, child, step, false);
                child->parentParticleIndex = -1; child->birthPosition = nullptr; child->birthVelocity = nullptr;
            }
            ++alive;
        }
        if (e->childResources[0] != nullptr && p->p0 != 0) {
            for (int k = 0; k < e->data->childCount; ++k) {
                Emitter* child = records[i].child[k];
                if (child != nullptr && e->childResources[k]->emitter->isPerParticle && child->calculator != nullptr && child->parentIndex == e->createIndex) {
                    child->parentTime = e->time - p->createTime; child->parentLife = p->life;
                    if (e->resource->followType != 0) {
                        util::Matrix4x3fType m; if (e->particles.matrix[0] != nullptr && i <= e->particleCount) { LoadParticleMatrix(&m, e->particles.matrix[0], e->particles.matrix[1], e->particles.matrix[2], i); }
                        util::Vector3fType place; place.v = util::LoadFloat3(&e->particles.position[i]);
                        if (e->resource->followType == 1) { child->p5c0 = vaddq_f32(m.v[3], util::TransformNormal(place.v, m)); } else { child->p5c0 = place.v; }
                    } else { child->p5c0 = util::LoadFloat3(&e->particles.position[i]); }
                    const float32x4_t direction = util::LoadFloat3(&e->particles.movement[i]); const util::Matrix4x3fType rt = e->matrixRt; child->parentMovement = util::TransformNormal(direction, rt);
                }
            }
        }
    }
    if (alive == 0) { e->particleCount = 0; e->nextIndex = 0; }
    e->aliveCount = alive; CopyParticles(e);
}
struct CalculateArg { Emitter* emitter; bool isSelected; }; typedef bool (*CalculateCallback)(CalculateArg* arg);
int GetStripeLife(const Emitter* emitter); int GetSuperStripeLife(const Emitter* emitter);        // 0x119e940, 0x11a4130, guesses
// 0x118c650 _ZN2nn3vfx6detail17EmitterCalculator9CalculateEfPNS1_7EmitterEibbb
bool EmitterCalculator::Calculate(float step, Emitter* e, int bufferIndex, bool isFading, bool isEmitting, bool isForced) {
    const ResEmitter* r = e->resource; EmitterSet* set = e->set; const u32 emitStart = r->emitStart; const float time = e->time; const u32 emitDuration = r->emitDuration; const bool isSelected = e->SelectBuffer(bufferIndex); const u32 emitEnd = emitDuration + emitStart;
    if (isSelected) { e->p50 = step; } else if (e->p1) { e->p50 += step; }
    if (e->p7) { return false; }
    if (time > 0.0f && e->set->system->isTimeFixed) { e->time48 += step; }
    {
        CalculateArg arg; arg.emitter = e; arg.isSelected = isSelected; const CallbackSet *plugin = e->plugin, *action = e->customAction, *shader = e->customShader;
        if (plugin != nullptr && plugin->p10 != nullptr) { reinterpret_cast<CalculateCallback>(plugin->p10)(&arg); } if (action != nullptr && action->p10 != nullptr) { reinterpret_cast<CalculateCallback>(action->p10)(&arg); } if (shader != nullptr && shader->p10 != nullptr) { reinterpret_cast<CalculateCallback>(shader->p10)(&arg); }
    }
    float start = static_cast<float>(emitStart), end = static_cast<float>(emitEnd); e->step = step;
    if (e->isChild && e->resource->isPerParticle) { start = e->parentLife * (static_cast<float>(r->emitStartRandom) / 100.0f); end = e->parentLife; if (r->isOneTime) { end = start + static_cast<float>(r->emitDuration); } }
    e->childParticleCount = 0;
    if (e->data->p1 && (!e->isChild || e->resource->isPerParticle)) {
        const float t = e->set->system->isTimeFixed ? e->time48 : e->time;
        for (int i = 0; i < 14; ++i) {
            const ResEmitterAnimation* a = e->data->animations[i];
            if (a != nullptr && a->p0 && (!e->animation.isFinished[i] || a->isLoop)) { CalculateEmitterAnimation(reinterpret_cast<util::Float3*>(e->animatedScale) + i, &e->animation.isFinished[i], a, t); ++e->childParticleCount; }
        }
        { const ResEmitterAnimation* a = e->data->animations[9]; if (a != nullptr && a->p0 && (!e->animation.isFinished[9] || a->isLoop)) { e->animatedSpeed *= set->p1e8[0]; } }
        { const ResEmitterAnimation* a = e->data->animations[12]; if (a != nullptr && a->p0 && (!e->animation.isFinished[12] || a->isLoop)) { e->animatedFormScale[0] *= set->pe0[0]; e->animatedFormScale[1] *= set->pe0[1]; e->animatedFormScale[2] *= set->pe0[2]; } }
        if (e->childParticleCount > 0) { const float life = static_cast<float>(e->data->emitter->life); if (e->animatedLife > life) { e->animatedLife = life; } }
    } else {
        e->animatedSpeed = e->data->emitter->speed * set->p1e8[0]; const ResEmitter* x = e->data->emitter;
        e->animatedFormScale[0] = x->volume.formScale[0] * set->pe0[0]; e->animatedFormScale[1] = x->volume.formScale[1] * set->pe0[1]; e->animatedFormScale[2] = x->volume.formScale[2] * set->pe0[2];
    }
    UpdateMatrices(e);
    if (time == 0.0f) { e->position = e->matrix.v[3]; }
    if (e->time != 0.0f) {
        util::Matrix4x3fType inverse; util::MatrixInverse(&inverse, e->matrix); util::Vector3fType to, from; to.v = e->matrix.v[3]; from.v = e->position;
        util::VectorTransform(&to, to, inverse); util::VectorTransform(&from, from, inverse); e->movement = vsubq_f32(to.v, from.v);
    }
    if ((r->isFadeIn || r->isFadeInScale) && e->fadeIn < 1.0f) { if (r->fadeInTime > 0) { e->fadeIn += step / static_cast<float>(r->fadeInTime); if (e->fadeIn > 1.0f) { e->fadeIn = 1.0f; } } else { e->fadeIn = 1.0f; } }
    if (isFading || e->isFading) {
        if (r->p754) { isEmitting = false; }
        if (r->isFadeOut || r->isFadeOutScale) { if (r->fadeOutTime <= 0) { e->fade = 0.0f; return false; } e->fade -= step / static_cast<float>(r->fadeOutTime); if (e->fade < 0.0f) { e->fade = 0.0f; return false; } }
    }
    e->isFull = false;
    if (!e->isChild && set->isManual && set->emissionCount > 0) {
        e->emissionRate[2] = e->time; const float percent = static_cast<float>(e->resource->emissionRateRandom) / 100.0f; const float change = e->resource->emissionRate * percent * e->random.GetFloat();
        for (int i = 0; i < set->emissionCount; ++i) { const float count = (e->resource->emissionRate - change) * e->emissionRate[0]; Emit(&e->p1, e, static_cast<int>(count * *reinterpret_cast<const float*>(reinterpret_cast<const u8*>(&set->emissions[i]) + 0x58)), false, &set->emissions[i]); }
    }
    if (isEmitting && e->isVisible) {
        if (e->isChild ? (start <= time && e->resource->isPerParticle) : start <= time) {
            if (!((r->isOneTime || e->isChild) && end <= time && e->p1)) { EmitParticles(&e->emitTimer, &e->emitRest, &e->emitInterval, &e->p1, e, step, false); }
        }
    }
    if (e->data->childCount > 0) { for (int i = 0; i < e->particleCount; ++i) { if (e->properties[i].p0 != 0) { e->records[i].p80 += step; } } }
    if (r->calculationType == 0 || ((r->calculationType == 2) & isForced)) { e->calculator->CalculateParticles(e); } else { e->aliveCount = e->particleCount; }
    {
        Emitter* arg = e; const CallbackSet *plugin = e->plugin, *action = e->customAction, *shader = e->customShader;
        if (plugin != nullptr && plugin->p20[0] != nullptr) { reinterpret_cast<EmitterCallback>(plugin->p20[0])(&arg); } if (action != nullptr && action->p20[0] != nullptr) { reinterpret_cast<EmitterCallback>(action->p20[0])(&arg); } if (shader != nullptr && shader->p20[0] != nullptr) { reinterpret_cast<EmitterCallback>(shader->p20[0])(&arg); }
    }
    if (e->particleCount > 0 || e->data->pluginData != nullptr) { UpdateUniforms(e->step, e->p50, e); }
    e->position = e->matrix.v[3]; e->time += step;
    if (e->isChild && !e->resource->isPerParticle) {
        if (e->isFinished == 1) { if (time > start + e->emissionRate[2] + static_cast<float>(r->life)) { return false; } }
        return true;
    }
    if (r->isOneTime && !set->isManual) {
        if (r->isLifeInfinite == 1) { return true; }
        float last = end + static_cast<float>(r->life); if (r->isFadeOut || r->isFadeOutScale) { last += static_cast<float>(static_cast<u32>(r->fadeOutTime)); }
        if (e->data->pluginType > 0) { switch (e->data->pluginType) { case 2: last += static_cast<float>(GetStripeLife(e)); break; case 3: last += static_cast<float>(GetSuperStripeLife(e)); break; } }
        return !(time > last);
    }
    if (isFading || e->isFading || e->isChild) { if (time > start + e->emissionRate[2] + static_cast<float>(r->life)) { return false; } }
    if (set->isManual && e->IsFinished()) { return false; }
    return true;
}
} } }
