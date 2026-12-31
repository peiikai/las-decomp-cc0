// nn::g3d: plays the animation of parameters, textures and visibility. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// OPEN 0x1127640 _ZN2nn3g3d15MaterialAnimObj18InitializeArgument19CalculateMemorySizeEv: 11 words, registers
void MaterialAnimObj::InitializeArgument::CalculateMemorySize() {
    const int bindCount = maxMaterialAnimCount < maxMaterialCount ? maxMaterialCount : maxMaterialAnimCount; const int subBindCount = maxSubBindCount; const int curveCount = maxCurveCount; resultBlock.Initialize(); bindTableBlock.Initialize(); subBindTableBlock.Initialize(); cacheBlock.Initialize(); textureBlock.Initialize(); textureSlotBlock.Initialize(); bindTableBlock.size = sizeof(u32) * bindCount; resultBlock.size = sizeof(int) * curveCount; subBindTableBlock.size = util::AlignUp(sizeof(s16) * subBindCount, 4); cacheBlock.size = isContextAvailable && isContextEnabled ? util::AlignUp(sizeof(AnimFrameCache) * curveCount, 8) : 0; textureBlock.size = sizeof(void*) * maxTextureCount; textureSlotBlock.size = sizeof(gfx::detail::DescriptorSlot) * maxTextureCount; 
    layout.Initialize(); layout.Append(&resultBlock); layout.Append(&bindTableBlock); layout.Append(&subBindTableBlock); layout.Append(&cacheBlock); layout.Append(&textureBlock); layout.Append(&textureSlotBlock);
}
// 0x1127780 _ZN2nn3g3d15MaterialAnimObj10InitializeERKNS1_18InitializeArgumentEPvm
bool MaterialAnimObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.maxMaterialAnimCount < 0) { return false; }
    if (argument.maxMaterialCount < 0) { return false; }
    if (argument.maxSubBindCount < 0) { return false; }
    if (argument.maxCurveCount < 0) { return false; }
    if (argument.maxTextureCount < 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    const int bindCount = argument.maxMaterialAnimCount < argument.maxMaterialCount ? argument.maxMaterialCount : argument.maxMaterialAnimCount, curveCount = argument.maxCurveCount;
    memory = buffer; resource = nullptr; bindTable.Initialize(static_cast<u32*>(argument.bindTableBlock.Get(buffer)), bindCount); context.Initialize(static_cast<AnimFrameCache*>(argument.cacheBlock.Get(buffer)), curveCount);
    result = argument.resultBlock.Get(buffer); maxMaterialCount = argument.maxMaterialCount; maxSubBindCount = argument.maxSubBindCount; maxTextureCount = argument.maxTextureCount; maxCurveCount = argument.maxCurveCount;
    subBindTable = static_cast<s16*>(argument.subBindTableBlock.Get(buffer)); textures = static_cast<const gfx::detail::TextureView**>(argument.textureBlock.Get(buffer)); textureSlots = static_cast<gfx::detail::DescriptorSlot*>(argument.textureSlotBlock.Get(buffer)); return true;
}
// 0x1127970 _ZN2nn3g3d15MaterialAnimObj11SetResourceEPKNS0_15ResMaterialAnimE
void MaterialAnimObj::SetResource(const ResMaterialAnim* r) {
    resource = r; perMaterialAnims = r->perMaterialAnims; bindTable.ClearBound(); bool isLooped = r->IsLooped(); ResetFrameCtrl(r->GetFrameCount(), isLooped); bindTable.SetAnimCount(r->GetPerMaterialAnimCount()); context.SetCurveCount(r->GetCurveCount());
    for (int i = 0, count = resource->GetTextureCount(); i < count; ++i) { textures[i] = resource->textures[i]; gfx::detail::DescriptorSlot slot = resource->textureSlots[i]; textureSlots[i] = slot; }
}
// 0x1127a80 _ZN2nn3g3d15MaterialAnimObj4BindEPKNS0_8ResModelE
BindResult MaterialAnimObj::Bind(const ResModel* model) {
    BindResult result; bindTable.ClearAll(model->GetMaterialCount()); int beginBind = 0;
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        const ResPerMaterialAnim* anim = &perMaterialAnims[i]; int material = ResDic::FindIndex(model->materialDic, anim->name->GetData());
        if (material < 0) { result.flags |= BindResult::Flag_Failure; continue; }
        if (anim->HasVisibilityAnim()) { result.flags |= BindResult::Flag_Success; }
        BindResult sub = SubBind(anim, model->GetMaterial(material), beginBind); beginBind += anim->GetShaderParamAnimCount() + anim->GetTexturePatternAnimCount();
        if (sub.flags & BindResult::Flag_Success || anim->HasVisibilityAnim()) { bindTable.Bind(i, material); }
        result |= sub;
    }
    bindTable.SetBound(); context.Reset(); return result;
}
// 0x1127d30 _ZN2nn3g3d15MaterialAnimObj7SubBindEPKNS0_18ResPerMaterialAnimEPKNS0_11ResMaterialEi
BindResult MaterialAnimObj::SubBind(const ResPerMaterialAnim* anim, const ResMaterial* material, int beginBind) {
    BindResult result; const ResShaderParamAnim* param = anim->shaderParamAnims;
    for (int i = 0, count = anim->GetShaderParamAnimCount(); i < count; ++i, ++param) {
        int index = ResDic::FindIndex(material->shaderParamDic, param->name->GetData()); subBindTable[beginBind + i] = static_cast<s16>(index); const bool isBound = index >= 0; result.flags |= isBound ? BindResult::Flag_Success : BindResult::Flag_Failure;
    }
    beginBind += anim->GetShaderParamAnimCount(); const ResTexturePatternAnim* pattern = anim->texturePatternAnims;
    for (int i = 0, count = anim->GetTexturePatternAnimCount(); i < count; ++i, ++pattern) {
        int index = ResDic::FindIndex(material->samplerDic, pattern->name->GetData()); subBindTable[beginBind + i] = static_cast<s16>(index); const bool isBound = index >= 0; result.flags |= isBound ? BindResult::Flag_Success : BindResult::Flag_Failure;
    }
    return result;
}
// 0x1128050 _ZN2nn3g3d15MaterialAnimObj4BindEPKNS0_8ModelObjE
BindResult MaterialAnimObj::Bind(const ModelObj* model) { return Bind(model->resource); }
// OPEN 0x1128080 _ZN2nn3g3d15MaterialAnimObj8BindFastEPKNS0_8ResModelE: 13 words, the place of one sum
void MaterialAnimObj::BindFast(const ResModel* model) {
    bindTable.ClearAll(model->GetMaterialCount()); bindTable.BindAll(resource->bindIndices); int beginBind = 0;
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        int target = bindTable.GetTargetIndex(i); if (target == AnimBindTable::NotBound) { continue; }
        const ResPerMaterialAnim* anim = &perMaterialAnims[i]; BindResult result; const ResShaderParamAnim* param = anim->shaderParamAnims;
        for (int j = 0, begin = beginBind, n = anim->GetShaderParamAnimCount(); j < n; ++j, ++param) { subBindTable[begin + j] = param->paramIndex; result.flags |= param->paramIndex == BindIndex_NotBound ? BindResult::Flag_Failure : BindResult::Flag_Success; }
        const ResTexturePatternAnim* pattern = anim->texturePatternAnims; int offset = anim->GetShaderParamAnimCount(); 
        for (int j = 0, n = anim->GetTexturePatternAnimCount(); j < n; ++j, ++pattern) { subBindTable[beginBind + offset + j] = pattern->paramIndex; result.flags |= pattern->paramIndex == BindIndex_NotBound ? BindResult::Flag_Failure : BindResult::Flag_Success; }
        beginBind += anim->GetShaderParamAnimCount(); beginBind += anim->GetTexturePatternAnimCount();
        if ((result.flags & (BindResult::Flag_Failure | BindResult::Flag_Success)) == BindResult::Flag_Failure) { bindTable.Unbind(i, target); }
    }
    bindTable.SetBound(); context.Reset();
}
// 0x1128330 _ZN2nn3g3d15MaterialAnimObj9CalculateEv
void MaterialAnimObj::Calculate() {
    if (!IsFrameChanged()) { return; }
    float frame = frameCtrl->GetFrame(); int count = bindTable.GetAnimCount();
    if (context.IsCacheValid()) {
        for (int i = 0, beginBind = 0; i < count; ++i) {
            if (!bindTable.IsCalculationEnabled(i)) { continue; }
            const ResPerMaterialAnim* anim = &perMaterialAnims[i];
            if (anim->beginShaderParamCurve != InvalidIndex) { anim->EvalShaderParamAnim<true>(&GetResult()[anim->beginShaderParamCurve], frame, &subBindTable[beginBind], &context.caches[anim->beginShaderParamCurve]); }
            beginBind += anim->GetShaderParamAnimCount();
            if (anim->beginTexturePatternCurve != InvalidIndex) { anim->EvalTexturePatternAnim<true>(&GetResult()[anim->beginTexturePatternCurve], frame, &subBindTable[beginBind], &context.caches[anim->beginTexturePatternCurve]); }
            beginBind += anim->GetTexturePatternAnimCount();
            if (static_cast<s16>(anim->visibilityCurveIndex) != BindIndex_NotBound) { int curve = anim->beginVisibilityCurve; anim->EvalVisibilityAnim<true>(&GetResult()[curve], frame, &context.caches[curve]); }
        }
    } else {
        for (int i = 0, beginBind = 0; i < count; ++i) {
            if (!bindTable.IsCalculationEnabled(i)) { continue; }
            const ResPerMaterialAnim* anim = &perMaterialAnims[i];
            if (anim->beginShaderParamCurve != InvalidIndex) { anim->EvalShaderParamAnim<false>(&GetResult()[anim->beginShaderParamCurve], frame, &subBindTable[beginBind], nullptr); }
            beginBind += anim->GetShaderParamAnimCount();
            if (anim->beginTexturePatternCurve != InvalidIndex) { anim->EvalTexturePatternAnim<false>(&GetResult()[anim->beginTexturePatternCurve], frame, &subBindTable[beginBind], nullptr); }
            beginBind += anim->GetTexturePatternAnimCount();
            if (static_cast<s16>(anim->visibilityCurveIndex) != BindIndex_NotBound) { int curve = anim->beginVisibilityCurve; anim->EvalVisibilityAnim<false>(&GetResult()[curve], frame, nullptr); }
        }
    }
    UpdateLastFrame();
}
// 0x1128570 _ZNK2nn3g3d15MaterialAnimObj7ApplyToEPNS0_8ModelObjE
void MaterialAnimObj::ApplyTo(ModelObj* model) const {
    int beginBind = 0;
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        if (!bindTable.IsApplyEnabled(i)) { continue; }
        int material = bindTable.GetTargetIndex(i); MaterialObj* m = model->GetMaterial(material); const ResPerMaterialAnim* anim = &perMaterialAnims[i]; SubApply(m, anim, beginBind); beginBind += anim->GetShaderParamAnimCount() + anim->GetTexturePatternAnimCount();
        const int* value; if (static_cast<s16>(anim->visibilityCurveIndex) != BindIndex_NotBound) { int curve = anim->beginVisibilityCurve; value = &GetResult()[curve]; } else { if (anim->visibilityConstantIndex == InvalidIndex) { continue; } value = &anim->constants[anim->visibilityConstantIndex].value; }
        model->SetMaterialVisible(material, *value != 0);
    }
}
// OPEN 0x11286b0 _ZNK2nn3g3d15MaterialAnimObj8SubApplyEPNS0_11MaterialObjEPKNS0_18ResPerMaterialAnimEi: 21 words, registers and one split shift
void MaterialAnimObj::SubApply(MaterialObj* material, const ResPerMaterialAnim* anim, int beginBind) const {
    const int* result = GetResult(); const int paramCount = anim->GetShaderParamAnimCount(); const ResShaderParamAnim* param = anim->shaderParamAnims; const int* values = &result[anim->beginShaderParamCurve]; 
    for (int i = 0; i < paramCount; ++i, ++param, ++beginBind) {
        int index = static_cast<u16>(subBindTable[beginBind]); if (index == InvalidIndex) { continue; }
        u8* target = static_cast<u8*>(material->EditShaderParam(index));
        for (u32 k = param->beginCurve, end = param->beginCurve + param->floatCurveCount + param->intCurveCount; k < end; ++k) { const ResAnimCurve* curve = anim->GetCurve(k); *reinterpret_cast<int*>(target + curve->targetOffset) = values[k]; }
        for (u32 k = param->beginConstant, end = param->beginConstant + param->constantCount; k < end; ++k) { const ResAnimConstant& c = anim->constants[k]; *reinterpret_cast<int*>(target + c.targetOffset) = c.value; }
    }
    const int patternCount = anim->GetTexturePatternAnimCount(); const int* patternValues = &GetResult()[anim->beginTexturePatternCurve]; const ResTexturePatternAnim* pattern = anim->texturePatternAnims; int curve = 0;
    for (int i = 0; i < patternCount; ++i, ++beginBind, ++pattern) {
        int index = static_cast<u16>(subBindTable[beginBind]); if (index == InvalidIndex) { continue; }
        if (static_cast<s16>(pattern->curveIndex) != BindIndex_NotBound) {
                int texture = patternValues[curve]; texture = texture < 0 ? 0 : texture < resource->GetTextureCount() ? texture : resource->GetTextureCount() - 1; material->SetTexture(index, textures[texture], textureSlots[texture]); ++curve;
            } else { int constant = pattern->constantIndex; int texture = anim->constants[constant].value; material->SetTexture(index, textures[texture], textureSlots[texture]); }
    }
}
// table 0x1c5dc10 _ZTVN2nn3g3d15MaterialAnimObjE
}  // namespace g3d
}  // namespace nn
