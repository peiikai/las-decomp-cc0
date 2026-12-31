// nn::g3d: picks the program that fits the options. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Shader.h"
namespace nn { namespace g3d {
// 0x113d700 _ZN2nn3g3d14ShaderSelector18InitializeArgument19CalculateMemorySizeEv
void ShaderSelector::InitializeArgument::CalculateMemorySize() {
    const ShadingModelObj* obj = shadingModel; const ResShadingModel* r = obj->resource; keyBlock.Initialize(); lastKeyBlock.Initialize(); programKeyBlock.Initialize(); keyBlock.size = sizeof(u32) * r->GetDynamicKeyLength(); lastKeyBlock.size = sizeof(u32) * r->GetDynamicKeyLength(); programKeyBlock.size = sizeof(u32) * r->GetDynamicKeyLength(); layout.Initialize(); layout.Append(&keyBlock); layout.Append(&lastKeyBlock); layout.Append(&programKeyBlock);
}
// 0x113d7b0 _ZN2nn3g3d14ShaderSelector10InitializeERKNS1_18InitializeArgumentEPvm
bool ShaderSelector::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    ShadingModelObj* obj = argument.shadingModel; const ResShadingModel* r = obj->resource; shadingModel = obj;
    dynamicKey = static_cast<u32*>(argument.keyBlock.Get(buffer)); lastKey = static_cast<u32*>(argument.lastKeyBlock.Get(buffer)); programKey = static_cast<u32*>(argument.programKeyBlock.Get(buffer)); memory = buffer;
    if (const size_t length = obj->resource->GetDynamicKeyLength()) { r->WriteDefaultDynamicKey(dynamicKey); CopyKey(dynamicKey, dynamicKey + length, lastKey); r->WriteInvalidDynamicKey(programKey); program = nullptr; }
    else { program = r->GetProgram(r->FindProgramIndex(obj->range, dynamicKey)); }
    return true;
}
// 0x113d8e0 _ZN2nn3g3d14ShaderSelector13UpdateProgramEPNS_3gfx6detail6DeviceE
bool ShaderSelector::UpdateProgram(gfx::detail::Device* device) {
    const ResShadingModel* r = shadingModel->resource; const int length = r->GetDynamicKeyLength(); const u32* key = dynamicKey; u32* used = programKey;
    if (!EqualKey(key, key + length, used)) {
        const int index = r->FindProgramIndex(shadingModel->range, key); if (index == -1) { r->WriteInvalidDynamicKey(programKey); program = nullptr; return false; }
        CopyKey(key, key + length, used); program = r->GetProgram(index);
    }
    program->Update(device); return true;
}
} }  // namespace nn::g3d
