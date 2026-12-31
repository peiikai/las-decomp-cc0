// nn::g3d: plays the animation of a camera. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// 0x112e0b0 _ZN2nn3g3d13CameraAnimObj18InitializeArgument19CalculateMemorySizeEv
void CameraAnimObj::InitializeArgument::CalculateMemorySize() {
    const int curveCount = maxCurveCount;
    resultBlock.Initialize(); cacheBlock.Initialize(); resultBlock.size = sizeof(CameraAnimResult);
    cacheBlock.size = isContextAvailable && isContextEnabled ? util::AlignUp(sizeof(AnimFrameCache) * curveCount, 8) : 0;
    layout.Initialize(); layout.Append(&resultBlock); layout.Append(&cacheBlock);
}
// 0x112e130 _ZN2nn3g3d13CameraAnimObj10InitializeERKNS1_18InitializeArgumentEPvm
bool CameraAnimObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.maxCurveCount < 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    const int curveCount = argument.maxCurveCount; memory = buffer; resource = nullptr; context.Initialize(static_cast<AnimFrameCache*>(argument.cacheBlock.Get(buffer)), curveCount); result = argument.resultBlock.Get(buffer); return true;
}
// 0x112e210 _ZN2nn3g3d13CameraAnimObj11SetResourceEPKNS0_13ResCameraAnimE
void CameraAnimObj::SetResource(const ResCameraAnim* r) { resource = r; bool isLooped = r->IsLooped(); ResetFrameCtrl(r->GetFrameCount(), isLooped); context.SetCurveCount(r->GetCurveCount()); CameraAnimObj::ClearResult(); }
// 0x112e2a0 _ZN2nn3g3d13CameraAnimObj11ClearResultEv
void CameraAnimObj::ClearResult() { resource->Initialize(GetResult()); }
// 0x112e2b0 _ZN2nn3g3d13CameraAnimObj9CalculateEv
void CameraAnimObj::Calculate() {
    const AnimFrameCtrl* ctrl = frameCtrl; float last = context.lastFrame, frame = ctrl->GetFrame(); if (last != frame) {    if (context.IsCacheValid()) { resource->Evaluate(GetResult(), frame, context.caches); } else { resource->Evaluate(GetResult(), frame); }
    UpdateLastFrame(); }
}
// table 0x1c5de70 _ZTVN2nn3g3d13CameraAnimObjE
}  // namespace g3d
}  // namespace nn
