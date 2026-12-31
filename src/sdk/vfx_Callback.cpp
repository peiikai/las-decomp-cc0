// nn::vfx: calls the functions of the game that belong to an emitter, and does the usual thing where there is none. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
// 0x1187490 _ZNK2nn3vfx6detail7DrawArg9GetShaderEv
const ShaderSlots* DrawArg::GetShader() const { return shaderKind == 3 ? nullptr : emitter->data->shaders[shaderKind]; }
inline void SetUniforms(gfx::detail::CommandBuffer* commands, const EmitterResource* data, const ShaderSlots* shader, const ptrdiff_t& offset, const size_t& size) {
    const int vertex = shader->vertexUniform, pixel = shader->pixelUniform; gfx::detail::GpuAddress address; address = data->memory->address; address.Offset(offset);
    if (vertex != -1) { commands->SetConstantBuffer(vertex, 0, address, size); }
    if (pixel != -1) { commands->SetConstantBuffer(pixel, 4, address, size); }
}
// 0x11874e0 _ZN2nn3vfx6detail21SetCustomShaderStatesEPNS1_7DrawArgE
bool SetCustomShaderStates(DrawArg* arg) {
    gfx::detail::CommandBuffer* commands = arg->commands; const ShaderSlots* shader = arg->GetShader(); const EmitterResource* data = arg->emitter->data;
    if (data->customShaderData == nullptr) { return false; }
    SetUniforms(commands, data, shader, data->customShaderOffset, data->customShaderSize); return true;
}
// 0x11875b0 _ZN2nn3vfx6detail15SetRenderStatesEPNS1_7DrawArgE
bool SetRenderStates(DrawArg* arg) {
    const CallbackSet *plugin = arg->emitter->plugin, *action = arg->emitter->customAction, *shader = arg->emitter->customShader;
    if (action != nullptr && action->setRenderState != nullptr) { if (!action->setRenderState(arg)) { return false; } }
    if (shader != nullptr && shader->setRenderState != nullptr) { if (!shader->setRenderState(arg)) { return false; } }
    else { const EmitterResource* data = arg->emitter->data; if (data->customShaderData != nullptr) { SetUniforms(arg->commands, data, data->shaders[arg->shaderKind], data->customShaderOffset, data->customShaderSize); } }
    if (plugin != nullptr && plugin->setRenderState == nullptr) {
        gfx::detail::CommandBuffer* commands = arg->commands; const EmitterResource* data = arg->emitter->data; const ShaderSlots* s = arg->GetShader();
        if (data->pluginData != nullptr) { SetUniforms(commands, data, s, data->pluginOffset, 0x80ul); }
    }
    return true;
}
// 0x1187760 _ZN2nn3vfx6detail17InitializeEmitterEPPNS1_7EmitterE
bool InitializeEmitter(Emitter** arg) {
    const CallbackSet *plugin = (*arg)->plugin, *action = (*arg)->customAction, *shader = (*arg)->customShader; bool r0 = true, r1 = true, r2 = true;
    if (plugin != nullptr && plugin->initialize != nullptr) { r0 = plugin->initialize(arg); }
    if (action != nullptr && action->initialize != nullptr) { r1 = action->initialize(arg); }
    if (shader != nullptr && shader->initialize != nullptr) { r2 = shader->initialize(arg); }
    return r0 && r1 && r2;
}
// 0x1187810 _ZN2nn3vfx6detail18RemoveAllParticlesEPNS1_7EmitterE
void RemoveAllParticles(Emitter* emitter) {
    const CallbackSet *plugin = emitter->plugin, *action = emitter->customAction, *shader = emitter->customShader;
    const ParticleRemoveCallback a = plugin != nullptr ? plugin->removeParticle : nullptr, b = action != nullptr ? action->removeParticle : nullptr, c = shader != nullptr ? shader->removeParticle : nullptr;
    if (a == nullptr && b == nullptr && c == nullptr) { return; }
    for (int i = 0; i < emitter->particleCount; ++i) {
        const ParticleProperty& p = emitter->properties[i]; ParticleRemoveArg arg(emitter, emitter->time - p.createTime, p.life, i); arg.emitterData = p.emitterData; arg.emitterSetData = p.emitterSetData;
        if (a != nullptr) { a(&arg); } if (b != nullptr) { b(&arg); } if (c != nullptr) { c(&arg); }
        emitter->properties[i].emitterSetData = nullptr; emitter->properties[i].emitterData = nullptr;
    }
}
} } }
