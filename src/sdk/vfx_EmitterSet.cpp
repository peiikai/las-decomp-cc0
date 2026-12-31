// nn::vfx: a set of emitters, how it is made, moved on by one frame and drawn. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
struct RandomXorshift { u32 x, y, z, w; u32 GetU32() { u32 t = x; x = y; y = z; z = w; t ^= t << 11; t ^= t >> 8; t ^= w; w = t ^ (w >> 19); return w; } };
RandomXorshift* GetGlobalRandom();                                         // 0x11997b0
bool SetupEmitterResource(EmitterResource* resource, ResourceData* file);  // 0x1189d20
int GetSuperStripeCount(Emitter* emitter); int GetStripeCount(Emitter* emitter);          // 0x11a4160, 0x119e970
inline void SetIdentity(util::Matrix4x3fType* m) { const float32x4_t x = { 1.0f, 0.0f, 0.0f, 0.0f }, y = { 0.0f, 1.0f, 0.0f, 0.0f }, z = { 0.0f, 0.0f, 1.0f, 0.0f }; m->v[0] = x; m->v[1] = y; m->v[2] = z; m->v[3] = vdupq_n_f32(0.0f); }
inline CallbackSet* GetCallbackSet(System*& system_, u32 id) { const size_t i = id; System* system = system_; return system->hasCallback[i] ? &system->callbacks[i] : nullptr; }
// OPEN 0x1187a30 _ZN2nn3vfx6detail10EmitterSet10InitializeEiiiiiPv: 15 words: the order of the stores of the start values
bool EmitterSet::Initialize(int id_, int handle_, int resourceId_, int groupId_, int flags_, void* user_) {
    ResourceData* file = system->resources[resourceId_];
    if (file == nullptr || !file->isReady) { Warning("The Resource is not found in VfxSystem. ResourceId : %d.\n", resourceId_); return false; }
    heap = file->heap; const EmitterSetData* d = nullptr;
    if (file->setCount > id_) { d = file->replacedSets[id_]; if (d == nullptr) { d = &file->sets[id_]; } }
    data = d;
    if (data == nullptr) { Warning("The EmitterSet is not found in this resource. EmitterSet Id : %d. ResourceId : %d\n", id_, resourceId_); return false; }
    for (EmitterResource* e = data->first; e != nullptr; e = e->next) {
        if (!SetupEmitterResource(e, file)) { Warning("EmitterResource Setup Failed.\n"); return false; }
        for (int i = 0; i < e->childCount; ++i) { if (!SetupEmitterResource(e->children[i], file)) { Warning("EmitterResource Setup Failed.\n"); return false; } }
    }
    const float32x4_t one3 = { 1.0f, 1.0f, 1.0f, 0.0f };
    isPaused = false; isEndless = false; id = id_; hasFadingEmitter = false; isDelayed = false; alpha = 0x80; groupId = groupId_; handle = handle_; isCalculated = true; resourceId = resourceId_; delayed = nullptr; isVisible = true; last = nullptr; previous = nullptr; user = user_; pd = 0; drawPathMask = 0; p170 = 0; delay = 0; first = nullptr; createCount = 0; p265 = 1; p210 = 1.0f; p1c0 = 0; scaleTotal = one3; statistics.Clear(); livingCount = 0; next = nullptr; p48 = -1; speed = 1.0f; p58 = 1.0f; p40 = 0; viewMask = 0; isManual = false; emissionRate = 1.0f; step = 1.0f; pe0 = one3; p_f0 = one3; p110 = vdupq_n_f32(0.0f); emissionCount = 0; p220 = vdupq_n_f32(0.0f);
    initializeCallback = system->initializeCallback; finalizeCallback = system->finalizeCallback; isDirty = 0; flags = flags_; emissions = nullptr;
    SetIdentity(&matrix); SetIdentity(&matrixRt); CreateEmitters();
    p1e8[0] = 1.0f; p1e8[1] = 1.0f; p100 = vdupq_n_f32(1.0f); p120 = one3; p130 = one3; p210 = 1.0f; isDirty = 1; p1f0 = vdupq_n_f32(0.0f);
    if (initializeCallback != nullptr) { EmitterSetArg arg = { system, this }; initializeCallback(&arg); }
    return true;
}
// 0x1187cd0 _ZN2nn3vfx6detail10EmitterSet14CreateEmittersEv
void EmitterSet::CreateEmitters() {
    emitterCount = data->emitterCount; randomSeed = GetGlobalRandom()->GetU32();
    for (EmitterResource* e = data->first; e != nullptr; e = e->next) {
        Emitter* emitter = CreateEmitter(e, flags, nullptr, -1); if (emitter == nullptr) { continue; }
        ++livingCount; ++statistics.emitterCount; if (!e->emitter->isOneTime) { isEndless = true; }
        for (int i = 0; i < emitter->data->childCount; ++i) {
            EmitterResource* c = emitter->data->children[i]; c = const_cast<EmitterResource*>(emitter->childResources[i]);
            if (c == nullptr || c->emitter->isPerParticle) { continue; }
            if (Emitter* child = CreateEmitter(c, 0, emitter, i)) {
                child->parentIndex = emitter->createIndex; child->parentParticle = -1; SetIdentity(&child->matrix); SetIdentity(&child->matrixRt);
                child->parentLife = emitter->resource->life; child->p560 = 0; child->p558 = -1;
                child->p570 = nullptr; child->p578 = nullptr; child->p580 = nullptr; child->p588 = nullptr; child->p590 = vdupq_n_f32(1.0f); child->p5a0 = nullptr; child->p5a8 = nullptr; child->p5b0 = nullptr; child->p5b8 = nullptr;
            }
        }
    }
    isCreated = true;
}
inline CallbackSet* GetActionSet(System*& system_, u32 id) { const size_t i = id - 1; System* system = system_; return system->hasCallback[i] ? &system->callbacks[i] : nullptr; }
// 0x1187eb0 _ZN2nn3vfx6detail10EmitterSet13CreateEmitterEPNS1_15EmitterResourceEiPNS1_7EmitterEi
Emitter* EmitterSet::CreateEmitter(EmitterResource* resource, int particleMax, Emitter* parent, int childIndex) {
    Emitter* emitter = system->AllocateEmitter(); if (emitter == nullptr) { return nullptr; }
    const int plugin = resource->pluginType - 1; if (plugin >= 0) { emitter->plugin = &system->GetPluginCallbacks()[static_cast<u32>(plugin)]; }
    const int shaderId = resource->emitter->customShaderId;
    if (shaderId != 0) { if (const CallbackSet* c = GetCallbackSet(system, shaderId + 8)) { emitter->customShader = c; } else { Warning("CustomShader Callback is not established. CustomShaderID : %d\n", shaderId); } }
    else if (const CallbackSet* c = GetCallbackSet(system, 8)) { emitter->customShader = c; }
    const int actionId = resource->emitter->customActionId, action = actionId - 1;
    if (action >= 0) {
        if (resource->customActionData != nullptr) { if (const CallbackSet* c = GetActionSet(system, actionId)) { emitter->customAction = c; } else { Warning("CustomAction Callback is not established. CustomActionID : %d\n", actionId); } }
        else { emitter->set = this; ReportEmitter(emitter, 0x10); }
    }
    if (!emitter->Initialize(heap, this, resource, particleMax, user, parent)) {
        const bool isCalled = !emitter->isFailed; if (emitter->isFailed) { Warning("Emitter Initialize Failed.\n"); }
        emitter->Finalize(heap, isCalled); system->FreeEmitter(emitter); return nullptr;
    }
    system->AddEmitter(emitter); emitter->SetDrawPath(resource->emitter->drawPath); emitter->childIndex = childIndex;
    if (emitter->isChild) {
        emitter->parent = parent;
        if (parent->lastChild[childIndex] == nullptr) { parent->lastChild[childIndex] = emitter; emitter->previous = nullptr; emitter->next = nullptr; }
        else { parent->lastChild[childIndex]->next = emitter; emitter->previous = parent->lastChild[childIndex]; parent->lastChild[childIndex] = emitter; emitter->next = nullptr; }
        if (parent->firstChild[childIndex] == nullptr) { parent->firstChild[childIndex] = emitter; }
    } else {
        if (last == nullptr) { last = emitter; emitter->previous = nullptr; emitter->next = nullptr; }
        else { last->next = emitter; emitter->previous = last; last = emitter; emitter->next = nullptr; }
        if (first == nullptr) { first = emitter; }
    }
    emitter->createIndex = createCount; ++createCount; return emitter;
}
// 0x1188120 _ZN2nn3vfx6detail10EmitterSet14RemoveEmittersEPNS1_7EmitterE
bool EmitterSet::RemoveEmitters(Emitter* emitter) {
    while (emitter != nullptr) {
        Emitter* e = emitter; emitter = e->next; if (e->handle != handle || e->calculator == nullptr) { continue; }
        for (int i = 0; i < 16; ++i) { Emitter* child = e->firstChild[i]; while (child != nullptr) { Emitter* c = child; child = c->next; if (c->handle == handle && c->calculator != nullptr) { c->Finalize(heap, true); system->FreeEmitter(c); } } }
        e->Finalize(heap, true); system->FreeEmitter(e);
    }
    return true;
}
// 0x11882f0 _ZN2nn3vfx6detail10EmitterSet9CalculateEfibPFiPPNS1_7EmitterEE
void EmitterSet::Calculate(float step_, int bufferIndex, bool isForced, EmitterCalculateCallback callback) {
    if (delayed != nullptr && delay > 0) { --delay; if (delay == 0) { RemoveEmitters(delayed); delayed = nullptr; delay = 0; } }
    if (!isCalculated) { return; }
    statistics.Clear(); drawPathMask = 0; viewMask = 0; p40 = 0; step = step_;
    if (first != nullptr) {
        bool isAnyFading = false;
        for (Emitter* e = first; e != nullptr;) {
            Emitter* next = e->next;
            if (isManual && e->particleCount == 0 && emissionCount == 0) { e->time += step_; ++statistics.emitterCount; }
            else {
                const int isDone = CalculateEmitter(e, bufferIndex, isForced, callback); e->isFinished = isDone; e->hasLiveChild = false;
                for (int i = 0; i < e->data->childCount; ++i) {
                    for (Emitter* c = e->firstChild[i]; c != nullptr;) {
                        Emitter* nextChild = c->next; const int isChildDone = CalculateEmitter(c, bufferIndex, isForced, callback); c->isFinished = isDone;
                        if (isChildDone == 1) { RemoveEmitter(c); c->Finalize(heap, true); system->FreeEmitter(c); } else { e->hasLiveChild = true; }
                        isAnyFading |= c->isFading != 0; c = nextChild;
                    }
                }
                if (isDone == 1 && !e->hasLiveChild) { RemoveEmitter(e); e->Finalize(heap, true); system->FreeEmitter(e); }
            }
            isAnyFading |= e->isFading != 0; e = next;
        }
        if (isAnyFading) { hasFadingEmitter = true; }
    }
    if (isManual && emissionCount > 0 && step_ > 0.0f) { for (int i = 0; i < emissionCapacity; ++i) { emissions[i].count = 0; } emissionCount = 0; }
    if (step_ > 0.0f) { isDirty = 0; }
}
// 0x1188570 _ZN2nn3vfx6detail10EmitterSet16CalculateEmitterEPNS1_7EmitterEibPFiPS4_E
int EmitterSet::CalculateEmitter(Emitter* emitter, int bufferIndex, bool isForced, EmitterCalculateCallback callback) {
    bool isAlive;
    if (step > 0.0f) {
        const bool hasCompute = system->hasCompute;
        if (callback != nullptr) { Emitter* arg = emitter; const int result = callback(&arg); if (result == 1) { return 1; } if (result == 2 && !emitter->isFading) { emitter->isFading = true; } }
        if (emitter->frame != 0) {
            emitter->step = step;
            if (emitter->SelectBuffer(bufferIndex)) { emitter->calculator->UpdateMatrices(emitter); emitter->calculator->CopyParticles(emitter); emitter->calculator->UpdateUniforms(step, step, emitter); }
            statistics.Add(emitter); ++statistics.calculatedCount; isAlive = true;
        } else if (emitter->calculator->Calculate(step, emitter, bufferIndex, isPaused, !isManual, isForced)) {
            if (hasCompute && emitter->resource->calculationType == 2 && (emitter->particleCount > 0 || emitter->data->pluginData != nullptr)) { system->AddComputeJob(emitter); }
            statistics.Add(emitter); isAlive = true;
        } else { isAlive = false; }
        ++processedCount;
    } else {
        if (emitter->SelectBuffer(bufferIndex)) { emitter->calculator->UpdateMatrices(emitter); emitter->calculator->CopyParticles(emitter); emitter->calculator->UpdateUniforms(step, step, emitter); }
        statistics.Add(emitter); isAlive = true;
    }
    drawPathMask |= 1 << emitter->drawPath; if (emitter->IsDrawnFirst()) { viewMask |= 1 << emitter->drawPath; } if (emitter->IsDrawnLast()) { p40 |= 1 << emitter->drawPath; }
    return isAlive ? 0 : 1;
}
inline bool IsShown(const Emitter* emitter) {
    if (emitter->resource->isStoppedByFade && emitter->isEmitting && emitter->fade > 0.0f) { if (emitter->particleCount > 0) { return true; } if (emitter->particleCount == 0) { const int type = emitter->data->pluginType; if (type == 1 || type == 2 || type == 3) { return true; } } } return false;
}
inline bool CallFilter(EmitterFilter filter, Emitter* emitter, void* user) { EmitterFilterArg arg = { emitter, user }; return filter(&arg); }
// 0x11887a0 _ZN2nn3vfx6detail10EmitterSet11DrawEmitterEPNS_3gfx6detail13CommandBufferEPNS1_7EmitterEjbPvPNS1_4ViewEPFbPNS1_16EmitterFilterArgEEPFvPNS1_14EmitterDrawArgEE
void EmitterSet::DrawEmitter(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 mask, bool isCached, void* user_, View* view, EmitterFilter filter, EmitterDrawCallback draw) {
    const EmitterCalculator* calculator = emitter->calculator; const bool isShown = IsShown(emitter);
    const u32 emitterMask = emitter->viewMask, viewMask_ = view->mask; const int path = 1 << emitter->drawPath; emitter->drawCallback = system->GetDrawCallback(path);
    if (calculator == nullptr) { return; } if (!isShown) { return; } if (!(viewMask_ & emitterMask)) { return; } if (!(path & mask)) { return; }
    if (filter != nullptr) { EmitterFilterArg arg = { emitter, user_ }; if (!filter(&arg)) { return; } }
    System* s = system;
    if (draw != nullptr) { EmitterDrawArg arg(commands, s, nullptr, emitter, 0, view->kind, user_, resourceId, isCached, view); draw(&arg); }
    else { s->DrawEmitter(commands, emitter, isCached, user_, view); }
}
// 0x1188910 _ZN2nn3vfx6detail10EmitterSet4DrawEPNS_3gfx6detail13CommandBufferEjbPvPNS1_4ViewEPFbPNS1_16EmitterFilterArgEEPFvPNS1_14EmitterDrawArgEE
void EmitterSet::Draw(gfx::detail::CommandBuffer* commands, u32 mask, bool isCached, void* user_, View* view, EmitterFilter filter, EmitterDrawCallback draw) {
    if (!data->isDrawnAlways && groupId == 63) { return; }
    for (Emitter* e = first; e != nullptr; e = e->next) {
        if (e->hasLiveChild) { for (int i = 0; i < e->data->childCount; ++i) { if (e->data->children[i]->emitter->isDrawnFirst == 1) { for (Emitter* c = e->firstChild[i]; c != nullptr;) { Emitter* next = c->next; DrawEmitter(commands, c, mask, isCached, user_, view, filter, draw); c = next; } } } }
        DrawEmitter(commands, e, mask, isCached, user_, view, filter, draw);
        if (e->hasLiveChild) { for (int i = 0; i < e->data->childCount; ++i) { if (e->data->children[i]->emitter->isDrawnFirst == 0) { for (Emitter* c = e->firstChild[i]; c != nullptr;) { Emitter* next = c->next; DrawEmitter(commands, c, mask, isCached, user_, view, filter, draw); c = next; } } } }
    }
}
// 0x1188ad0 _ZN2nn3vfx6detail10EmitterSet13RemoveEmitterEPNS1_7EmitterE
void EmitterSet::RemoveEmitter(Emitter* e) {
    if (e->isChild) {
        Emitter* parent = e->parent; const int i = e->childIndex;
        if (e->previous != nullptr && e->next != nullptr) { e->previous->next = e->next; e->next->previous = e->previous; }
        else if (parent->firstChild[i] == e) { parent->firstChild[i] = e->next; if (e->next != nullptr) { e->next->previous = e->previous; } else { parent->lastChild[i] = nullptr; } }
        else if (parent->lastChild[i] == e) { parent->lastChild[i] = e->previous; if (e->previous != nullptr) { e->previous->next = e->next; } else { parent->firstChild[i] = nullptr; } }
    } else {
        if (e->previous != nullptr && e->next != nullptr) { e->previous->next = e->next; e->next->previous = e->previous; }
        else if (first == e) { first = e->next; if (e->next != nullptr) { e->next->previous = e->previous; } else { last = nullptr; } }
        else if (last == e) { last = e->previous; if (e->previous != nullptr) { e->previous->next = e->next; } else { first = nullptr; } }
    }
}
inline float Length(float32x4_t v) { const float32x4_t s = vmulq_f32(v, v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum); return vgetq_lane_f32(vsqrtq_f32(vcombine_f32(sum, sum)), 0); }
inline void SetAxis(float32x4_t* out, float32x4_t v, float length) { if (length > 0.0f) { *out = vmulq_n_f32(v, 1.0f / length); } else { *out = vdupq_n_f32(0.0f); } }
inline float32x4_t Axis(const float32x4_t& v, float length) { return length > 0.0f ? vmulq_n_f32(v, 1.0f / length) : vdupq_n_f32(0.0f); }
inline void SetAxis2(float32x4_t* out, const float32x4_t& v, float length) { if (length > 0.0f) { length = 1.0f / length; *out = vmulq_n_f32(v, length); } else { *out = vdupq_n_f32(0.0f); } }
inline void VectorMultiply(util::Vector3fType* out, const util::Vector3fType& a, const util::Vector3fType& b) { out->v = vmulq_f32(a.v, b.v); }
// 0x1188bf0 _ZN2nn3vfx6detail10EmitterSet9SetMatrixERKNS_4util14Matrix4x3fTypeE
void EmitterSet::SetMatrix(const util::Matrix4x3fType& m) {
    matrix = m; const float x = Length(m.v[0]), y = Length(m.v[1]), z = Length(m.v[2]); p_f0 = float32x4_t{ x, y, z, 0.0f };
    SetAxis2(&matrixRt.v[0], m.v[0], x); SetAxis2(&matrixRt.v[1], m.v[1], y); SetAxis2(&matrixRt.v[2], m.v[2], z);
    matrixRt.v[3] = m.v[3]; VectorMultiply(reinterpret_cast<util::Vector3fType*>(&scaleTotal), reinterpret_cast<const util::Vector3fType&>(p120), reinterpret_cast<const util::Vector3fType&>(p_f0)); isDirty = 1;
}
// 0x1188de0 _ZN2nn3vfx6detail10Statistics3AddEPNS1_7EmitterE
void Statistics::Add(Emitter* e) {
    if (e->resource->calculationType == 0) { particleCount[0] += e->aliveCount; ++emitterCountOf[0]; }
    if (e->resource->calculationType == 1) { particleCount[1] += e->particleCount; ++emitterCountOf[1]; }
    if (e->resource->calculationType == 2) { particleCount[2] += e->particleCount; ++emitterCountOf[2]; }
    ++emitterCount;
    switch (e->data->pluginType) { case 1: ++pluginCount; break; case 2: stripeCount[0] += GetStripeCount(e); break; case 3: stripeCount[1] += GetSuperStripeCount(e); break; }
    childCount += e->childParticleCount; constantSize += e->dynamicHeap.total;
    bufferSize += e->buffers.size; bufferSize += e->dynamic.total; for (int i = 0; i < 5; ++i) { bufferSize += e->attributes[i].size; }
}
} } }
