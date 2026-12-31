// nn::vfx: lines that connect the particles of an emitter. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx_stripe.h"
namespace nn { namespace vfx { namespace detail {
struct ResConnectionStripe { int type, p4; int drawType; UNKNOWN(c, 0x10); int divideCount, connectType; u32 option, option2; };       // 0, 0x10, 0x18
struct ConnectionStripeList { u32 option, option2, p8[2]; float random[4]; bool hasBuffer; int vertexCount, bufferIndex; };       // 0x10, 0x20, 0x28
typedef StripeVertex ConnectionStripeVertex;
bool InitializeConnectionStripe(Emitter** arg); void CalculateConnectionStripe(Emitter** arg); bool DrawConnectionStripe(DrawArg* arg); void FinalizeConnectionStripe(Emitter** arg); bool SetStripeRenderState(DrawArg* arg);        // 0x11aca40, 0x11acbc0, 0x11acc20, 0x11acc70, 0x119df90
struct ConnectionStripeSystem {
    ConnectionStripeSystem(System* s, int count) : p8(1.0f), pc(1.0f), p10(1.0f), p14(1.0f), system(s), bufferCount(count), p28(0) {
        CallbackSet* c = &system->GetPluginCallbacks()[0]; c->p0 = nullptr; c->initialize = InitializeConnectionStripe; c->p10 = nullptr; c->updateMatrices = nullptr; c->p20[0] = reinterpret_cast<void*>(CalculateConnectionStripe); c->p20[1] = reinterpret_cast<void*>(DrawConnectionStripe); c->p20[2] = reinterpret_cast<void*>(FinalizeConnectionStripe); c->p20[3] = nullptr; c->removeParticle = nullptr; c->calculateParticle = nullptr; c->setRenderState = SetStripeRenderState;
    }
    virtual ~ConnectionStripeSystem();
    static void Initialize(Heap* heap, System* system, int bufferCount); void Calculate(Emitter* emitter); void Draw(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 kind, void* user, View* view);        // 0x11accf0, 0x11ace40, 0x11aedc0
    void CreateVertexBuffer(Emitter* e) {
        const ResConnectionStripe* r = static_cast<const ResConnectionStripe*>(e->data->pluginData); ConnectionStripeList* list = reinterpret_cast<ConnectionStripeList*>(e->stripes);
        const int bytes = (e->particleCapacity + e->particleCapacity * r->divideCount) * 2 * sizeof(ConnectionStripeVertex) + 2 * sizeof(ConnectionStripeVertex);
        if (bytes != 0) { if (e->CreateDynamicAttribute(bufferCount, bytes)) { list->hasBuffer = true; } }
    }
    float p8, pc, p10, p14; System* system; int bufferCount; u64 p28; static ConnectionStripeSystem* s_Instance;                // 8, 0x18, 0x20, 0x28
};
// 0x11aca40 _ZN2nn3vfx6detail26InitializeConnectionStripeEPPNS1_7EmitterE
bool InitializeConnectionStripe(Emitter** arg) {
    if ((*arg)->resource->calculationType != 0) { return false; }
    const ResConnectionStripe* r = static_cast<const ResConnectionStripe*>((*arg)->data->pluginData); Emitter::DynamicHeap* heap = &(*arg)->dynamicHeap; void* p = heap->Allocate(sizeof(ConnectionStripeList), 128); if (p == nullptr) { return false; }
    ConnectionStripeList* list = new (p) ConnectionStripeList(); (*arg)->stripes = reinterpret_cast<StripeList*>(list); list->option = r->option; list->option2 = r->option2;
    list->random[0] = (*arg)->random.GetFloat(); list->random[1] = (*arg)->random.GetFloat(); list->random[2] = (*arg)->random.GetFloat(); list->random[3] = (*arg)->random.GetFloat();
    (*arg)->CreateAttribute(4, 0x60); ConnectionStripeSystem::s_Instance->CreateVertexBuffer(*arg); return true;
}
// 0x11acbc0 _ZN2nn3vfx6detail25CalculateConnectionStripeEPPNS1_7EmitterE
void CalculateConnectionStripe(Emitter** arg) {
    Emitter* e = *arg; if (e->resource->calculationType != 0) { return; }
    ConnectionStripeList* list = reinterpret_cast<ConnectionStripeList*>(e->stripes); list->bufferIndex = (list->bufferIndex + 1) % (e->set->system->isDoubleBuffered ? 3 : 2);
    ConnectionStripeSystem::s_Instance->Calculate(*arg);
}
// 0x11accf0 _ZN2nn3vfx6detail22ConnectionStripeSystem10InitializeEPNS1_4HeapEPNS1_6SystemEi
void ConnectionStripeSystem::Initialize(Heap* heap, System* system, int bufferCount) {
    if (s_Instance != nullptr) { Log("ConnectionStripeSystem is already initialized.\n"); }
    void* p = heap->Allocate(sizeof(ConnectionStripeSystem), 128); if (p == nullptr) { Warning("[ConnectedStripe] Memory Allocate Error!! : %d\n", static_cast<int>(sizeof(ConnectionStripeSystem))); return; }
    s_Instance = new (p) ConnectionStripeSystem(system, bufferCount);
}
bool BindStripeShader(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 kind, const ShaderSlots* shader, void* user, View* view);        // 0x119fc50
struct StripePart { util::Float4 random; StripeOption option; util::Float4 color[2]; }; struct StripeUniforms { StripePart part; float time, count, side, life; util::Float4 p50; };        // 0x60 bytes
__attribute__((always_inline)) inline void DrawPart(gfx::detail::CommandBuffer* commands, TemporaryBuffer* buffer, const ShaderSlots* shader, const StripePart& part, float time, float count, float side, float life, const util::Float4& p50, const ConnectionStripeList* list) {
    gfx::detail::GpuAddress address; StripeUniforms* u = static_cast<StripeUniforms*>(buffer->Allocate(&address, sizeof(StripeUniforms)));
    if (u == nullptr) { ReportEmitter(nullptr, 0x8000); return; }
    u->part = part; u->time = time; u->count = count; u->side = side; u->life = life; u->p50 = p50;
    const int vertex = shader->pluginVertex, pixel = shader->pluginPixel; if (vertex != -1) { commands->SetConstantBuffer(vertex, 0, address, sizeof(StripeUniforms)); } if (pixel != -1) { commands->SetConstantBuffer(pixel, 4, address, sizeof(StripeUniforms)); }
    buffer->Flush(); commands->Draw(4, list->vertexCount, 0);
}
__attribute__((always_inline)) inline void DrawSide(gfx::detail::CommandBuffer* commands, TemporaryBuffer* buffer, const ShaderSlots* shader, const Emitter* e, const ConnectionStripeList* list, float side) {
    StripePart part; util::Float4 p50; part.random = *reinterpret_cast<const util::Float4*>(list->random); part.option = *reinterpret_cast<const StripeOption*>(list); part.color[0] = *reinterpret_cast<const util::Float4*>(&ConnectionStripeSystem::s_Instance->p8); part.color[1] = *reinterpret_cast<const util::Float4*>(&ConnectionStripeSystem::s_Instance->p8);
    DrawPart(commands, buffer, shader, part, e->time, list->vertexCount * 0.5, side, static_cast<float>(e->resource->life), p50, list);
}
// The lines go from particle to particle: 0: in a row, 1: with the last one joined to the first, 2: from the emitter.
enum ConnectType { ConnectType_Row, ConnectType_Ring, ConnectType_Emitter };
inline const util::Float4* GetPosition(const Emitter* e, int index) { return e->particleCount < index ? nullptr : &e->particles.position[index]; }
inline const util::Float4* GetElement(const Emitter* e, const util::Float4* array, int index) { return e->particleCount < index ? nullptr : &array[index]; }
inline void GetParticlePosition(util::Vector3fType* out, const Emitter* e, int index) {
    util::Vector3fType position; const util::Float4* p = GetPosition(e, index); if (p != nullptr) { position.v = util::LoadFloat3(p); }
    util::Matrix4x3fType matrix; LoadFollowMatrix(&matrix, e, e->particles.matrix[0][index], e->particles.matrix[1][index], e->particles.matrix[2][index]); util::VectorTransform(out, position, matrix);
}
inline void GetParticleAxis(util::Vector3fType* out, const Emitter* e, const ResConnectionStripe* r, int index) {
    if (r->type == 1 || r->type == 2) {
        if (e->resource->followType == 0) { out->v = e->matrix.v[1]; } else {
            util::VectorSet(out, GetElement(e, e->particles.matrix[0], index)->y, GetElement(e, e->particles.matrix[1], index)->y, GetElement(e, e->particles.matrix[2], index)->y);
        }
    }
}
inline void GetParticleScale(util::Vector3fType* out, const Emitter* e, int index) {
    const ParticleProperty* p = &e->properties[index]; const float time = e->time - p->createTime, life = p->life; util::Float4 random; vst1q_f32(&random.x, vld1q_f32(&e->particles.random[index].x)); util::Vector3fType base; base.v = vld1q_f32(&e->particles.velocity[index].x);
    CalculateScale(e->calculator, out, e->data, base, random, life, time); out->v = vmulq_f32(out->v, e->set->scaleTotal);
}
inline float32x4_t Mix(const util::Vector3fType& a, const util::Vector3fType& b, float t) { const float rest = 1.0f - t; return vaddq_f32(vmulq_n_f32(a.v, rest), vmulq_n_f32(b.v, t)); }
inline void WritePoint(ConnectionStripeList* list, ConnectionStripeVertex* vertices, const util::Vector3fType& position, const util::Vector3fType& side, const util::Vector3fType& axis, const float& width, int index, int total) {
    const int first = index * 2, second = first + 1; ConnectionStripeVertex *a = &vertices[first], *b = &vertices[second];
    util::StoreFloat3(&a->position, position.v); util::StoreFloat3(&b->position, position.v); util::StoreFloat3(&a->side, side.v); util::StoreFloat3(&b->side, side.v); util::StoreFloat3(&a->normal, axis.v); util::StoreFloat3(&b->normal, axis.v);
    a->width = -width; b->width = width; a->rate = static_cast<float>(index) / static_cast<float>(total - 1); b->rate = static_cast<float>(index) / static_cast<float>(total - 1); a->index = static_cast<float>(index); b->index = static_cast<float>(index); list->vertexCount += 2;
}
// 0x11ace40 _ZN2nn3vfx6detail22ConnectionStripeSystem9CalculateEPNS1_7EmitterE
void ConnectionStripeSystem::Calculate(Emitter* e) {
    ConnectionStripeList* list = reinterpret_cast<ConnectionStripeList*>(e->stripes); const ResConnectionStripe* r = static_cast<const ResConnectionStripe*>(e->data->pluginData); list->vertexCount = 0;
    if (reinterpret_cast<void* const*>(&e->dynamic)[10] == nullptr) { return; }
    int count = 0; SortedParticle* sorted = nullptr; system->SortParticles(&sorted, &count, e, 1, 0, e->time); if (count == 0) { return; }
    ConnectionStripeVertex* vertices = static_cast<ConnectionStripeVertex*>(GetDynamicPointer(&e->attributes[5], list->bufferIndex));
    const int particleCount = count, type = r->connectType, divideCount = r->divideCount; int points = particleCount; if (type == ConnectType_Ring || type == ConnectType_Emitter) { ++points; } const float step = 1.0f / static_cast<float>(divideCount + 1), scale = GetFadeScale(e);
    if (!((particleCount < 2 && type == ConnectType_Ring) || divideCount != 0 || points <= 1) || (particleCount >= 3 && divideCount >= 1)) {
    const int total = points + (points - 1) * divideCount, last = particleCount - 1; int n = 0;
    {
        util::Vector3fType position = {}, side = {}, next = {}, nextSide = {}, size = {}; float width = 0.0f; util::Vector3fType axis = {};
        bool isJoined = false; if (type == ConnectType_Ring) {
            isJoined = true; const int index = sorted[last].index, first = sorted[0].index, second = sorted[1].index;
            GetParticlePosition(&position, e, index); GetParticlePosition(&next, e, first); GetParticleAxis(&axis, e, r, index); GetParticleScale(&size, e, index); width = scale * util::VectorGetX(size);
            if (divideCount > 0) { util::Vector3fType p; GetParticlePosition(&p, e, second); side.v = vsubq_f32(next.v, position.v); nextSide.v = vmulq_n_f32(vsubq_f32(p.v, position.v), 0.5f); }
            else { util::Vector3fType p; GetParticlePosition(&p, e, second); side.v = vsubq_f32(next.v, position.v); nextSide.v = vsubq_f32(p.v, next.v); }
        } else if (type == ConnectType_Emitter) {
            isJoined = true; const int index = sorted[0].index, second = sorted[1].index;
            GetParticlePosition(&next, e, index); GetParticleAxis(&axis, e, r, index); GetParticleScale(&size, e, index); width = scale * util::VectorGetX(size); position.v = e->matrix.v[3];
            if (divideCount > 0) { util::Vector3fType p; GetParticlePosition(&p, e, second); side.v = vmulq_n_f32(vaddq_f32(vsubq_f32(next.v, position.v), vsubq_f32(next.v, p.v)), 0.25f); nextSide.v = vmulq_n_f32(vsubq_f32(p.v, position.v), 0.5f); }
            else { side.v = vsubq_f32(next.v, position.v); }
        }
        if (isJoined) { WritePoint(list, vertices, position, side, axis, width, 0, total); n = 1; }
        if (divideCount > 0 && (type == ConnectType_Ring || type == ConnectType_Emitter)) {
            for (int i = 1; i <= divideCount; ++i) {
                const float t = step * static_cast<float>(i); util::Vector3fType s, p; s.v = Mix(side, nextSide, t); CalculateHermite(&p, position, side, next, nextSide, t);
                WritePoint(list, vertices, p, s, axis, width, n, total); ++n;
            }
        }
    }
    {
        util::Vector3fType position = {}, side = {}, next = {}, nextSide = {}, size = {}, axis = {};
        for (int i = 0; i < last; ++i) {
            const int index = sorted[i].index, nextIndex = sorted[i + 1].index;
            GetParticlePosition(&position, e, index); GetParticlePosition(&next, e, nextIndex); GetParticleAxis(&axis, e, r, index); GetParticleScale(&size, e, index); const float width = scale * util::VectorGetX(size);
            if (divideCount > 0) {
                if (i == 0) { util::Vector3fType p; GetParticlePosition(&p, e, sorted[2].index); side.v = vsubq_f32(next.v, position.v); nextSide.v = vmulq_n_f32(vsubq_f32(p.v, position.v), 0.5f); }
                else if (i != particleCount - 2) { util::Vector3fType p, q; const int before = sorted[i - 1].index, after = sorted[i + 2].index; GetParticlePosition(&p, e, before); GetParticlePosition(&q, e, after); side.v = vmulq_n_f32(vsubq_f32(next.v, p.v), 0.5f); nextSide.v = vmulq_n_f32(vsubq_f32(q.v, position.v), 0.5f); }
                else { util::Vector3fType p; GetParticlePosition(&p, e, sorted[i - 1].index); side.v = vmulq_n_f32(vsubq_f32(next.v, p.v), 0.5f); nextSide.v = vmulq_n_f32(vaddq_f32(vsubq_f32(position.v, next.v), vsubq_f32(position.v, p.v)), -0.25f); }
            } else { GetParticlePosition(&position, e, index); GetParticlePosition(&next, e, nextIndex); side.v = vsubq_f32(next.v, position.v); }
            WritePoint(list, vertices, position, side, axis, width, n, total); ++n;
            if (divideCount > 0) { for (int j = 1; j <= divideCount; ++j) {
                const float t = step * static_cast<float>(j); util::Vector3fType s, p; s.v = Mix(side, nextSide, t); CalculateHermite(&p, position, side, next, nextSide, t);
                WritePoint(list, vertices, p, s, axis, width, n, total); ++n;
            }
 }
        }
    }
    if (count > 1) {
        util::Vector3fType position, side, size = {}, axis = {}; const int index = sorted[last].index;
        GetParticleAxis(&axis, e, r, index); GetParticleScale(&size, e, index); const float width = scale * util::VectorGetX(size); GetParticlePosition(&position, e, index);
        bool isValid = true; if (type == ConnectType_Row || type == ConnectType_Emitter) { util::Vector3fType p; GetParticlePosition(&p, e, sorted[particleCount - 2].index); side.v = vsubq_f32(position.v, p.v); }
        else if (type == ConnectType_Ring) { util::Vector3fType p; GetParticlePosition(&p, e, sorted[0].index); side.v = vsubq_f32(p.v, position.v); }
        else { isValid = false; }
        if (isValid) {
            const int first = n * 2; ConnectionStripeVertex* a = &vertices[first]; util::StoreFloat3(&a->position, position.v); const int second = first + 1; ConnectionStripeVertex* b = &vertices[second]; util::StoreFloat3(&b->position, position.v); util::StoreFloat3(&a->side, side.v); util::StoreFloat3(&b->side, side.v); util::StoreFloat3(&a->normal, axis.v); util::StoreFloat3(&b->normal, axis.v); a->width = -width; b->width = width; a->rate = static_cast<float>(n) / static_cast<float>(total - 1); b->rate = static_cast<float>(n) / static_cast<float>(total - 1); a->index = static_cast<float>(n); b->index = static_cast<float>(n); list->vertexCount += 2;
        }
    }
    }
    FlushDynamic(&e->attributes[5]);
}
// 0x11aedc0 _ZN2nn3vfx6detail22ConnectionStripeSystem4DrawEPNS_3gfx6detail13CommandBufferEPNS1_7EmitterEjPvPNS1_4ViewE
void ConnectionStripeSystem::Draw(gfx::detail::CommandBuffer* commands, Emitter* e, u32 kind, void* user, View* view) {
    ConnectionStripeList* list = reinterpret_cast<ConnectionStripeList*>(e->stripes); if (list->vertexCount == 0) { return; }
    const ResConnectionStripe* r = static_cast<const ResConnectionStripe*>(e->data->pluginData); TemporaryBuffer* buffer = view->memory; const ShaderSlots* shader = kind == 3 ? nullptr : e->data->shaders[kind];
    if (!BindStripeShader(commands, e, kind, shader, user, view)) { return; }
    commands->SetVertexBuffer(e->data->p3d0, *vfx::detail::GetDynamicAddress(reinterpret_cast<const u8*>(e) + 0x7a8, list->bufferIndex), sizeof(ConnectionStripeVertex), e->dynamic.size);
    DrawSide(commands, buffer, shader, e, list, 0.0f);
    if (r->drawType == 1) { DrawSide(commands, buffer, shader, e, list, 1.0f); }
}
} } }
