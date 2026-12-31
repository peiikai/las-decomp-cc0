// nn::g3d: plays the animation of key shapes. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// 0x112e820 _ZN2nn3g3d12ShapeAnimObj18InitializeArgument19CalculateMemorySizeEv
void ShapeAnimObj::InitializeArgument::CalculateMemorySize() {
    const int bindCount = maxVertexShapeAnimCount < maxShapeCount ? maxShapeCount : maxVertexShapeAnimCount, keyCount = maxKeyShapeAnimCount, curveCount = maxCurveCount;
    resultBlock.Initialize(); bindTableBlock.Initialize(); subBindTableBlock.Initialize(); cacheBlock.Initialize();
    resultBlock.size = sizeof(float) * keyCount; bindTableBlock.size = sizeof(u32) * bindCount; subBindTableBlock.size = util::AlignUp(sizeof(s8) * keyCount, 8);
    cacheBlock.size = isContextAvailable && isContextEnabled ? util::AlignUp(sizeof(AnimFrameCache) * curveCount, 8) : 0;
    layout.Initialize(); layout.Append(&resultBlock); layout.Append(&bindTableBlock); layout.Append(&subBindTableBlock); layout.Append(&cacheBlock);
}
// 0x112e920 _ZN2nn3g3d12ShapeAnimObj10InitializeERKNS1_18InitializeArgumentEPvm
bool ShapeAnimObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.maxVertexShapeAnimCount < 0) { return false; }
    if (argument.maxShapeCount < 0) { return false; }
    if (argument.maxCurveCount < 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    const int bindCount = argument.maxVertexShapeAnimCount < argument.maxShapeCount ? argument.maxShapeCount : argument.maxVertexShapeAnimCount, curveCount = argument.maxCurveCount;
    memory = buffer; resource = nullptr; bindTable.Initialize(static_cast<u32*>(argument.bindTableBlock.Get(buffer)), bindCount); context.Initialize(static_cast<AnimFrameCache*>(argument.cacheBlock.Get(buffer)), curveCount);
    result = argument.resultBlock.Get(buffer); maxShapeCount = argument.maxShapeCount; maxKeyShapeAnimCount = argument.maxKeyShapeAnimCount; subBindTable = static_cast<s8*>(argument.subBindTableBlock.Get(buffer)); return true;
}
// 0x112eaa0 _ZN2nn3g3d12ShapeAnimObj11SetResourceEPKNS0_12ResShapeAnimE
void ShapeAnimObj::SetResource(const ResShapeAnim* r) {
    resource = r; vertexShapeAnims = r->vertexShapeAnims; bindTable.ClearBound(); bool isLooped = r->IsLooped(); ResetFrameCtrl(r->GetFrameCount(), isLooped); bindTable.SetAnimCount(r->GetVertexShapeAnimCount()); context.SetCurveCount(r->GetCurveCount());
}
// 0x112eb40 _ZN2nn3g3d12ShapeAnimObj4BindEPKNS0_8ResModelE
BindResult ShapeAnimObj::Bind(const ResModel* model) {
    BindResult result; bindTable.ClearAll(model->GetShapeCount());
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        const ResVertexShapeAnim* anim = &vertexShapeAnims[i]; int shape = ResDic::FindIndex(model->shapeDic, anim->name->GetData());
        if (shape >= 0) { BindResult sub = SubBind(anim, model->GetShape(shape)); if (sub.flags & BindResult::Flag_Success) { bindTable.Bind(i, shape); } result |= sub; } else { result.flags |= BindResult::Flag_Failure; }
    }
    bindTable.SetBound(); context.Reset(); ShapeAnimObj::ClearResult(); return result;
}
// 0x112ede0 _ZN2nn3g3d12ShapeAnimObj7SubBindEPKNS0_18ResVertexShapeAnimEPKNS0_8ResShapeE
BindResult ShapeAnimObj::SubBind(const ResVertexShapeAnim* anim, const ResShape* shape) {
    BindResult result; const ResKeyShapeAnim* key = anim->keyShapeAnims;
    for (int i = 0, begin = anim->beginKeyShapeAnim, count = anim->GetKeyShapeAnimCount(); i < count; ++i, ++key) {
        int index = ResDic::FindIndex(shape->keyShapeDic, key->name->GetData()); subBindTable[begin + i] = static_cast<s8>(index); const bool isBound = index >= 0; result.flags |= isBound ? BindResult::Flag_Success : BindResult::Flag_Failure;
    }
    return result;
}
// 0x112ef90 _ZN2nn3g3d12ShapeAnimObj11ClearResultEv
void ShapeAnimObj::ClearResult() { for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) { const ResVertexShapeAnim* anim = &vertexShapeAnims[i]; int begin = anim->beginKeyShapeAnim; anim->Initialize(&GetResult()[begin]); } }
// 0x112eff0 _ZN2nn3g3d12ShapeAnimObj4BindEPKNS0_8ModelObjE
BindResult ShapeAnimObj::Bind(const ModelObj* model) { return Bind(model->resource); }
// 0x112f020 _ZN2nn3g3d12ShapeAnimObj8BindFastEPKNS0_8ResModelE
void ShapeAnimObj::BindFast(const ResModel* model) {
    bindTable.ClearAll(model->GetShapeCount()); bindTable.BindAll(resource->bindIndices);
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        int target = bindTable.GetTargetIndex(i); if (target == AnimBindTable::NotBound) { continue; }
        const ResVertexShapeAnim* anim = &vertexShapeAnims[i]; BindResult result; const ResKeyShapeAnim* key = anim->keyShapeAnims;
        for (int j = 0, begin = anim->beginKeyShapeAnim, keyCount = anim->GetKeyShapeAnimCount(); j < keyCount; ++j, ++key) { subBindTable[begin + j] = key->subBindIndex; result.flags |= key->subBindIndex < 0 ? BindResult::Flag_Failure : BindResult::Flag_Success; }
        if ((result.flags & (BindResult::Flag_Failure | BindResult::Flag_Success)) == BindResult::Flag_Failure) { bindTable.Unbind(i, target); }
    }
    bindTable.SetBound(); context.Reset(); ShapeAnimObj::ClearResult();
}
// 0x112f220 _ZN2nn3g3d12ShapeAnimObj9CalculateEv
void ShapeAnimObj::Calculate() {
    if (!IsFrameChanged()) { return; }
    float frame = frameCtrl->GetFrame(); int count = bindTable.GetAnimCount(); float* results = GetResult();
    if (context.IsCacheValid()) {
        for (int i = 0; i < count; ++i) { if (!bindTable.IsCalculationEnabled(i)) { continue; } const ResVertexShapeAnim* anim = &vertexShapeAnims[i]; int curve = anim->beginCurve, begin = anim->beginKeyShapeAnim; anim->Evaluate(&results[begin], frame, &subBindTable[begin], &context.caches[curve]); }
    } else {
        for (int i = 0; i < count; ++i) { if (!bindTable.IsCalculationEnabled(i)) { continue; } const ResVertexShapeAnim* anim = &vertexShapeAnims[i]; anim->Evaluate(&results[anim->beginKeyShapeAnim], frame, &subBindTable[anim->beginKeyShapeAnim]); }
    }
    UpdateLastFrame();
}
// 0x112f350 _ZNK2nn3g3d12ShapeAnimObj7ApplyToEPNS0_8ModelObjE
void ShapeAnimObj::ApplyTo(ModelObj* model) const {
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        if (!bindTable.IsApplyEnabled(i)) { continue; }
        int target = bindTable.GetTargetIndex(i); const ResVertexShapeAnim* anim = &vertexShapeAnims[i]; ShapeObj* shape = model->GetShape(target); int begin = anim->beginKeyShapeAnim; int n = anim->GetKeyShapeAnimCount(); const float* values = &GetResult()[begin]; float rest = 1.0f; 
        for (int j = 1; j < n; ++j) { int key = subBindTable[begin + j]; if (key == -1) { continue; } float weight = values[j]; rest -= weight; shape->SetBlendWeight(key, weight); }
        shape->SetBlendWeight(subBindTable[begin], rest);
    }
}
// table 0x1c5dee8 _ZTVN2nn3g3d12ShapeAnimObjE
}  // namespace g3d
}  // namespace nn
