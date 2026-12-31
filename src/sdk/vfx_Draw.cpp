// nn::vfx: what an emitter gives to the shaders, and how its particles are drawn. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
inline void SetConstantBuffer(gfx::detail::CommandBuffer* commands, int vertex, int pixel, const gfx::detail::GpuAddress& address, size_t size) { if (vertex != -1) { commands->SetConstantBuffer(vertex, 0, address, size); } if (pixel != -1) { commands->SetConstantBuffer(pixel, 4, address, size); } }
// 0x119ff50 _ZN2nn3vfx6detail17EmitterCalculator12BindUniformsEPNS_3gfx6detail13CommandBufferEPNS1_7EmitterEPKNS1_11ShaderSlotsEPNS1_4ViewE
bool EmitterCalculator::BindUniforms(gfx::detail::CommandBuffer* commands, Emitter* emitter, const ShaderSlots* shader, View* view) {
    if (view->address != nullptr) { const int vertex = shader->viewVertex, pixel = shader->viewPixel; if (vertex != -1) { commands->SetConstantBuffer(vertex, 0, *view->address, 0x140); } if (pixel != -1) { commands->SetConstantBuffer(pixel, 4, *view->address, 0x140); } }
    gfx::detail::GpuAddress address; const void* p = emitter->uniforms[static_cast<u32>(emitter->p30)]; emitter->dynamicMemory->GetGpuAddress(&address, p); SetConstantBuffer(commands, shader->dynamicVertex, shader->dynamicPixel, address, 0xc0);
    { const ConstantMemory* memory = emitter->data->memory; const ptrdiff_t offset = emitter->data->uniformOffset; address = memory->address; address.Offset(offset); } SetConstantBuffer(commands, shader->staticVertex, shader->staticPixel, address, 0x750); return true;
}
struct CurlNoiseTexture { UNKNOWN(0, 0x260); gfx::detail::DescriptorSlot slot; }; CurlNoiseTexture* GetCurlNoiseTexture();        // 0x11996e0
inline void GetAttributeAddress(gfx::detail::GpuAddress* out, const Emitter* e, const void* p) { static_cast<const GpuBuffer*>(e->buffers.heap)->GetGpuAddress(out, p); }
inline void SetStorage(gfx::detail::CommandBuffer* commands, gfx::detail::GpuAddress* address, const Emitter* e, int slot, const void* p, size_t size) { GetAttributeAddress(address, e, p); commands->SetUnorderedAccessBuffer(slot, 5, *address, size); }
inline void SetAttribute(gfx::detail::CommandBuffer* commands, gfx::detail::GpuAddress* address, const Emitter* e, int slot, const void* p, size_t size) { GetAttributeAddress(address, e, p); commands->SetVertexBuffer(slot, *address, sizeof(util::Float4), size); }
// 0x11a00b0 _ZN2nn3vfx6detail17EmitterCalculator17DispatchParticlesEPNS_3gfx6detail13CommandBufferEPNS1_7EmitterEPKNS1_12ComputeSlotsEibPvb
bool EmitterCalculator::DispatchParticles(gfx::detail::CommandBuffer* commands, Emitter* e, const ComputeSlots* s, int frame, bool isEnabled, void* user, bool isFlushed) {
    if (!isEnabled || e->p34 == frame) { return false; }
    commands->SetShader(s->shader, 0x3f); gfx::detail::GpuAddress address; const void* uniforms = e->uniforms[static_cast<u32>(e->p30)]; e->dynamicMemory->GetGpuAddress(&address, uniforms);
    if (s->dynamic != -1) { commands->SetConstantBuffer(s->dynamic, 5, address, 0xc0); }
    { const ConstantMemory* memory = e->data->memory; const ptrdiff_t offset = e->data->uniformOffset; address = memory->address; address.Offset(offset); } if (s->uniform != -1) { commands->SetConstantBuffer(s->uniform, 5, address, 0x750); }
    { const ConstantMemory* memory = e->data->memory; const ptrdiff_t offset = e->data->fieldOffset; address = memory->address; address.Offset(offset); } if (s->field != -1) { commands->SetConstantBuffer(s->field, 5, address, 0x120); }
    const int curlNoise = s->curlNoise; const CurlNoiseTexture* texture = GetCurlNoiseTexture(); if (curlNoise != -1) { commands->SetTextureAndSampler(curlNoise, 5, texture->slot, *reinterpret_cast<const gfx::detail::DescriptorSlot*>(static_cast<const u8*>(sampler0) + 0x28)); }
    const size_t size = e->particleCount * sizeof(util::Float4);
    SetStorage(commands, &address, e, s->attributes[0], e->current->position, size);
    SetStorage(commands, &address, e, s->attributes[1], e->current->movement, size);
    SetStorage(commands, &address, e, s->attributes[2], e->current->oldMovement, size);
    if (s->attributes[3] != -1) { GetAttributeAddress(&address, e, e->current->velocity); commands->SetUnorderedAccessBuffer(s->attributes[3], 5, address, size); }
    if (s->attributes[4] != -1) { GetAttributeAddress(&address, e, e->current->random); commands->SetUnorderedAccessBuffer(s->attributes[4], 5, address, size); }
    if (s->attributes[5] != -1) { const util::Float4* p = e->current->matrix[0]; if (p == nullptr) { p = e->current->random; } GetAttributeAddress(&address, e, p); commands->SetUnorderedAccessBuffer(s->attributes[5], 5, address, size); }
    if (s->attributes[6] != -1) { const util::Float4* p = e->current->matrix[1]; if (p == nullptr) { p = e->current->random; } GetAttributeAddress(&address, e, p); commands->SetUnorderedAccessBuffer(s->attributes[6], 5, address, size); }
    if (s->attributes[7] != -1) { const util::Float4* p = e->current->matrix[2]; if (p == nullptr) { p = e->current->random; } GetAttributeAddress(&address, e, p); commands->SetUnorderedAccessBuffer(s->attributes[7], 5, address, size); }
    commands->InvalidateMemory(0x40); commands->Dispatch(static_cast<int>(ceilf(static_cast<float>(e->particleCount) / 32.0f)), 1, 1); if (isFlushed) { commands->FlushMemory(0x40); }
    e->p34 = frame; e->isCalculated = true; return true;
}
// 0x11a0ad0 _ZN2nn3vfx6detail17EmitterCalculator10DrawSortedEPNS_3gfx6detail13CommandBufferEPNS1_7EmitterEjPKNS1_9PrimitiveEPNS1_4ViewE
bool EmitterCalculator::DrawSorted(gfx::detail::CommandBuffer* commands, Emitter* emitter, u32 kind, const Primitive* primitive, View* view) {
    int count = 0; SortedParticle* list = nullptr; const int type = emitter->data->emitter->p751; system->SortParticles(&list, &count, emitter, type, view->index, emitter->time - emitter->step);
    if (count == 0) { return false; }
    for (int i = 0; i < count; ++i) {
        const int index = list[i].index; const float time = emitter->time - emitter->properties[index].createTime; const float life = emitter->properties[index].life; if (time <= life && emitter->properties[index].p0) { if (primitive != nullptr) { if (life > 0.0f) primitive->Draw(commands, 1, index, emitter->p8); } else { if (life > 0.0f) commands->Draw(4, 4, 0, 1, index); } }
    }
    return true;
}
// 0x11a05d0 _ZN2nn3vfx6detail17EmitterCalculator4DrawEPNS_3gfx6detail13CommandBufferEPNS1_7EmitterEPKNS1_11ShaderSlotsEPvPNS1_4ViewE
bool EmitterCalculator::Draw(gfx::detail::CommandBuffer* commands, Emitter* e, const ShaderSlots* shader, void* user, View* view) {
    commands->SetBlendState(&e->data->blend); commands->SetDepthStencilState(&e->data->depthStencil); commands->SetRasterizerState(&e->data->rasterizer); BindTextures(commands, e, shader, view); BindUniforms(commands, e, shader, view);
    if (!system->SetRenderState(commands, e, view->kind, user, view)) { return false; }
    const size_t size = e->particleCount * sizeof(util::Float4); gfx::detail::GpuAddress address;
    SetAttribute(commands, &address, e, e->data->positionSlot, e->current->position, size);
    SetAttribute(commands, &address, e, e->data->movementSlot, e->current->movement, size);
    if (e->data->oldMovementSlot != -1) { GetAttributeAddress(&address, e, e->current->oldMovement); commands->SetVertexBuffer(e->data->oldMovementSlot, address, 16, size); }
    SetAttribute(commands, &address, e, e->data->randomSlot, e->current->random, size);
    SetAttribute(commands, &address, e, e->data->velocitySlot, e->current->velocity, size);
    if (e->data->p28Slot != -1) { GetAttributeAddress(&address, e, e->current->p28); commands->SetVertexBuffer(e->data->p28Slot, address, 16, size); }
    if (e->data->colorSlot[0] != -1) { GetAttributeAddress(&address, e, e->current->color[0]); commands->SetVertexBuffer(e->data->colorSlot[0], address, 16, size); }
    if (e->data->colorSlot[1] != -1) { GetAttributeAddress(&address, e, e->current->color[1]); commands->SetVertexBuffer(e->data->colorSlot[1], address, 16, size); }
    if (e->data->matrixSlot[0] != -1) { GetAttributeAddress(&address, e, e->current->matrix[0]); commands->SetVertexBuffer(e->data->matrixSlot[0], address, 16, size); }
    if (e->data->matrixSlot[1] != -1) { GetAttributeAddress(&address, e, e->current->matrix[1]); commands->SetVertexBuffer(e->data->matrixSlot[1], address, 16, size); }
    if (e->data->matrixSlot[2] != -1) { GetAttributeAddress(&address, e, e->current->matrix[2]); commands->SetVertexBuffer(e->data->matrixSlot[2], address, 16, size); }
    const Primitive* primitive = static_cast<const Primitive*>(e->data->trimming);
    if (primitive != nullptr) { for (int i = 0; i < primitive->GetBufferCount(); ++i) { primitive->GetAddress(&address, i); commands->SetVertexBuffer(i, address, primitive->GetStride(i), primitive->GetSize(i)); } }
    commands->SetVertexState(reinterpret_cast<const gfx::detail::VertexState*>(&e->data->vertex));
    if (e->resource->p751 != 0) { DrawSorted(commands, e, view->kind, primitive, view); } else if (primitive != nullptr) { primitive->Draw(commands, e->particleCount, e->p8); } else { commands->Draw(4, 4, 0, e->particleCount, 0); }
    return true;
}
} } }
