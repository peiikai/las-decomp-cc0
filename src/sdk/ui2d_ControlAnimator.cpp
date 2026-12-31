// nn::ui2d: the animators the controls use. The class names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
// 0x115d8d0 _ZN2nn4ui2d15ControlAnimatorC2Ev
ControlAnimator::ControlAnimator() : speed(0.0f), playType(0), flags(0) {}
inline void PartAnimator::Notify(int kind) { layout->GetAnimators()->OnAnimatorEvent(kind, this); }
struct RandomState { u32 x, y, z, w; };
extern RandomState g_AnimatorRandom;                                       // 0x1cd85e0, xorshift
inline u32 GetRandom(u32 limit) {
    RandomState& r = g_AnimatorRandom; const u32 t = r.x ^ (r.x << 11); r.x = r.y; r.y = r.z; r.z = r.w; r.w = (r.w ^ (r.w >> 19)) ^ (t ^ (t >> 8));
    return static_cast<u32>((static_cast<u64>(limit) * r.w) >> 32);
}
inline bool ControlAnimator::CanPlay(int type, float value) const { return (-static_cast<float>(GetFrameMax()) <= value && value <= static_cast<float>(GetFrameMax())) || (IsEmpty() && type == PlayOnce); }
// 0x115d920 _ZN2nn4ui2d15ControlAnimator4PlayEif
void ControlAnimator::Play(int type, float value) {
    if (!CanPlay(type, value)) { IsEmpty(); return; }
    speed = value; playType = type; ClearStatus(); if (value >= 0.0f) { frame = 0.0f; } else { frame = static_cast<float>(GetFrameMax()); }
}
// 0x115d9e0 _ZN2nn4ui2d15ControlAnimator8PlayAutoEf
void ControlAnimator::PlayAuto(float value) { Play(IsLooped() ? PlayLoop : PlayOnce, value); }
// 0x115db50 _ZN2nn4ui2d15ControlAnimator8SetFrameEf
void ControlAnimator::SetFrame(float step) {
    ClearStatus(); if (speed == 0.0f) { return; } float next = frame + speed * step;
    if (speed > 0.0f) {
        if (next >= static_cast<float>(GetFrameMax())) {
            switch (playType) {
            case PlayOnce: next = static_cast<float>(GetFrameMax()); speed = 0.0f; flags |= Ended; break;
            case PlayLoop: next -= static_cast<float>(GetFrameMax()); flags |= TurnedAtMax; break;
            case PlayRoundTrip: next = static_cast<float>(GetFrameMax()) + (static_cast<float>(GetFrameMax()) - next); speed = -speed; flags |= TurnedAtMax; break;
            }
        }
    } else if (next <= 0.0f) {
        switch (playType) {
        case PlayOnce: next = 0.0f; speed = 0.0f; flags |= Ended; break;
        case PlayLoop: next += static_cast<float>(GetFrameMax()); flags |= TurnedAtMin; break;
        case PlayRoundTrip: next = -next; speed = -speed; flags |= TurnedAtMin; break;
        }
    }
    frame = next;
}
// 0x115dcd0 _ZN2nn4ui2d13GroupAnimator10InitializeERKNS0_12AnimResourceEPNS0_14GroupContainerEPPNS0_5GroupEb
void GroupAnimator::Initialize(const AnimResource& resource, GroupContainer* groups, Group** memory, bool enable) {
    UnbindOwn(); const int groupCount = resource.GetGroupCount(); count = groupCount; list = memory;
    for (int i = 0; i < count; ++i) { list[i] = groups->FindGroupByName(resource.GetGroupArray()[i].name); BindGroup(list[i]); }
    SetEnabled(enable);
}
// 0x115ec50 _ZN2nn4ui2d12PartAnimator10SetEnabledEb
void PartAnimator::SetEnabled(bool enable) {
    AnimTransformBasic::SetEnabled(enable); if (enable) { if (activeLink.next == &activeLink) { layout->GetAnimators()->AddAnimator(this); } } else { speed = 0.0f; }
}
// 0x115ecc0 _ZN2nn4ui2d12PartAnimator10InitializeERKNS0_12AnimResourceEPNS0_10PartLayoutEPNS0_14GroupContainerEb
void PartAnimator::Initialize(const AnimResource& resource, PartLayout* owner, GroupContainer* groups, bool enable) {
    const u16 groupCount = resource.GetGroupCount(); for (int i = 0; i < groupCount; ++i) { BindGroup(groups->FindGroupByName(resource.GetGroupArray()[i].name)); }
    tag = resource.tag; layout = owner; SetEnabled(enable);
}
// 0x115efe0 _ZN2nn4ui2d15ControlAnimator19PlayFromRandomFrameEif
void ControlAnimator::PlayFromRandomFrame(int type, float value) { frame = static_cast<float>(GetRandom(GetFrameMax() + 1)); PlayFromCurrent(type, value); }
// 0x115f1b0 _ZN2nn4ui2d12PartAnimator19PlayFromRandomFrameEv
void PartAnimator::PlayFromRandomFrame() { frame = static_cast<float>(GetRandom(GetFrameMax() + 1)); ClearStatus(); SetEnabled(true); Notify(2); }
// 0x115f250 _ZN2nn4ui2d12PartAnimator8SetFrameEf
void PartAnimator::SetFrame(float step) {
    ClearStatus(); const float rate = speed; if (rate == 0.0f) { return; } float next = frame + rate * step;
    if (rate > 0.0f) {
        if (next >= static_cast<float>(GetFrameMax())) {
            switch (playType) {
            case PlayOnce: next = static_cast<float>(GetFrameMax()); speed = 0.0f; flags |= Ended; break;
            case PlayLoop: next -= static_cast<float>(GetFrameMax()); flags |= TurnedAtMax; Notify(7); break;
            case PlayRoundTrip: next = static_cast<float>(GetFrameMax()) + (static_cast<float>(GetFrameMax()) - next); speed = -rate; flags |= TurnedAtMax; Notify(7); break;
            }
        }
    } else if (next <= 0.0f) {
        switch (playType) {
        case PlayOnce: next = 0.0f; speed = 0.0f; flags |= Ended; break;
        case PlayLoop: next += static_cast<float>(GetFrameMax()); flags |= TurnedAtMax; Notify(6); break;
        case PlayRoundTrip: next = -next; speed = -rate; flags |= TurnedAtMax; Notify(6); break;
        }
    }
    frame = next;
}
} }
