// nn::vfx: the lines that are drawn behind particles. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx_stripe.h"
namespace nn { namespace vfx { namespace detail {
void Log(const char* format, ...); int GetStripeHistory(const Emitter* e, int life);        // 0x1193ca0, 0x119fb00
inline float GetMaximum(const ResEmitterAnimation* animation, float value) { const int count = animation->count; for (int i = 0; i < count; ++i) { if (value < animation->keys[i].x) { value = animation->keys[i].x; } } return value; }
inline int GetDivideCount(const ResEmitterVolume& volume, int divideType, int count) { if (divideType == 0) { switch (volume.type) { case 2: count *= volume.circleDivide; break; case 13: count *= volume.lineDivide; break; } } return count; }
inline int GetCount(const ResEmitterVolume& volume, bool isOnce, int divideType, bool isInfinite, int duration, float rate, int life, int interval) {
    float d = static_cast<float>(duration); if (duration == 0) { d = 1.0f; } const float step = static_cast<float>(interval + 1);
    const int a = static_cast<int>(ceilf(d / step)), b = static_cast<int>(ceilf(static_cast<float>(life) / step)); int times = b; if ((a < b || isInfinite) && isOnce) { times = a; }
    const float first = ceilf(rate * times), more = ceilf(rate); return GetDivideCount(volume, divideType, static_cast<int>(more + first));
}
bool CalculateStripeParticle(ParticleRemoveArg* arg); void DrawStripeParticle(ParticleRemoveArg* arg); bool BindStripeShader(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 kind, const ShaderSlots* shader, void* user, View* view); inline void DrawOneStripe(gfx::detail::CommandBuffer* commands, gfx::detail::Device* device, TemporaryBuffer* buffer, Emitter* emitter, const ShaderSlots* shader, const ResStripe* r, StripeList* list, Stripe* stripe);         // 0x119fc50, 0x119f860, 0x11afe60
bool InitializeStripeEmitter(Emitter** arg); bool FinishStripe(Emitter** arg); void EndStripe(Emitter** arg); bool DrawStripe(DrawArg* arg); void FinalizeStripeEmitter(Emitter** arg); bool CreateStripeParticle(ParticleRemoveArg* arg); bool SetStripeRenderState(DrawArg* arg);
inline StripeSystem::StripeSystem(System* s, Heap* h, int b, int m) : system(s), heap(h), bufferCount(b), stripeMax(m), p28(0), activeCount(0), stripes(nullptr) {
    size = stripeMax * sizeof(Stripe); stripes = heap->Allocate(size, 128); memset(stripes, 0, stripeMax * sizeof(Stripe));
    CallbackSet* c = &system->GetPluginCallbacks()[1]; c->p0 = nullptr; c->initialize = InitializeStripeEmitter; c->p10 = reinterpret_cast<void*>(FinishStripe); c->updateMatrices = nullptr; c->p20[0] = reinterpret_cast<void*>(EndStripe); c->p20[1] = reinterpret_cast<void*>(DrawStripe); c->p20[2] = reinterpret_cast<void*>(FinalizeStripeEmitter); c->p20[3] = reinterpret_cast<void*>(CreateStripeParticle); c->removeParticle = reinterpret_cast<ParticleRemoveCallback>(CalculateStripeParticle); c->calculateParticle = reinterpret_cast<void*>(DrawStripeParticle); c->setRenderState = SetStripeRenderState;
}
inline bool StripeSystem::CreateVertexBuffer(Emitter* e) {
    const ResStripe* r = static_cast<const ResStripe*>(e->data->pluginData); const int history = static_cast<int>(r->historyMax); StripeList* list = e->stripes; const int more = GetStripeHistory(e, history); list->stripeMax = e->particleCapacity + more;
    list->vertexMax = 2 * (history + (history - 1) * static_cast<int>(r->divideCount)); const int n = list->vertexMax * list->stripeMax; list->vertexCount = n * bufferCount; list->hasBuffer = false;
    const size_t bytes = n * sizeof(StripeVertex); if (n != 0 && e->CreateDynamicAttribute(bufferCount, bytes)) { list->hasBuffer = true; } return list->hasBuffer;
}

// 0x119dc60 _ZN2nn3vfx6detail23CalculateStripeParticleEPNS1_17ParticleRemoveArgE
bool CalculateStripeParticle(ParticleRemoveArg* arg) {
    if (arg->emitter->resource->calculationType != 0) { return false; }
    Stripe* stripe = static_cast<Stripe*>(arg->emitterSetData); if (stripe == nullptr) { return true; }
    util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&arg->emitter->particles.random[arg->index].x));
    util::Vector4fType* color = stripe->color; CalculateColor0(arg->emitter->calculator, &color[0], arg->emitter->data, random, arg->life, arg->time); CalculateColor1(arg->emitter->calculator, &color[1], arg->emitter->data, random, arg->life, arg->time);
    const float scale = arg->emitter->data->uniforms->colorScale; util::VectorSetX(&color[0], scale * util::VectorGetX(color[0])); util::VectorSetY(&color[0], scale * util::VectorGetY(color[0])); util::VectorSetZ(&color[0], scale * util::VectorGetZ(color[0])); util::VectorSetX(&color[1], scale * util::VectorGetX(color[1])); util::VectorSetY(&color[1], scale * util::VectorGetY(color[1])); util::VectorSetZ(&color[1], scale * util::VectorGetZ(color[1]));
    StripeList* list = arg->emitter->stripes; Stripe* s = list->first; if (s == nullptr) { list->first = stripe; } else { while (s->next != nullptr) { s = s->next; } s->next = stripe; }
    return true;
}
// 0x119dd70 _ZN2nn3vfx6detail18DrawStripeParticleEPNS1_17ParticleRemoveArgE
void DrawStripeParticle(ParticleRemoveArg* arg) {
    Stripe* stripe = static_cast<Stripe*>(arg->emitterSetData);
    if (stripe == nullptr) { Warning("Stripe instance is null\n"); return; } if (!stripe->isUsed) { Warning("Stripe instance is not used\n"); return; }
    StripeList* list = arg->emitter->stripes; if (list == nullptr) { Warning("EmitterPluginUserData is empty\n"); return; } if (!list->hasBuffer) { Warning("Vertex buffer for stripe has not allocated\n"); return; }
    StripeSystem::s_Instance->Calculate(arg, stripe);
}
// 0x119e040 _ZN2nn3vfx6detail12StripeSystem10InitializeEPNS1_4HeapEPNS1_6SystemEii
void StripeSystem::Initialize(Heap* heap, System* system, int bufferCount, int stripeMax) {
    if (s_Instance != nullptr) { Log("StripeSystem is already initialized.\n"); }
    void* p = heap->Allocate(sizeof(StripeSystem), 128); if (p == nullptr) { Warning("[Stripe] Memory Allocate Error!! : %d\n", 0x38); return; }
    s_Instance = new (p) StripeSystem(system, heap, bufferCount, stripeMax);
}
// 0x119d930 _ZN2nn3vfx6detail23InitializeStripeEmitterEPPNS1_7EmitterE
bool InitializeStripeEmitter(Emitter** arg) {
    if ((*arg)->resource->calculationType != 0) { return false; }
    Emitter::DynamicHeap* heap = &(*arg)->dynamicHeap; void* p = heap->Allocate(sizeof(StripeList), 128); if (p == nullptr) { return false; }
    StripeList* list = new (p) StripeList(); (*arg)->stripes = list;
    const ResEmitterAnimation* a = (*arg)->data->emissionAnimation; float rate = (*arg)->resource->emissionRate; if (a != nullptr) { rate = GetMaximum(a, rate); } list->emissionRate = static_cast<u32>(ceilf(rate));
    a = (*arg)->data->lifeAnimation; float life = static_cast<float>((*arg)->resource->life); if (a != nullptr) { life = GetMaximum(a, life); } list->life = static_cast<int>(life); list->bufferIndex = 0;
    const ResStripe* r = static_cast<const ResStripe*>((*arg)->data->pluginData); list->option = r->option; list->option2 = r->option2; list->p8 = nullptr;
    if (!(*arg)->CreateAttribute(4, 0x60)) { return false; }
    if (StripeSystem::s_Instance->CreateVertexBuffer(*arg)) { return true; }
    ReportEmitter(*arg, 0x10000); Warning("[Stripe] Memory Allocate Error!! : %d\n", 0x38); return false;
}
// 0x119fb00 _ZN2nn3vfx6detail16GetStripeHistoryEPKNS1_7EmitterEi
int GetStripeHistory(const Emitter* e, int life) {
    const ResEmitter* r = e->resource; float rate = r->emissionRate; if (e->data->emissionAnimation != nullptr) { rate = GetMaximum(e->data->emissionAnimation, rate); if (rate < 1.0f) { rate = 1.0f; } }
    int count = GetCount(r->volume, r->isOneTime, r->volume.divideType, r->isLifeInfinite, r->emitDuration, rate, life, r->emitInterval);
    if (e->isChild && !r->isPerParticle) { count *= e->parent->particleCapacity; } return count;
}
// 0x119f700 _ZN2nn3vfx6detail12StripeSystem4DrawEPNS_3gfx6detail13CommandBufferEPNS1_6SystemEPNS1_7EmitterEjPvPNS1_4ViewE
void StripeSystem::Draw(gfx::detail::CommandBuffer* commands, System* system, Emitter* e, u32 kind, void* user, View* view) {
    StripeList* list = e->stripes; const ResStripe* r = static_cast<const ResStripe*>(e->data->pluginData); gfx::detail::Device* device = system->device; TemporaryBuffer* buffer = view->memory; const ShaderSlots* shader = kind == 3 ? nullptr : e->data->shaders[kind];
    if (!BindStripeShader(commands, e, kind, shader, user, view)) { return; }
    const int slot = e->data->p3d0; commands->SetVertexBuffer(slot, *GetDynamicAddress(&e->attributes[5], list->bufferIndex), sizeof(StripeVertex), e->dynamic.size);
    for (Stripe* s = list->first; s != nullptr; s = s->next) { if (s->count > 0) { DrawOneStripe(commands, device, buffer, e, shader, r, list, s); } }
    for (int i = 0; i < e->particleCapacity; ++i) { Stripe* s = static_cast<Stripe*>(e->properties[i].emitterSetData); if (s != nullptr && s->isUsed && s->count > 0) { DrawOneStripe(commands, device, buffer, e, shader, r, list, s); } }
}
// 0x119e200 _ZN2nn3vfx6detail12StripeSystem14AllocateStripeEPNS1_7EmitterE
Stripe* StripeSystem::AllocateStripe(Emitter* emitter) {
    Stripe* all = static_cast<Stripe*>(stripes);
    for (int i = 0; i < stripeMax; ++i) {
        if (!all[p28].isUsed) {
            Stripe* stripe = &all[p28]; const u32 count = static_cast<u32>(static_cast<const ResStripe*>(emitter->data->pluginData)->historyMax); Emitter::DynamicHeap* heap = &emitter->dynamicHeap;
            stripe->history = static_cast<StripeHistory*>(heap->Allocate(count * sizeof(StripeHistory), 128)); if (stripe->history == nullptr) { ReportEmitter(emitter, 0x4000); Warning("Buffer for stripe history is not enough\n"); return nullptr; }
            for (u32 k = 0; k < count - 1; ++k) { stripe->history[k].next = &stripe->history[k + 1]; } for (u32 k = 1; k < count; ++k) { stripe->history[k].previous = &stripe->history[k - 1]; }
            stripe->history[count - 1].next = &stripe->history[0]; stripe->history[0].previous = &stripe->history[count - 1]; stripe->oldest = stripe->history; stripe->newest = stripe->history;
            stripe->isUsed = true; stripe->historyCount = 0; stripe->count = 0; stripe->time = 0.0f; stripe->next = nullptr; ++activeCount; return stripe;
        }
        ++p28; if (p28 >= stripeMax) { p28 = 0; }
    }
    ReportEmitter(emitter, 0x2000); Warning("There is no available Stripe instance.\n"); return nullptr;
}
struct StripeUniforms { util::Vector4fType random; StripeOption option; util::Vector4fType color[2]; float time, count, side, life; util::Float3 p50; float p5c; };        // 0x60 bytes
__attribute__((always_inline)) inline void DrawPart(gfx::detail::CommandBuffer* commands, TemporaryBuffer* buffer, const ShaderSlots* shader, util::Vector4fType random, const StripeOption& option, util::Vector4fType color0, util::Vector4fType color1, float total, float time, float life, util::Vector3fType p50, float side, const StripeList* list, const Stripe* stripe) {
    gfx::detail::GpuAddress address; StripeUniforms* u = static_cast<StripeUniforms*>(buffer->Allocate(&address, sizeof(StripeUniforms)));
    if (u == nullptr) { ReportEmitter(nullptr, 0x8000); return; }
      u->random = random; u->option = option; u->color[0] = color0; u->color[1] = color1; u->time = time; u->count = total; u->side = side; u->life = life; util::StoreFloat3(&u->p50, p50.v); u->p5c = 0.0f;
    const int vertex = shader->pluginVertex, pixel = shader->pluginPixel; if (vertex != -1) { commands->SetConstantBuffer(vertex, 0, address, sizeof(StripeUniforms)); } if (pixel != -1) { commands->SetConstantBuffer(pixel, 4, address, sizeof(StripeUniforms)); }
    buffer->Flush(); commands->Draw(4, stripe->count, stripe->index * list->vertexMax);
}
// 0x119f860 _ZN2nn3vfx6detail13DrawOneStripeEPNS_3gfx6detail13CommandBufferEPNS3_6DeviceEPNS1_15TemporaryBufferEPNS1_7EmitterEPKNS1_11ShaderSlotsEPKNS1_9ResStripeEPNS1_10StripeListEPNS1_6StripeE
inline void DrawOneStripe(gfx::detail::CommandBuffer* commands, gfx::detail::Device* device, TemporaryBuffer* buffer, Emitter* emitter, const ShaderSlots* shader, const ResStripe* r, StripeList* list, Stripe* stripe) {
    { const util::Vector4fType random = stripe->random; const StripeOption option = list->GetOption(); DrawPart(commands, buffer, shader, random, option, stripe->color[0], stripe->color[1], r->divideCount * static_cast<float>(stripe->historyCount - 1) + static_cast<float>(stripe->historyCount), stripe->time, stripe->life, stripe->p40, 0.0f, list, stripe); }
    if (r->drawType == 1) { const util::Vector4fType random = stripe->random; const StripeOption option = list->GetOption(); DrawPart(commands, buffer, shader, random, option, stripe->color[0], stripe->color[1], r->divideCount * static_cast<float>(stripe->historyCount - 1) + static_cast<float>(stripe->historyCount), stripe->time, stripe->life, stripe->p40, 1.0f, list, stripe); }
}
inline float32x4_t Mix(const util::Vector3fType& a, const util::Vector3fType& b, float t) { const float rest = 1.0f - t; return vaddq_f32(vmulq_n_f32(a.v, rest), vmulq_n_f32(b.v, t)); }
// 0x119e6a0 _ZN2nn3vfx6detail15GetPointOfCurveEPNS_4util12Vector3fTypeES4_PKNS1_13StripeHistoryEiif
void GetPointOfCurve(util::Vector3fType* position, util::Vector3fType* side, const StripeHistory* h, int index, int count, float t) {
    util::Vector3fType p0, p1, t0, t1;
    if (index == 0) {
        const StripeHistory *b = h->next, *c = b->next; util::SetFromVector4(&p0, h->position); util::SetFromVector4(&p1, b->position);
        t1.v = util::ClearW(vmulq_n_f32(vsubq_f32(c->position.v, h->position.v), 0.5f)); t0.v = util::ClearW(vmulq_n_f32(vaddq_f32(vsubq_f32(b->position.v, h->position.v), vsubq_f32(b->position.v, c->position.v)), 0.25f));
        side->v = Mix(h->side, b->side, t);
    } else if (index == count - 1) {
        const StripeHistory *a = h->previous, *z = a->previous; t = 1.0f; util::SetFromVector4(&p0, a->position); util::SetFromVector4(&p1, h->position);
        t0.v = util::ClearW(vmulq_n_f32(vsubq_f32(h->position.v, z->position.v), 0.5f)); t1.v = util::ClearW(vmulq_n_f32(vaddq_f32(vsubq_f32(a->position.v, h->position.v), vsubq_f32(a->position.v, z->position.v)), -0.25f));
        side->v = Mix(a->side, h->side, t);
    } else if (index == count - 2) {
        const StripeHistory *b = h->next, *a = b->previous, *z = a->previous; util::SetFromVector4(&p0, a->position); util::SetFromVector4(&p1, b->position);
        t0.v = util::ClearW(vmulq_n_f32(vsubq_f32(b->position.v, z->position.v), 0.5f)); t1.v = util::ClearW(vmulq_n_f32(vaddq_f32(vsubq_f32(a->position.v, b->position.v), vsubq_f32(a->position.v, z->position.v)), -0.25f));
        side->v = Mix(a->side, b->side, t);
    } else {
        const StripeHistory *b = h->next, *c = b->next, *z = h->previous; util::SetFromVector4(&p0, h->position); util::SetFromVector4(&p1, b->position);
        t0.v = util::ClearW(vmulq_n_f32(vsubq_f32(b->position.v, z->position.v), 0.5f)); t1.v = util::ClearW(vmulq_n_f32(vsubq_f32(c->position.v, h->position.v), 0.5f));
        side->v = Mix(h->side, b->side, t);
    }
    CalculateHermite(position, p0, t0, p1, t1, t);
}
// 0x119e430 _ZN2nn3vfx6detail12StripeSystem21CalculateDividedPartsEPNS1_6StripeEPKNS1_9ResStripeEPNS1_12StripeVertexEff
void StripeSystem::CalculateDividedParts(Stripe* stripe, const ResStripe* r, StripeVertex* vertices, float total, float scale) {
    const int count = stripe->historyCount; if (count <= 2) { stripe->count = 0; return; }
    const int divide = static_cast<int>(r->divideCount), more = (count - 1) * divide, points = more + count; const float step = 1.0f / static_cast<float>(divide + 1), rate = 1.0f / (total - 1.0f + static_cast<float>(more));
    const StripeHistory* h = stripe->newest->next; size_t n = 0; int i = 0; int last = 0; {
    for (; i < points; ++i) {
        const float at = step * static_cast<float>(i); const int index = static_cast<int>(floorf(at)); if (last < index) { h = h->next; last = index; }
        util::Vector3fType position; util::Vector3fType side; GetPointOfCurve(&position, &side, h, index, count, at - static_cast<float>(index));
        StripeVertex *a = &vertices[i * 2], *b = &vertices[i * 2 + 1]; n += 2; util::StoreFloat3(&a->position, position.v); util::StoreFloat3(&b->position, position.v);
        a->width = util::VectorGetW(h->position); b->width = util::VectorGetW(h->position); a->width *= scale; b->width *= -scale;
        util::StoreFloat3(&a->side, side.v); util::StoreFloat3(&b->side, side.v); a->rate = rate * static_cast<float>(i); b->rate = rate * static_cast<float>(i); a->index = static_cast<float>(i); b->index = static_cast<float>(i);
    } }
    stripe->count = static_cast<int>(n);
    if (r->type != 0) {
        const StripeHistory* h = stripe->newest->next; int last = 0;
        for (int i = 0; i < points; ++i) {
            const float at = step * static_cast<float>(i); const int index = static_cast<int>(floorf(at)); if (last < index) { h = h->next; last = index; }
            const float t = at - static_cast<float>(index); const float32x4_t normal = util::Normalize(vfmaq_n_f32(h->normal.v, vsubq_f32(h->next->normal.v, h->normal.v), t));
            util::StoreFloat3(&vertices[i * 2].normal, normal); util::StoreFloat3(&vertices[i * 2 + 1].normal, normal);
        }
    }
}
inline void CalculateParts(StripeSystem* system, Stripe* stripe, const ResStripe* r, StripeVertex* vertices, float total, float scale) {
    if (r->divideCount == 0.0f) {
        const int count = stripe->historyCount; if (count <= 2) { stripe->count = 0; return; }
        const float rate = 1.0f / (total - 1.0f); const StripeHistory* h = stripe->newest;
        for (int i = 0; i < count; ++i) {
            h = h->next; const util::Vector4fType position = h->position; const util::Vector3fType side = h->side, normal = h->normal; StripeVertex *a = &vertices[i * 2], *b = &vertices[i * 2 + 1];
            util::StoreFloat3(&a->position, position.v); a->width = scale * util::VectorGetW(position); util::StoreFloat3(&a->side, side.v); a->rate = rate * static_cast<float>(i); util::StoreFloat3(&a->normal, normal.v); a->index = static_cast<float>(i); vst1q_f32(&a->p30[0], vdupq_n_f32(0.0f)); vst1q_f32(a->p40, vdupq_n_f32(0.0f)); b->position.x = util::VectorGetX(position); b->position.y = util::VectorGetY(position); b->position.z = util::VectorGetZ(position); b->width = -(scale * util::VectorGetW(position)); b->side.x = util::VectorGetX(side); b->side.y = util::VectorGetY(side); b->side.z = util::VectorGetZ(side); b->rate = rate * static_cast<float>(i); b->normal.x = util::VectorGetX(normal); b->normal.y = util::VectorGetY(normal); b->normal.z = util::VectorGetZ(normal); b->index = static_cast<float>(i); vst1q_f32(&b->p30[0], vdupq_n_f32(0.0f)); vst1q_f32(b->p40, vdupq_n_f32(0.0f)); 
        }
        stripe->count = count * 2;
    } else { system->CalculateDividedParts(stripe, r, vertices, total, scale); }
}
inline void GetScale(util::Vector3fType* out, const ParticleRemoveArg* arg) {
    util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&arg->emitter->particles.random[arg->index].x)); util::Vector3fType base; base.v = vld1q_f32(&arg->emitter->particles.velocity[arg->index].x); CalculateScale(arg->emitter->calculator, out, arg->emitter->data, base, random, arg->life, arg->time);
}
inline void GetRotation(util::Vector3fType* out, const ParticleRemoveArg* arg) {
    const void* calculator = arg->emitter->calculator; util::Vector3fType start; start.v = vld1q_f32(&arg->emitter->particles.p28[arg->index].x); util::Vector4fType random; random.v = vld1q_f32(&arg->emitter->particles.random[arg->index].x); CalculateParticlePosition(calculator, out, arg->emitter->data, start, random, arg->time);
}
inline bool IsNew(float time, float last) { const float before = floorf(last); if (floorf(time) - before > 0.0f) { return true; } return time == 0.0f; }
inline void Normalize3(util::Vector3fType* out, const util::Vector3fType& a) { if (vget_lane_f32(util::LengthSquared(a.v), 0) > 0.0f) { out->v = util::Normalize(a.v); } else { *out = a; } }
// OPEN 0x119e9a0 _ZN2nn3vfx6detail12StripeSystem9CalculateEPNS1_17ParticleRemoveArgEPNS1_6StripeE: the same copy in the loop, and the order of three loads (10 places)
void StripeSystem::Calculate(ParticleRemoveArg* arg, Stripe* stripe) {
    Emitter* e = arg->emitter; StripeList* list = e->stripes; const ResStripe* r = static_cast<const ResStripe*>(e->data->pluginData); StripeVertex* vertices = static_cast<StripeVertex*>(GetDynamicPointer(&e->attributes[5], list->bufferIndex));
    stripe->time = arg->time; stripe->life = arg->life; stripe->count = 0;
    { util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&arg->emitter->particles.random[arg->index].x));
    CalculateColor0(arg->emitter->calculator, &stripe->color[0], arg->emitter->data, random, arg->life, arg->time); CalculateColor1(arg->emitter->calculator, &stripe->color[1], arg->emitter->data, random, arg->life, arg->time);
    const float scale = arg->emitter->data->uniforms->colorScale; ScaleColor(&stripe->color[0], scale); ScaleColor(&stripe->color[1], scale); }
    StripeHistory* h = stripe->newest; const float last = stripe->lastTime; stripe->lastTime = arg->time;
    util::Vector3fType size;
    if (!IsNew(stripe->time, last)) {
        StripeHistory* n = h->next; GetScale(&size, arg); size.v = vmulq_f32(size.v, arg->emitter->set->scaleTotal);
        const Emitter* m = arg->emitter; const util::Float4* q = &m->particles.position[arg->index]; const int isWorld = r->isWorld; util::Vector4fType position; position.v = vld1q_f32(&q->x);
        if (isWorld == 0) { util::VectorSetW(&position, 0.0f); util::Vector3fType p; util::SetFromVector4(&p, position); util::Matrix4x3fType matrix; LoadFollowMatrix(&matrix, m, m->particles.matrix[0][arg->index], m->particles.matrix[1][arg->index], m->particles.matrix[2][arg->index]); util::VectorTransform(&p, p, matrix); position.v = vsetq_lane_f32(vgetq_lane_f32(n->position.v, 3), p.v, 3); }
        n->position = position; util::VectorSetW(&n->position, util::VectorGetX(size)); n->normal.v = arg->emitter->matrix.v[1];
    } else {
        stripe->newest = h->previous; const int isWorld = r->isWorld;
        GetScale(&size, arg); size.v = vmulq_f32(size.v, arg->emitter->set->scaleTotal);
        util::Vector3fType position, movement; const Emitter* m = arg->emitter; position.v = util::LoadFloat3(&m->particles.position[arg->index]);
        if (isWorld != 0) { movement.v = util::LoadFloat3(&m->particles.movement[arg->index]); }
        else {
            util::Matrix4x3fType matrix; LoadFollowMatrix(&matrix, m, m->particles.matrix[0][arg->index], m->particles.matrix[1][arg->index], m->particles.matrix[2][arg->index]); util::VectorTransform(&position, position, matrix);
            movement.v = util::LoadFloat3(&m->particles.movement[arg->index]); util::Matrix4x3fType rotation; LoadFollowMatrix(&rotation, m, m->particles.matrix[0][arg->index], m->particles.matrix[1][arg->index], m->particles.matrix[2][arg->index]); rotation.v[3] = vdupq_n_f32(0.0f); util::VectorTransform(&movement, movement, rotation);
        }
        stripe->p40 = position; h->position.v = vsetq_lane_f32(vgetq_lane_f32(h->position.v, 3), position.v, 3); util::VectorSetW(&h->position, util::VectorGetX(size)); h->side = movement;
        if (r->isWorld != 0) { util::VectorSet(&h->normal, 0.0f, 1.0f, 0.0f); } else { h->normal.v = util::ClearW(arg->emitter->matrix.v[1]); }
        if ((r->type == 1 || r->type == 2) && arg->emitter->resource->isRotated) {
            util::Vector3fType direction; direction.v = vdupq_n_f32(0.0f);
            if (stripe->historyCount >= 1) { direction.v = vaddq_f32(vmulq_n_f32(util::ClearW(vsubq_f32(h->position.v, h->next->position.v)), 1.0f / arg->emitter->step), vdupq_n_f32(0.0f)); } else { direction = h->side; }
            if (vget_lane_f32(util::LengthSquared(direction.v), 0) < 0.00001f) { direction.v = arg->emitter->matrix.v[2]; }
            direction.v = util::Normalize(direction.v);
            util::Vector3fType rotation; GetRotation(&rotation, arg);
            RotateAroundAxis(&h->normal, h->normal, direction, util::VectorGetZ(rotation)); h->normal.v = util::Normalize(h->normal.v);
            if (stripe->historyCount == 1) { h->next->normal = h->normal; }
        }
        const float count = static_cast<float>(stripe->historyCount); if (r->historyMax > count) { ++stripe->historyCount; }
    }
    if (stripe->historyCount >= 2) {
        StripeHistory *a = stripe->newest->next, *b = a->next; util::Vector3fType direction; direction.v = util::ClearW(vsubq_f32(a->position.v, b->position.v));
        if (r->smooth > 0.0f) {
            util::Vector3fType* front; if (stripe->time < 2.0f) { front = &stripe->p30; *front = direction; if (vget_lane_f32(util::LengthSquared(front->v), 0) > 0.0f) { front->v = util::Normalize(front->v); } } else { Normalize3(&direction, direction); front = &stripe->p30; direction.v = vaddq_f32((*front).v, vmulq_n_f32(vsubq_f32(direction.v, (*front).v), r->smooth)); Normalize3(front, direction); }
            a->side = *front;
        } else { a->side = direction; }
        if (stripe->historyCount == 2) { b->side = a->side; }
        const int type = r->rateType; const ptrdiff_t index = stripe->index, vertexMax = list->vertexMax; float total = 1.0f; if (type == 0) { total = static_cast<float>(stripe->historyCount); } else if (type == 1) { total = r->historyMax; }
        const float scale = GetFadeScale(e); CalculateParts(this, stripe, r, &vertices[vertexMax * index], total, scale);
    }
    FlushDynamic(&arg->emitter->attributes[5]);
}
inline void StripeSystem::Free(Emitter* e, Stripe* stripe) { const u32 count = static_cast<u32>(static_cast<const ResStripe*>(e->data->pluginData)->historyMax); void* p = stripe->history; --e->dynamicHeap.count; e->dynamicHeap.total -= util::AlignUp(count * sizeof(StripeHistory), 256); FreeDelayed(p, true); stripe->history = nullptr; stripe->isUsed = false; --activeCount; }
// OPEN 0x119f3b0 _ZN2nn3vfx6detail12StripeSystem13CalculateFreeEPNS1_7EmitterE: x and y of the second point are copied through one more vector register (6 places)
void StripeSystem::CalculateFree(Emitter* e) {
    StripeList* list = e->stripes; Stripe* s = list->first; if (s == nullptr || !list->hasBuffer) { return; }
    const ResStripe* r = static_cast<const ResStripe*>(e->data->pluginData); StripeVertex* vertices = static_cast<StripeVertex*>(GetDynamicPointer(&e->attributes[5], list->bufferIndex));
    Stripe* previous = nullptr;
    do {
        Stripe* stripe = s; const ptrdiff_t index = s->index; s = s->next; const float time = e->step + stripe->time, last = stripe->lastTime; const ptrdiff_t vertexMax = list->vertexMax; stripe->time = time; stripe->lastTime = time;
        if (stripe->historyCount >= 2) {
            if (floorf(time) - floorf(last) > 0.0f) { --stripe->historyCount; }
            const float scale = GetFadeScale(e); CalculateParts(this, stripe, r, &vertices[vertexMax * index], static_cast<float>(stripe->historyCount), scale);
        } else if (previous != nullptr) { previous->next = s; StripeSystem::s_Instance->Free(e, stripe); stripe = previous; }
        else { list->first = s; StripeSystem::s_Instance->Free(e, stripe); stripe = nullptr; }
        previous = stripe;
    } while (s != nullptr);
    FlushDynamic(&e->attributes[5]);
}
} } }
