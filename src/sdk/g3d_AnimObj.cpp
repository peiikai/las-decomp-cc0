// nn::g3d: what all animation objects share. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// 0x11273a0 _ZN2nn3g3d13AnimFrameCtrl11PlayOneTimeEfffPv
float AnimFrameCtrl::PlayOneTime(float frame, float start, float end, void*) { return frame >= end ? end : frame < start ? start : frame; }
// 0x11273c0 _ZN2nn3g3d13AnimFrameCtrl8PlayLoopEfffPv
float AnimFrameCtrl::PlayLoop(float frame, float start, float end, void*) {
    float over, base, sign;
    if (frame >= end) { over = frame - end; base = start; sign = 1.0f; } else if (frame < start) { over = start - frame; base = end; sign = -1.0f; } else { return frame; }
    float length = end - start; if (length == 0.0f) { return start; }
    return base + sign * (over - length * int(over / length));
}
// 0x1127440 _ZN2nn3g3d13AnimBindTable10InitializeEPji
void AnimBindTable::Initialize(u32* t, int count) { table = t; flag = 0; maxCount = static_cast<u16>(count); animCount = 0; targetCount = 0; }
// 0x1127460 _ZN2nn3g3d13AnimBindTable8ClearAllEi
void AnimBindTable::ClearAll(int count) { targetCount = static_cast<u16>(count); for (int i = 0, n = targetCount > animCount ? targetCount : animCount; i < n; ++i) { table[i] = 0xffffffff; } }
// 0x1127510 _ZN2nn3g3d13AnimBindTable7BindAllEPKt
void AnimBindTable::BindAll(const u16* bindIndices) { for (int i = 0; i < animCount; ++i) { int target = bindIndices[i]; if (target < NotBound) { Bind(i, target); } } }
// 0x11275a0 _ZN2nn3g3d11AnimContext10InitializeEPNS0_14AnimFrameCacheEi
void AnimContext::Initialize(AnimFrameCache* c, int count) { caches = c; maxCurveCount = c != nullptr ? count : 0; curveCount = 0; }
// 0x11275c0 _ZN2nn3g3d7AnimObj14ResetFrameCtrlEib
void AnimObj::ResetFrameCtrl(int frameCount, bool isLooped) { defaultFrameCtrl.Initialize(0.0f, static_cast<float>(frameCount), isLooped ? AnimFrameCtrl::PlayLoop : AnimFrameCtrl::PlayOneTime); }
// 0x1127600 _ZN2nn3g3d12ModelAnimObj11SetBindFlagEiNS1_8BindFlagE
void ModelAnimObj::SetBindFlag(int targetIndex, BindFlag flag) {
    int anim = bindTable.GetAnimIndex(targetIndex); if (anim == AnimBindTable::NotBound) { return; }
    bindTable.table[anim] &= ~AnimBindTable::FlagMask; bindTable.table[anim] |= flag << AnimBindTable::FlagShift;
}
}  // namespace g3d
}  // namespace nn
