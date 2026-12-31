// nn::vfx: the second kind of lines behind particles. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx_stripe.h"
namespace nn { namespace vfx { namespace detail {
struct ResSuperStripe { int type, isWorld, drawType, textureSource[3]; float historyMax; UNKNOWN(1c, 0x20); u32 option[2]; int divideCount; UNKNOWN(2c, 0x34); float drag; util::Float3 gravity; float noiseSpeed, noisePower; util::Float3 noise; int textureType; u32 option2[2]; };       // 8, 0x18, 0x20, 0x28, 0x5c
struct SuperStripeHistory { util::Vector3fType position, velocity, side, normal, binormal; float width; UNKNOWN(54, 0x58); SuperStripeHistory *next, *previous; UNKNOWN(68, 0x70); };        // a ring
struct SuperStripe { util::Vector4fType color[2], random; util::Vector3fType p30, p40; SuperStripeHistory *history, *newest, *oldest; SuperStripe* next; int historyCount, lastCount, count, index; float time, life, lastTime; float lifeTime; u8 isUsed; UNKNOWN(91, 0xa0); };        // 0x20, 0x50, 0x68, 0x70, 0x90
struct SuperStripeList { StripeOption option; const StripeOption& GetOption() const { return option; } bool hasBuffer; SuperStripe* volatile first; int vertexMax, vertexCount, stripeMax, p2c; u32 emissionRate; int life, bufferIndex, p3c; };       // 0x10, 0x18, 0x38
struct SuperStripeVertex; struct SuperStripeSystem {
    SuperStripeSystem(System* s, Heap* h, int b, int m); virtual ~SuperStripeSystem();
    static void Initialize(Heap* heap, System* system, int bufferCount, int stripeMax); SuperStripe* AllocateStripe(Emitter* emitter); bool CreateVertexBuffer(Emitter* e); void Calculate(ParticleRemoveArg* arg, SuperStripe* stripe); void CalculateHistory(ParticleRemoveArg* arg, SuperStripe* stripe, const ResSuperStripe* r, bool isNew); void Free(Emitter* e, SuperStripe* stripe); void CalculateFree(Emitter* e);
    void CalculateParts(SuperStripeVertex* vertices, SuperStripe* stripe, const Emitter* e, const ResSuperStripe* r, float time); void CalculateDividedParts(SuperStripeVertex* vertices, SuperStripe* stripe, const Emitter* e, const ResSuperStripe* r, float time);        // 0x11a3440, 0x11a3790
    void GetTexture(util::Vector3fType* out, const ResSuperStripe* r, const util::Float3* set) const { util::Float3 t; t.x = set[r->textureSource[0]].x; t.y = set[r->textureSource[1]].y; t.z = set[r->textureSource[2]].z; out->v = util::LoadFloat3(&t); } static void Draw(gfx::detail::CommandBuffer* commands, System* system, Emitter* emitter, u32 kind, void* user, View* view);        // 0x11a1330, 0x11a1730, 0x11a4190
    System* system; Heap* heap; int bufferCount, stripeMax; size_t size; int p28, activeCount; void* stripes; static SuperStripeSystem* s_Instance;
};
struct SuperStripeVertex { util::Float3 position; float width; util::Float3 side; float index; util::Float3 normal; float p2c; util::Float3 texture; float p3c; util::Float3 binormal; float p4c; };
bool BindStripeShader(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 kind, const ShaderSlots* shader, void* user, View* view); inline void DrawOneSuperStripe(gfx::detail::CommandBuffer* commands, gfx::detail::Device* device, TemporaryBuffer* buffer, Emitter* emitter, const ShaderSlots* shader, const ResSuperStripe* r, SuperStripeList* list, SuperStripe* stripe);         // 0x119fc50, 0x11a42f0, 0x11afe60
bool InitializeSuperStripeEmitter(Emitter** arg); bool FinishSuperStripe(Emitter** arg); void EndSuperStripe(Emitter** arg); bool DrawSuperStripe(DrawArg* arg); void FinalizeSuperStripeEmitter(Emitter** arg); bool CreateSuperStripeParticle(ParticleRemoveArg* arg); bool ColorSuperStripe(ParticleRemoveArg* arg); void CalculateSuperStripe(ParticleRemoveArg* arg); bool SetStripeRenderState(DrawArg* arg);
inline SuperStripeSystem::SuperStripeSystem(System* s, Heap* h, int b, int m) : system(s), heap(h), bufferCount(b), stripeMax(m), p28(0), activeCount(0), stripes(nullptr) {
    size = stripeMax * sizeof(SuperStripe); stripes = heap->Allocate(size, 128); memset(stripes, 0, stripeMax * sizeof(SuperStripe));
    CallbackSet* c = &system->GetPluginCallbacks()[2]; c->p0 = nullptr; c->initialize = InitializeSuperStripeEmitter; c->p10 = reinterpret_cast<void*>(FinishSuperStripe); c->updateMatrices = nullptr; c->p20[0] = reinterpret_cast<void*>(EndSuperStripe); c->p20[1] = reinterpret_cast<void*>(DrawSuperStripe); c->p20[2] = reinterpret_cast<void*>(FinalizeSuperStripeEmitter); c->p20[3] = reinterpret_cast<void*>(CreateSuperStripeParticle); c->removeParticle = reinterpret_cast<ParticleRemoveCallback>(ColorSuperStripe); c->calculateParticle = reinterpret_cast<void*>(CalculateSuperStripe); c->setRenderState = SetStripeRenderState;
}
// 0x11a0f50 _ZN2nn3vfx6detail16ColorSuperStripeEPNS1_17ParticleRemoveArgE
bool ColorSuperStripe(ParticleRemoveArg* arg) {
    if (arg->emitter->resource->calculationType != 0) { return false; }
    SuperStripe* stripe = static_cast<SuperStripe*>(arg->emitterSetData); if (stripe == nullptr) { return false; } stripe->lastCount = stripe->historyCount;
    util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&arg->emitter->particles.random[arg->index].x));
    util::Vector4fType* color = stripe->color; CalculateColor0(arg->emitter->calculator, &color[0], arg->emitter->data, random, arg->life, arg->time); CalculateColor1(arg->emitter->calculator, &color[1], arg->emitter->data, random, arg->life, arg->time);
    const float scale = arg->emitter->data->uniforms->colorScale; util::VectorSetX(&color[0], scale * util::VectorGetX(color[0])); util::VectorSetY(&color[0], scale * util::VectorGetY(color[0])); util::VectorSetZ(&color[0], scale * util::VectorGetZ(color[0])); util::VectorSetX(&color[1], scale * util::VectorGetX(color[1])); util::VectorSetY(&color[1], scale * util::VectorGetY(color[1])); util::VectorSetZ(&color[1], scale * util::VectorGetZ(color[1]));
    SuperStripeList* list = reinterpret_cast<SuperStripeList*>(arg->emitter->stripes); SuperStripe* s = list->first; if (s == nullptr) { list->first = stripe; } else { while (s->next != nullptr) { s = s->next; } s->next = stripe; }
    return false;
}
// 0x11a1060 _ZN2nn3vfx6detail20CalculateSuperStripeEPNS1_17ParticleRemoveArgE
void CalculateSuperStripe(ParticleRemoveArg* arg) {
    SuperStripe* stripe = static_cast<SuperStripe*>(arg->emitterSetData);
    if (stripe == nullptr) { Warning("SuperStripe instance is null\n"); return; } if (!stripe->isUsed) { Warning("SuperStripe instance is not used\n"); return; }
    SuperStripeList* list = reinterpret_cast<SuperStripeList*>(arg->emitter->stripes); if (list == nullptr) { Warning("EmitterPluginUserData is empty\n"); return; } if (!list->hasBuffer) { Warning("Vertex buffer for stripe has not allocated\n"); return; }
    SuperStripeSystem::s_Instance->Calculate(arg, stripe);
}
// 0x11a1330 _ZN2nn3vfx6detail17SuperStripeSystem10InitializeEPNS1_4HeapEPNS1_6SystemEii
void SuperStripeSystem::Initialize(Heap* heap, System* system, int bufferCount, int stripeMax) {
    if (s_Instance != nullptr) { Log("SuperStripeSystem is already initialized.\n"); }
    void* p = heap->Allocate(sizeof(SuperStripeSystem), 128); if (p == nullptr) { Warning("[SuperStripe] Memory Allocate Error!! : %d\n", 0x38); return; }
    s_Instance = new (p) SuperStripeSystem(system, heap, bufferCount, stripeMax);
}
// 0x11a4190 _ZN2nn3vfx6detail17SuperStripeSystem4DrawEPNS_3gfx6detail13CommandBufferEPNS1_6SystemEPNS1_7EmitterEjPvPNS1_4ViewE
void SuperStripeSystem::Draw(gfx::detail::CommandBuffer* commands, System* system, Emitter* e, u32 kind, void* user, View* view) {
    SuperStripeList* list = reinterpret_cast<SuperStripeList*>(e->stripes); const ResSuperStripe* r = static_cast<const ResSuperStripe*>(e->data->pluginData); gfx::detail::Device* device = system->device; TemporaryBuffer* buffer = view->memory; const ShaderSlots* shader = kind == 3 ? nullptr : e->data->shaders[kind];
    if (!BindStripeShader(commands, e, kind, shader, user, view)) { return; }
    const int slot = e->data->p3d0; commands->SetVertexBuffer(slot, *GetDynamicAddress(&e->attributes[5], list->bufferIndex), sizeof(SuperStripeVertex), e->dynamic.size);
    for (SuperStripe* s = list->first; s != nullptr; s = s->next) { if (s->count > 0) { DrawOneSuperStripe(commands, device, buffer, e, shader, r, list, s); } }
    for (int i = 0; i < e->particleCapacity; ++i) { SuperStripe* s = static_cast<SuperStripe*>(e->properties[i].emitterSetData); if (s != nullptr && s->isUsed && s->count > 0) { DrawOneSuperStripe(commands, device, buffer, e, shader, r, list, s); } }
}
inline float GetMaximum(const ResEmitterAnimation* animation, float value) { const int count = animation->count; for (int i = 0; i < count; ++i) { if (value < animation->keys[i].x) { value = animation->keys[i].x; } } return value; }
int GetStripeHistory(const Emitter* e, int life);                          // 0x119fb00
inline bool SuperStripeSystem::CreateVertexBuffer(Emitter* e) {
    const ResSuperStripe* r = static_cast<const ResSuperStripe*>(e->data->pluginData); const int history = static_cast<int>(r->historyMax); SuperStripeList* list = reinterpret_cast<SuperStripeList*>(e->stripes); const int more = GetStripeHistory(e, history); list->stripeMax = e->particleCapacity + more;
    list->vertexMax = 2 * (r->divideCount * (history - 1) + history); const int n = list->vertexMax * list->stripeMax; list->vertexCount = n * bufferCount; list->hasBuffer = false;
    const size_t bytes = n * sizeof(SuperStripeVertex); if (n != 0 && e->CreateDynamicAttribute(bufferCount, bytes)) { list->hasBuffer = true; } return list->hasBuffer;
}
// 0x11a0c40 _ZN2nn3vfx6detail28InitializeSuperStripeEmitterEPPNS1_7EmitterE
bool InitializeSuperStripeEmitter(Emitter** arg) {
    if ((*arg)->resource->calculationType != 0) { return false; }
    Emitter::DynamicHeap* heap = &(*arg)->dynamicHeap; void* p = heap->Allocate(sizeof(SuperStripeList), 128); if (p == nullptr) { return false; }
    SuperStripeList* list = new (p) SuperStripeList(); (*arg)->stripes = reinterpret_cast<StripeList*>(list);
    const ResEmitterAnimation* a = (*arg)->data->emissionAnimation; float rate = (*arg)->resource->emissionRate; if (a != nullptr) { rate = GetMaximum(a, rate); } list->emissionRate = static_cast<u32>(ceilf(rate));
    a = (*arg)->data->lifeAnimation; float life = static_cast<float>((*arg)->resource->life); if (a != nullptr) { life = GetMaximum(a, life); } list->life = static_cast<int>(life);
    const ResSuperStripe* r = static_cast<const ResSuperStripe*>((*arg)->data->pluginData); list->option.option = r->option[0]; list->option.option2 = r->option[1]; list->option.p8[0] = r->option2[0]; list->option.p8[1] = r->option2[1];
    if (!(*arg)->CreateAttribute(4, 0x60)) { return false; }
    return SuperStripeSystem::s_Instance->CreateVertexBuffer(*arg);
}
// 0x11a14f0 _ZN2nn3vfx6detail17SuperStripeSystem14AllocateStripeEPNS1_7EmitterE
SuperStripe* SuperStripeSystem::AllocateStripe(Emitter* emitter) {
    SuperStripe* all = static_cast<SuperStripe*>(stripes);
    for (int i = 0; i < stripeMax; ++i) {
        if (!all[p28].isUsed) {
            SuperStripe* stripe = &all[p28]; const u32 count = static_cast<u32>(static_cast<const ResSuperStripe*>(emitter->data->pluginData)->historyMax); Emitter::DynamicHeap* heap = &emitter->dynamicHeap;
            stripe->history = static_cast<SuperStripeHistory*>(heap->Allocate(count * sizeof(SuperStripeHistory), 128)); if (stripe->history == nullptr) { ReportEmitter(emitter, 0x4000); Warning("Buffer for stripe history is not enough\n"); return nullptr; }
            for (u32 k = 0; k < count - 1; ++k) { stripe->history[k].next = &stripe->history[k + 1]; } for (u32 k = 1; k < count; ++k) { stripe->history[k].previous = &stripe->history[k - 1]; }
            stripe->history[count - 1].next = &stripe->history[0]; stripe->history[0].previous = &stripe->history[count - 1]; stripe->oldest = stripe->history; stripe->newest = stripe->history;
            stripe->isUsed = true; stripe->time = 0.0f; stripe->historyCount = 0; stripe->count = 0; stripe->next = nullptr; ++activeCount; return stripe;
        }
        ++p28; if (p28 >= stripeMax) { p28 = 0; }
    }
    ReportEmitter(emitter, 0x2000); Warning("There is no available Stripe instance.\n"); return nullptr;
}
struct StripeUniforms { util::Vector4fType random; StripeOption option; util::Vector4fType color[2]; float time, count, side, life; util::Float3 p50; float p5c; };        // 0x60 bytes
__attribute__((always_inline)) inline void DrawPart(gfx::detail::CommandBuffer* commands, TemporaryBuffer* buffer, const ShaderSlots* shader, util::Vector4fType random, const StripeOption& option, util::Vector4fType color0, util::Vector4fType color1, int points, float time, float life, util::Vector3fType p50, float side, const SuperStripeList* list, const SuperStripe* stripe) {
    gfx::detail::GpuAddress address; StripeUniforms* u = static_cast<StripeUniforms*>(buffer->Allocate(&address, sizeof(StripeUniforms)));
    if (u == nullptr) { ReportEmitter(nullptr, 0x8000); return; }
     const float total = static_cast<float>(points); u->random = random; u->option = option; u->color[0] = color0; u->color[1] = color1; u->time = time; u->count = total; u->side = side; u->life = life; util::StoreFloat3(&u->p50, p50.v); u->p5c = 0.0f;
    const int vertex = shader->pluginVertex, pixel = shader->pluginPixel; if (vertex != -1) { commands->SetConstantBuffer(vertex, 0, address, sizeof(StripeUniforms)); } if (pixel != -1) { commands->SetConstantBuffer(pixel, 4, address, sizeof(StripeUniforms)); }
    buffer->Flush(); commands->Draw(4, stripe->count, stripe->index * list->vertexMax);
}
// 0x11a42f0 _ZN2nn3vfx6detail18DrawOneSuperStripeEPNS_3gfx6detail13CommandBufferEPNS3_6DeviceEPNS1_15TemporaryBufferEPNS1_7EmitterEPKNS1_11ShaderSlotsEPKNS1_14ResSuperStripeEPNS1_15SuperStripeListEPNS1_11SuperStripeE
inline void DrawOneSuperStripe(gfx::detail::CommandBuffer* commands, gfx::detail::Device* device, TemporaryBuffer* buffer, Emitter* emitter, const ShaderSlots* shader, const ResSuperStripe* r, SuperStripeList* list, SuperStripe* stripe) {
    { const util::Vector4fType random = stripe->random; const StripeOption option = list->GetOption(); DrawPart(commands, buffer, shader, random, option, stripe->color[0], stripe->color[1], stripe->historyCount + r->divideCount * (stripe->historyCount - 1), stripe->time, stripe->life, stripe->p40, 0.0f, list, stripe); }
    if (r->drawType == 1) { const util::Vector4fType random = stripe->random; const StripeOption option = list->GetOption(); DrawPart(commands, buffer, shader, random, option, stripe->color[0], stripe->color[1], stripe->historyCount + r->divideCount * (stripe->historyCount - 1), stripe->time, stripe->life, stripe->p40, 1.0f, list, stripe); }
}
inline float32x4_t Mix(const util::Vector3fType& a, const util::Vector3fType& b, float t) { const float rest = 1.0f - t; return vaddq_f32(vmulq_n_f32(a.v, rest), vmulq_n_f32(b.v, t)); }
// 0x11a3f10 _ZN2nn3vfx6detail15GetPointOfCurveEPNS_4util12Vector3fTypeES4_PKNS1_18SuperStripeHistoryEiif
void GetPointOfCurve(util::Vector3fType* position, util::Vector3fType* side, const SuperStripeHistory* h, int index, int count, float t) {
    util::Vector3fType p0, p1, t0, t1;
    if (index == 0) {
        const SuperStripeHistory *b = h->next, *c = b->next; p0 = h->position; p1 = b->position;
        t1.v = (vmulq_n_f32(vsubq_f32(c->position.v, h->position.v), 0.5f)); t0.v = (vmulq_n_f32(vaddq_f32(vsubq_f32(b->position.v, h->position.v), vsubq_f32(b->position.v, c->position.v)), 0.25f));
        side->v = Mix(h->side, b->side, t);
    } else if (index == count - 1) {
        const SuperStripeHistory *a = h->previous, *z = a->previous; t = 1.0f; p0 = a->position; p1 = h->position;
        t0.v = (vmulq_n_f32(vsubq_f32(h->position.v, z->position.v), 0.5f)); t1.v = (vmulq_n_f32(vaddq_f32(vsubq_f32(a->position.v, h->position.v), vsubq_f32(a->position.v, z->position.v)), -0.25f));
        side->v = Mix(a->side, h->side, t);
    } else if (index == count - 2) {
        const SuperStripeHistory *b = h->next, *a = b->previous, *z = a->previous; p0 = a->position; p1 = b->position;
        t0.v = (vmulq_n_f32(vsubq_f32(b->position.v, z->position.v), 0.5f)); t1.v = (vmulq_n_f32(vaddq_f32(vsubq_f32(a->position.v, b->position.v), vsubq_f32(a->position.v, z->position.v)), -0.25f));
        side->v = Mix(a->side, b->side, t);
    } else {
        const SuperStripeHistory *b = h->next, *c = b->next, *z = h->previous; p0 = h->position; p1 = b->position;
        t0.v = (vmulq_n_f32(vsubq_f32(b->position.v, z->position.v), 0.5f)); t1.v = (vmulq_n_f32(vsubq_f32(c->position.v, h->position.v), 0.5f));
        side->v = Mix(h->side, b->side, t);
    }
    CalculateHermite(position, p0, t0, p1, t1, t);
}
inline float Select(bool isFirst, float a, float b) { return isFirst ? a : b; }
inline void GetTexture(util::Vector3fType* out, const ResSuperStripe* r, const util::Float3* set) { util::Float3 t; t.x = set[r->textureSource[0]].x; t.y = set[r->textureSource[1]].y; t.z = set[r->textureSource[2]].z; out->v = util::LoadFloat3(&t); }
inline void GetTextureOfRate(util::Vector3fType* out, const ResSuperStripe* r, int i, int count, float time, int most) { util::Float3 set[2]; const float t = static_cast<float>(i) / static_cast<float>(count - 1); set[0].x = set[0].y = set[0].z = t; float u = (time + static_cast<float>(i)) / static_cast<float>(most); if (u > 1.0f) { u = 1.0f; } set[1].x = set[1].y = set[1].z = u; GetTexture(out, r, set); }
inline void GetTextureOfLength(util::Vector3fType* out, const ResSuperStripe* r, int i, const SuperStripeVertex* v, float lifeTime, float length, float rate) { util::Float3 set[2]; set[0].x = Select(i == 0, 0.0f, v->texture.x + length * rate); set[0].y = Select(i == 0, 0.0f, v->texture.y + length * rate); set[0].z = Select(i == 0, 0.0f, v->texture.z + length * rate); const float first = lifeTime * 0.1f; set[1].x = Select(i == 0, first, v->texture.x - length * 0.1f); set[1].y = Select(i == 0, first, v->texture.y - length * 0.1f); set[1].z = Select(i == 0, first, v->texture.z - length * 0.1f);  GetTexture(out, r, set); }
// 0x11a3440 _ZN2nn3vfx6detail17SuperStripeSystem14CalculatePartsEPNS1_17SuperStripeVertexEPNS1_11SuperStripeEPKNS1_7EmitterEPKNS1_14ResSuperStripeEf
inline void SuperStripeSystem::CalculateParts(SuperStripeVertex* vertices, SuperStripe* stripe, const Emitter* e, const ResSuperStripe* r, float time) {
    const int count = stripe->historyCount; if (count <= 1) { stripe->count = 0; return; }
    const SuperStripeHistory* h = stripe->newest->next; float rate = 0.0f;
    if (r->textureType == 1) { float length = 0.0f; const SuperStripeHistory* p = h; for (int i = 0; i < count - 1; ++i) { p = p->next; util::Vector3fType d; d.v = vsubq_f32(p->position.v, p->previous->position.v); length += util::VectorLength(d); } rate = 1.0f / length; }
    const float scale = GetFadeScale(e); time = stripe->time - floorf(stripe->time) + time; size_t n = 0;
    for (int i = 0; i < count; ++i) {
        util::Vector3fType texture; texture.v = vdupq_n_f32(0.0f);
        switch (r->textureType) {
        case 0: { const int most = static_cast<int>(r->historyMax) - 1; GetTextureOfRate(&texture, r, i, count, time, most); break; }
        case 1: { util::Vector3fType d; d.v = vsubq_f32(h->previous->position.v, h->position.v); const float length = util::VectorLength(d); int last = (i - 1) * 2; if (last < 0) { last = 0; } GetTextureOfLength(&texture, r, i, &vertices[last], stripe->lifeTime, length, rate); break; }
        }
        SuperStripeVertex *a = &vertices[i * 2], *b = &vertices[i * 2 + 1]; const float width = scale * h->width; util::StoreFloat3(&a->position, h->position.v); util::StoreFloat3(&b->position, h->position.v); a->width = width; b->width = -width; 
        util::StoreFloat3(&a->side, h->side.v); util::StoreFloat3(&b->side, h->side.v); util::StoreFloat3(&a->normal, h->normal.v); util::StoreFloat3(&b->normal, h->normal.v); util::StoreFloat3(&a->texture, texture.v); util::StoreFloat3(&b->texture, texture.v); a->index = static_cast<float>(i); b->index = static_cast<float>(i);
        n = i * 2 + 2; h = h->next;
    }
    stripe->count = static_cast<int>(n);
    if (r->type != 0 && r->type != 3) { h = stripe->newest; for (int i = 0; i < count; ++i) { h = h->next; util::StoreFloat3(&vertices[i * 2].binormal, h->binormal.v); util::StoreFloat3(&vertices[i * 2 + 1].binormal, h->binormal.v); } }
}
// 0x11a3790 _ZN2nn3vfx6detail17SuperStripeSystem21CalculateDividedPartsEPNS1_17SuperStripeVertexEPNS1_11SuperStripeEPKNS1_7EmitterEPKNS1_14ResSuperStripeEf
inline void SuperStripeSystem::CalculateDividedParts(SuperStripeVertex* vertices, SuperStripe* stripe, const Emitter* e, const ResSuperStripe* r, float time) {
    const int count = stripe->historyCount; if (count <= 2) { stripe->count = 0; return; }
    const SuperStripeHistory* h = stripe->newest->next; float rate = 0.0f;
    if (r->textureType == 1) { float length = 0.0f; const SuperStripeHistory* p = h; for (int i = 0; i < count - 1; ++i) { p = p->next; util::Vector3fType d; d.v = vsubq_f32(p->position.v, p->previous->position.v); length += util::VectorLength(d); } rate = 1.0f / length; }
    const float scale = GetFadeScale(e); const int divide = r->divideCount, points = count + divide * (count - 1); const float step = 1.0f / static_cast<float>(divide + 1); size_t n = 0;
    time = stripe->time - floorf(stripe->time) + time; { int i = 0; int index_ = 0; util::Vector3fType before; before.v = vdupq_n_f32(0.0f);
    for (; i < points; ++i) {
        const float at = step * static_cast<float>(i); const int index = static_cast<int>(floorf(at)); if (index_ < index) { h = h->next; index_ = index; }
        util::Vector3fType position, side; GetPointOfCurve(&position, &side, h, index, count, at - static_cast<float>(index));
        util::Vector3fType texture; texture.v = vdupq_n_f32(0.0f);
        switch (r->textureType) {
        case 0: { const int most = static_cast<int>(r->historyMax) - 1; GetTextureOfRate(&texture, r, i, points, time, most + divide * most); break; }
        case 1: { float length = 0.0f; if (i != 0) { util::Vector3fType d; d.v = vsubq_f32(position.v, before.v); length = util::VectorLength(d); } before = position; int last = (i - 1) * 2; if (last < 0) { last = 0; } GetTextureOfLength(&texture, r, i, &vertices[last], stripe->lifeTime, length, rate); break; }
        }
        SuperStripeVertex *a = &vertices[i * 2], *b = &vertices[i * 2 + 1]; const float width = h->width; util::StoreFloat3(&a->position, position.v); util::StoreFloat3(&b->position, position.v); a->width = scale * width; b->width = -(scale * width);
        util::StoreFloat3(&a->side, side.v); util::StoreFloat3(&b->side, side.v); util::StoreFloat3(&a->normal, h->normal.v); util::StoreFloat3(&b->normal, h->normal.v); util::StoreFloat3(&a->texture, texture.v); util::StoreFloat3(&b->texture, texture.v); a->index = static_cast<float>(i); b->index = static_cast<float>(i); n = i * 2 + 2;
    } }
    stripe->count = static_cast<int>(n);
    if (r->type != 0 && r->type != 3) {
        const SuperStripeHistory* s = stripe->newest->next; int last = 0;
        for (int i = 0; i < points; ++i) {
            const float at = step * static_cast<float>(i); const int index = static_cast<int>(floorf(at)); if (last < index) { s = s->next; last = index; }
            const float t = at - static_cast<float>(index); const float32x4_t binormal = util::Normalize(vfmaq_n_f32(s->binormal.v, vsubq_f32(s->next->binormal.v, s->binormal.v), t));
            util::StoreFloat3(&vertices[i * 2].binormal, binormal); util::StoreFloat3(&vertices[i * 2 + 1].binormal, binormal);
        }
    }
}
void CalculateParticlePosition(const void* system, util::Vector3fType* out, const EmitterResource* resource, const util::Vector3fType& base, const util::Vector4fType& random, float time);        // 0x1197570
void CalculateParticleColor0(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, const util::Float4& color, const util::Float3& animated, float alpha, float life, float time);       // 0x1196510
void CalculateParticleColor1(const void* system, util::Vector4fType* out, const EmitterResource* resource, const util::Float4& random, const util::Float4& color, const util::Float3& animated, float alpha, float life, float time);       // 0x1196d40
inline void GetScale(util::Vector3fType* out, const ParticleRemoveArg* arg) {
    util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&arg->emitter->particles.random[arg->index].x)); util::Vector3fType base; base.v = vld1q_f32(&arg->emitter->particles.velocity[arg->index].x); CalculateScale(arg->emitter->calculator, out, arg->emitter->data, base, random, arg->life, arg->time);
}
inline void GetRotation(util::Vector3fType* out, const ParticleRemoveArg* arg) {
    const void* calculator = arg->emitter->calculator; util::Vector3fType start; start.v = vld1q_f32(&arg->emitter->particles.p28[arg->index].x); util::Vector4fType random; random.v = vld1q_f32(&arg->emitter->particles.random[arg->index].x); CalculateParticlePosition(calculator, out, arg->emitter->data, start, random, arg->time);
}
inline bool IsNew(const SuperStripe* s) { const float before = floorf(s->lastTime), time = s->time; return floorf(time) - before > 0.0f || time == 0.0f; }
inline float SinDegree(float degrees) { const u32 angle = static_cast<u32>(static_cast<s64>(degrees * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatDegree180))); const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24]; const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; return sample->sin + sample->sinStep * rate; }
inline float32x4_t CrossProduct(float32x4_t a, float32x4_t b) { return vfmsq_f32(vmulq_f32(util::PermuteYZXW(a), util::PermuteZXYW(b)), util::PermuteZXYW(a), util::PermuteYZXW(b)); }
inline float Length2(float32x4_t v) { return vget_lane_f32(util::LengthSquared(v), 0); }
inline void AddLength(SuperStripe* stripe, float32x4_t d) { util::Vector3fType v; v.v = d; stripe->lifeTime += util::VectorLength(v); }
inline void GetPosition(util::Vector3fType* out, const ParticleRemoveArg* arg, const ResSuperStripe* r) {
    const bool isLocal = r->isWorld == 0; const Emitter* m = arg->emitter; util::Vector3fType v; v.v = util::LoadFloat3(&m->particles.position[arg->index]);
    if (isLocal) { util::Matrix4x3fType matrix; LoadFollowMatrix(&matrix, m, m->particles.matrix[0][arg->index], m->particles.matrix[1][arg->index], m->particles.matrix[2][arg->index]); util::VectorTransform(out, v, matrix); } else { *out = v; }
}
inline void GetMovement(util::Vector3fType* out, const ParticleRemoveArg* arg, const ResSuperStripe* r) {
    const bool isLocal = r->isWorld == 0; const Emitter* m = arg->emitter; util::Vector3fType v; v.v = util::LoadFloat3(&m->particles.movement[arg->index]);
    if (isLocal) { util::Matrix4x3fType rotation; LoadFollowMatrix(&rotation, m, m->particles.matrix[0][arg->index], m->particles.matrix[1][arg->index], m->particles.matrix[2][arg->index]); rotation.v[3] = vdupq_n_f32(0.0f); util::VectorTransform(out, v, rotation); } else { *out = v; }
}
// The points that are already there go on with their own speed.
inline void MovePoints(const SuperStripe* stripe, SuperStripeHistory* const* next, const ResSuperStripe* r, float step, float drag) {
    const float rate = step * drag; util::Vector3fType gravity; util::VectorSet(&gravity, rate * r->gravity.x, rate * r->gravity.y, rate * r->gravity.z);
    for (int i = 1; i < stripe->historyCount; ++i) { SuperStripeHistory* h = *next; next = &h->next; h->velocity.v = vaddq_f32(gravity.v, vmulq_n_f32(h->velocity.v, drag)); h->position.v = vaddq_f32(h->position.v, vmulq_n_f32(h->velocity.v, step)); }
}
__attribute__((always_inline)) inline void SetNoiseVelocity(SuperStripeHistory* h, const SuperStripe* stripe, const ParticleRemoveArg* arg, const ResSuperStripe* r) {
    util::Vector4fType random; random.v = vld1q_f32(&arg->emitter->particles.random[arg->index].x); const float power = r->noisePower; const float time = stripe->time; const float x = r->noise.x * r->noiseSpeed, y = r->noise.y * r->noiseSpeed, z = r->noise.z * r->noiseSpeed;
    util::VectorSetX(&h->velocity, SinDegree(time * x + 360.0f * util::VectorGetX(random)) + SinDegree(time * 0.5f + 360.0f * util::VectorGetY(random)));
    util::VectorSetY(&h->velocity, SinDegree(time * y + 360.0f * util::VectorGetY(random)) + SinDegree(time * 0.5f + 360.0f * util::VectorGetZ(random)));
    util::VectorSetZ(&h->velocity, SinDegree(time * z + 360.0f * util::VectorGetZ(random)) + SinDegree(time * 0.5f + 360.0f * util::VectorGetW(random)));
    h->velocity.v = vsetq_lane_f32(0.0f, h->velocity.v, 3); h->velocity.v = vmulq_n_f32(h->velocity.v, power);
}
const float32x4_t AxisX = { 1.0f, 0.0f, 0.0f, 0.0f }, AxisY = { 0.0f, 1.0f, 0.0f, 0.0f };
inline util::Vector3fType NormalizeV(util::Vector3fType v) { util::Vector3fType r; r.v = util::Normalize(v.v); return r; }
__attribute__((always_inline)) inline void SetNormal(util::Vector3fType* out, util::Vector3fType direction) {     // at a right angle to a line
    const float32x4_t n = NormalizeV(direction).v, up = { 0.0f, 1.0f, 0.0f, 0.0f }; const float32x4_t m = vmulq_f32(n, up); float32x2_t sum = vadd_f32(vget_high_f32(m), vget_low_f32(m)); sum = vpadd_f32(sum, sum); const float d = vget_lane_f32(sum, 0);
    if (fabsf(fabsf(d) - 1.0f) < 0.00001f) { const float32x4_t x = { 1.0f, 0.0f, 0.0f, 0.0f }; out->v = util::Normalize(vmulq_n_f32(x, d)); } else { out->v = util::Normalize(CrossProduct(n, up)); }
}
inline util::Vector3fType GetV(float32x4_t v) { util::Vector3fType o; o.v = v; return o; }
inline float32x4_t RowOf(const util::Matrix4x3fType& m) { return m.v[3]; }
void RotateAroundAxis(util::Vector3fType* out, const util::Vector3fType& a, const util::Vector3fType& axis, float angle);        // 0x1194180
inline void RotateAxis(util::Vector3fType* out, const util::Vector3fType& a, const util::Vector3fType& axis, float angle) {
    const float x = util::VectorGetX(axis), y = util::VectorGetY(axis), z = util::VectorGetZ(axis);
    const float c = util::CosEst(angle); const float s = util::SinEst(angle); const float xx = x * x; const float t = 1.0f - c; const float xyT = x * y * t;
    util::Matrix4x3fType m;
    util::VectorSet(reinterpret_cast<util::Vector3fType*>(&m.v[0]), c + xx * t, xyT - s * z, z * x * t + s * y);
    util::VectorSet(reinterpret_cast<util::Vector3fType*>(&m.v[1]), xyT + s * z, y * y * t + c, y * z * t - x * s);
    util::VectorSet(reinterpret_cast<util::Vector3fType*>(&m.v[2]), z * x * t - s * y, x * s + y * z * t, c + z * z * t);
    m.v[3] = vdupq_n_f32(0.0f); util::VectorTransform(out, a, m);
}
// 0x11a18e0 _ZN2nn3vfx6detail17SuperStripeSystem16CalculateHistoryEPNS1_17ParticleRemoveArgEPNS1_11SuperStripeEPKNS1_14ResSuperStripeEb
void SuperStripeSystem::CalculateHistory(ParticleRemoveArg* arg, SuperStripe* stripe, const ResSuperStripe* r, bool isNew) {
    util::Vector4fType color0, color1; const float step = arg->emitter->step, drag = r->drag + (1.0f - step) * (1.0f - r->drag); { const Emitter* e = arg->emitter; util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&e->particles.random[arg->index].x)); const void* calculator = e->calculator; util::Vector3fType animated; animated.v = util::LoadFloat3(e->animatedColor0); CalculateParticleColor0(calculator, &color0, e->data, random, *reinterpret_cast<const util::Float4*>(&e->color[0]), *reinterpret_cast<const util::Float3*>(&animated), e->animatedAlpha0, arg->life, arg->time); }
        { const Emitter* e = arg->emitter; util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&e->particles.random[arg->index].x)); const void* calculator = e->calculator; util::Vector3fType animated; animated.v = util::LoadFloat3(e->animatedColor1); CalculateParticleColor1(calculator, &color1, e->data, random, *reinterpret_cast<const util::Float4*>(&e->color[1]), *reinterpret_cast<const util::Float3*>(&animated), e->animatedAlpha1, arg->life, arg->time); }
    if (!isNew) {
        util::Vector3fType size, position; SuperStripeHistory* n = stripe->newest->next; GetScale(&size, arg); size.v = vmulq_f32(size.v, arg->emitter->set->scaleTotal);
        const float32x4_t before = n->position.v; GetPosition(&position, arg, r); n->position = position; stripe->p40 = n->position; AddLength(stripe, vsubq_f32(position.v, before)); n->width = util::VectorGetX(size); n->binormal.v = arg->emitter->matrix.v[1];
        MovePoints(stripe, &stripe->newest->next->next, r, step, drag); return;
    }
    const int type = r->type; SuperStripeHistory* h = stripe->newest; SuperStripeHistory** next = &h->next;
    if (type == 3) {
        SuperStripeHistory* n = *next; stripe->newest = h->previous; if (static_cast<float>(stripe->historyCount) < r->historyMax - 1.0f) { ++stripe->historyCount; }
        { util::Vector3fType position; GetPosition(&position, arg, r); h->position = position; } stripe->p40 = h->position; MovePoints(stripe, next, r, step, drag); SetNoiseVelocity(h, stripe, arg, r);
        if (r->isWorld != 0) { util::VectorSet(&h->binormal, 0.0f, 1.0f, 0.0f); } else { h->binormal.v = util::ClearW(arg->emitter->matrix.v[1]); }
        { util::Vector3fType size; GetScale(&size, arg); h->width = util::VectorGetX(size) * vgetq_lane_f32(arg->emitter->set->scaleTotal, 0); }
        if (stripe->historyCount == 1) {
            util::Vector3fType* side = &h->side; GetMovement(side, arg, r); util::Vector3fType gravity; const float life = arg->life; util::VectorSet(&gravity, life * r->gravity.x, life * r->gravity.y, life * r->gravity.z); side->v = vaddq_f32(side->v, gravity.v); if (Length2(side->v) < 0.00001f) { h->side.v = AxisY; h->normal.v = AxisX; } else { const float32x4_t n = NormalizeV(h->side).v, up = { 0.0f, 1.0f, 0.0f, 0.0f }; const float32x4_t m = vmulq_f32(n, up); float32x2_t sum = vadd_f32(vget_high_f32(m), vget_low_f32(m)); sum = vpadd_f32(sum, sum); const float dot = vget_lane_f32(sum, 0);
    if (fabsf(fabsf(dot) - 1.0f) < 0.00001f) { const float32x4_t x = { 1.0f, 0.0f, 0.0f, 0.0f }; h->normal.v = util::Normalize(vmulq_n_f32(x, dot)); } else { h->normal.v = util::Normalize(CrossProduct(n, up)); } }
        } else {
            SuperStripeHistory* p = h->next; util::Vector3fType line; line.v = vsubq_f32(h->position.v, p->position.v); h->side = line;
            if (Length2(h->side.v) < 0.00001f) {
                util::Vector3fType d; d.v = vsubq_f32(h->position.v, p->position.v); if (Length2(d.v) < 0.00001f) { h->normal = p->normal; h->side = p->side; } else { const float32x4_t n = NormalizeV(d).v, up = { 0.0f, 1.0f, 0.0f, 0.0f }; const float32x4_t m = vmulq_f32(n, up); float32x2_t sum = vadd_f32(vget_high_f32(m), vget_low_f32(m)); sum = vpadd_f32(sum, sum); const float dot = vget_lane_f32(sum, 0);
    if (fabsf(fabsf(dot) - 1.0f) < 0.00001f) { const float32x4_t x = { 1.0f, 0.0f, 0.0f, 0.0f }; h->normal.v = util::Normalize(vmulq_n_f32(x, dot)); } else { h->normal.v = util::Normalize(CrossProduct(n, up)); } }
            } else {
                const float32x4_t direction = NormalizeV(h->side).v, side = NormalizeV(p->side).v, normal = NormalizeV(p->normal).v;
                h->normal.v = util::Normalize(CrossProduct(direction, util::Normalize(CrossProduct(normal, side))));
            }
            if (stripe->historyCount == 2) {
                if (arg->emitter->resource->isRotated) {
                    h->side.v = util::Normalize(h->side.v); h->normal.v = util::Normalize(h->normal.v);
                    util::Vector4fType random; random.v = vld1q_f32(&arg->emitter->particles.random[arg->index].x); const util::Float4* rotation = arg->emitter->data->uniforms->rotation; const float range = rotation[1].z; RotateAxis(&h->normal, h->normal, h->side, rotation[0].z + range * util::VectorGetX(random));
                }
                p->normal = h->normal; h->next->side = h->side; h->next->normal.v = util::Normalize(h->next->normal.v); h->next->side.v = util::Normalize(h->next->side.v);
            }
        }
        h->side.v = util::Normalize(h->side.v); h->normal.v = util::Normalize(h->normal.v);
        util::Vector3fType move; if (stripe->historyCount == 1) { move.v = h->position.v; } else { const float32x4_t before = n->position.v; move.v = vsubq_f32(h->position.v, before); } AddLength(stripe, move.v); return;
    }
    util::Vector3fType size, position; SuperStripeHistory* n = *next; stripe->newest = h->previous; GetScale(&size, arg); size.v = vmulq_f32(size.v, arg->emitter->set->scaleTotal);
    GetPosition(&position, arg, r); h->position = position; stripe->p40 = h->position;
    AddLength(stripe, stripe->historyCount == 0 ? position.v : vsubq_f32(position.v, n->position.v)); h->width = util::VectorGetX(size);
    if (r->isWorld != 0) { util::VectorSet(&h->binormal, 0.0f, 1.0f, 0.0f); } else { h->binormal.v = util::ClearW(arg->emitter->matrix.v[1]); }
    if ((r->type == 1 || r->type == 2) && arg->emitter->resource->isRotated) {
        util::Vector3fType direction; direction.v = vdupq_n_f32(0.0f);
        if (stripe->historyCount >= 1) { direction.v = vaddq_f32(vmulq_n_f32(vsubq_f32(h->position.v, h->next->position.v), 1.0f / arg->emitter->step), vdupq_n_f32(0.0f)); } else { direction = h->side; }
        if (Length2(direction.v) < 0.00001f) { direction.v = arg->emitter->matrix.v[2]; }
        direction.v = util::Normalize(direction.v); util::Vector3fType rotation; GetRotation(&rotation, arg);
        RotateAroundAxis(&h->binormal, h->binormal, direction, util::VectorGetZ(rotation)); h->binormal.v = util::Normalize(h->binormal.v); if (stripe->historyCount == 1) { (*next)->binormal = h->binormal; }
    }
    SetNoiseVelocity(h, stripe, arg, r); if (static_cast<float>(stripe->historyCount) < r->historyMax - 1.0f) { ++stripe->historyCount; }
    if (stripe->historyCount <= 1) {
        util::Vector3fType* side = &h->side; GetMovement(side, arg, r);
        if (Length2(side->v) > 0.0f) { h->side.v = util::Normalize(side->v); } else { if (Length2(vsubq_f32(arg->emitter->matrix.v[3], arg->emitter->position)) > 0.0f) { h->side.v = NormalizeV(GetV(vsubq_f32(RowOf(arg->emitter->matrix), arg->emitter->position))).v; } else { util::VectorSet(&h->side, 0.0f, 0.001f, 0.0f); } }
        *reinterpret_cast<util::Vector3fType*>(reinterpret_cast<uintptr_t>(h) + 0x30) = *side;         // the normal, reached through its address
    } else {
        h->side.v = vsubq_f32(h->position.v, n->position.v); if (stripe->historyCount == 2) { n->side = h->side; }
        util::Vector3fType total; total.v = vdupq_n_f32(0.0f); const SuperStripeHistory* p = h; for (int i = 0; i < stripe->historyCount; ++i) { total.v = vaddq_f32(total.v, vmulq_n_f32(p->side.v, static_cast<float>(stripe->historyCount - i))); p = p->next; }
        if (Length2(total.v) > 0.0f) { total.v = util::Normalize(total.v); } h->normal = total; if (stripe->historyCount == 2) { n->normal = h->normal; }
    }
    { util::Vector3fType* v = reinterpret_cast<util::Vector3fType*>(reinterpret_cast<uintptr_t>(h) + 0x30); if (Length2(v->v) > 0.0f) { v->v = util::Normalize(v->v); } else { v->v = AxisY; } }
    MovePoints(stripe, next, r, step, drag);
}
// 0x11a1730 _ZN2nn3vfx6detail17SuperStripeSystem9CalculateEPNS1_17ParticleRemoveArgEPNS1_11SuperStripeE
void SuperStripeSystem::Calculate(ParticleRemoveArg* arg, SuperStripe* stripe) {
    Emitter* e = arg->emitter; SuperStripeList* list = reinterpret_cast<SuperStripeList*>(e->stripes); const ResSuperStripe* r = static_cast<const ResSuperStripe*>(e->data->pluginData); SuperStripeVertex* vertices = static_cast<SuperStripeVertex*>(GetDynamicPointer(&e->attributes[5], list->bufferIndex));
    stripe->time = arg->time; stripe->life = arg->life; stripe->count = 0;
    { util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&arg->emitter->particles.random[arg->index].x));
    CalculateColor0(arg->emitter->calculator, &stripe->color[0], arg->emitter->data, random, arg->life, arg->time); CalculateColor1(arg->emitter->calculator, &stripe->color[1], arg->emitter->data, random, arg->life, arg->time);
    const float scale = arg->emitter->data->uniforms->colorScale; ScaleColor(&stripe->color[0], scale); ScaleColor(&stripe->color[1], scale); }
    const bool isNew = IsNew(stripe); stripe->lastTime = arg->time; CalculateHistory(arg, stripe, r, isNew);
    SuperStripeVertex* v = &vertices[stripe->index * list->vertexMax]; if (r->divideCount != 0) { CalculateDividedParts(v, stripe, e, r, 0.0f); } else { CalculateParts(v, stripe, e, r, 0.0f); }
    FlushDynamic(&arg->emitter->attributes[5]);
}
inline void SuperStripeSystem::Free(Emitter* e, SuperStripe* stripe) { const size_t size = static_cast<u32>(static_cast<const ResSuperStripe*>(e->data->pluginData)->historyMax) * sizeof(SuperStripeHistory); void* p = stripe->history; --e->dynamicHeap.count; e->dynamicHeap.total -= util::AlignUp(size, 256); FreeDelayed(p, true); stripe->history = nullptr; stripe->isUsed = false; --activeCount; }
// 0x11a3c60 _ZN2nn3vfx6detail17SuperStripeSystem13CalculateFreeEPNS1_7EmitterE
void SuperStripeSystem::CalculateFree(Emitter* e) {
    SuperStripeList* list = reinterpret_cast<SuperStripeList*>(e->stripes); const float step = e->step; SuperStripe* volatile* first = &list->first; SuperStripe* s = *first; if (s == nullptr || !list->hasBuffer) { return; }
    const ResSuperStripe* r = static_cast<const ResSuperStripe*>(e->data->pluginData); SuperStripeVertex* vertices = static_cast<SuperStripeVertex*>(GetDynamicPointer(&e->attributes[5], list->bufferIndex)); SuperStripe* previous = nullptr;
    do {
        SuperStripe* stripe = s; const int index = s->index; const int vertexMax = list->vertexMax; s = s->next;
        if (stripe->historyCount > 0) {
            const float drag = r->drag + (1.0f - step) * (1.0f - r->drag); SuperStripeHistory* h = stripe->newest;
            for (int i = 0; i < stripe->historyCount; ++i) { h = h->next; h->velocity.v = vmulq_n_f32(vaddq_f32(h->velocity.v, vmulq_n_f32(util::LoadFloat3(&r->gravity), step)), drag); }
            h = stripe->newest; for (int i = 0; i < stripe->historyCount; ++i) { h = h->next; h->position.v = vaddq_f32(h->position.v, vmulq_n_f32(h->velocity.v, step)); }
        }
        const float time = e->step + stripe->time, last = stripe->lastTime; stripe->time = time; stripe->lastTime = time;
        if (stripe->historyCount - 1 > 0) {
            SuperStripeVertex* v = &vertices[vertexMax * index];
            if (floorf(time) - floorf(last) > 0.0f) { --stripe->historyCount; }
            const float gone = static_cast<float>(stripe->lastCount - stripe->historyCount);
            if (r->divideCount == 0) { CalculateParts(v, stripe, e, r, gone); } else { CalculateDividedParts(v, stripe, e, r, gone * static_cast<float>(r->divideCount + 1)); }
            previous = stripe;
        } else {
            *(previous == nullptr ? const_cast<SuperStripe**>(first) : &previous->next) = s; SuperStripeSystem::s_Instance->Free(e, stripe);
        }
    } while (s != nullptr);
    FlushDynamic(&e->attributes[5]);
}
} } }
