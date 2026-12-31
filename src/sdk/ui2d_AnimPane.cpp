// level: O3 no-exceptions
// flags: -g
// nn::ui2d::AnimTransformBasic: the curves of a pane. Names are guesses.
#include <string.h>
#include "sdk/ui2d_Window.h"
namespace nn { namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); } }
#define NN_UNEXPECTED_DEFAULT ::nn::detail::UnexpectedDefaultImpl("", "", 0)
namespace nn { namespace ui2d {
struct CurveKeyHermite; float GetHermiteValue(const CurveKeyHermite* keys, int count, float frame);
struct ResCurve; float GetCurveValue(const ResCurve* curve, float frame, float value);
struct CurveKeyStep { float frame; u16 value; };
inline bool IsNear(float a, float b) { const float d = a - b; return -0.001f < d && d < 0.001f; }
inline const u16& GetStepValue(const CurveKeyStep* keys, u32 count, float frame) {
    if (count == 1 || frame <= keys[0].frame) { return keys[0].value; }
    if (keys[count - 1].frame <= frame) { return keys[count - 1].value; }
    int left = 0, right = count - 1; while (left != right - 1 && left != right) { const int middle = (left + right) / 2; if (frame < keys[middle].frame) { right = middle; } else { left = middle; } }
    const long first = left, second = right; if (IsNear(frame, keys[second].frame)) { return keys[second].value; } return keys[first].value;
}
inline const ResAnimationTarget* GetTarget(const ResAnimationInfo* info, int i) { return reinterpret_cast<const ResAnimationTarget*>(reinterpret_cast<const char*>(info) + info->GetOffsets()[i]); }
inline float GetTransformElement(const Pane* pane, int index) { return reinterpret_cast<const float*>(pane)[index + 12]; }
inline void AnimateTransform(Pane* pane, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); float value;
        if (target->curveType == 3) { value = GetCurveValue(target->GetKeys<ResCurve>(), frame, GetTransformElement(pane, target->target)); } else { value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); }
        pane->SetTransformElement(target->target, value);
    }
}
inline void AnimateVisibility(Pane* pane, const ResAnimationInfo* info, float frame, const u32* offsets) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = reinterpret_cast<const ResAnimationTarget*>(reinterpret_cast<const char*>(info) + offsets[i]); pane->visible = GetStepValue(target->GetKeys<CurveKeyStep>(), target->keyCount, frame) != 0;
    }
}
inline void AnimateVertexColors(Pane* pane, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); float value;
        if (target->curveType == 3) { value = GetCurveValue(target->GetKeys<ResCurve>(), frame, pane->GetVertexColorElement(target->target)); } else { value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); }
        pane->SetVertexColorElement(target->target, static_cast<int>(Limit(value + 0.5f, 0.0f, 255.0f)));
    }
}
inline int NotNegative(int value) { return value < 0 ? 0 : value; }
inline void SetWindowFrame(Window* window, int index, int value) {
    switch (index) { case 0: window->frameSizeTop = NotNegative(value); break; case 1: window->frameSizeBottom = NotNegative(value); break; case 2: window->frameSizeLeft = NotNegative(value); break; case 3: window->frameSizeRight = NotNegative(value); break; }
}
inline void AnimateWindow(Window* pane, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); const float value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame);
        SetWindowFrame(pane, target->target, value);
    }
}
inline void AnimateText(TextBox* pane, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); float value;
        if (target->curveType == 3) { value = GetCurveValue(target->GetKeys<ResCurve>(), frame, pane->GetElement(target->target)); } else { value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); }
        pane->SetElement(target->target, value);
    }
}
inline void SetMaskElement(Pane* pane, int index, float value) { if (float* p = reinterpret_cast<float*>(pane->FindExtension(3))) { (p + 6)[index] = value; } }
inline float GetMaskElement(Pane* pane, int index) { return (reinterpret_cast<const float*>(pane->GetExtensionData(3)) + 6)[index]; }
inline void SetShadowElement(Pane* pane, int index, float value) { if (float* p = reinterpret_cast<float*>(pane->FindExtension(4))) { (p + 8)[index] = value; } }
inline void SetShapeElement(Pane* pane, int index, float value) { if (float* p = reinterpret_cast<float*>(pane->FindExtension(6))) { (p + 7)[index] = value; } }
inline float GetShapeElement(Pane* pane, int index) { const float* p = reinterpret_cast<const float*>(pane->GetExtensionData(6)); return p != nullptr ? (p + 7)[index] : 0.0f; }
inline void AnimateMask(Pane* pane, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); float value;
        if (target->curveType == 3) { value = GetCurveValue(target->GetKeys<ResCurve>(), frame, GetMaskElement(pane, target->target)); } else { value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); }
        SetMaskElement(pane, target->target, value);
    }
}
inline void AnimateShadow(Pane* pane, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); const float value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame);
        SetShadowElement(pane, target->target, value);
    }
}
inline void AnimateShape(Pane* pane, const ResAnimationInfo* info, float frame) {
    for (int i = 0; i < info->count; ++i) {
        const ResAnimationTarget* target = GetTarget(info, i); float value;
        if (target->curveType == 3) { value = GetCurveValue(target->GetKeys<ResCurve>(), frame, GetShapeElement(pane, target->target)); } else { value = GetHermiteValue(target->GetKeys<CurveKeyHermite>(), target->keyCount, frame); }
        SetShapeElement(pane, target->target, value);
    }
}
struct ResMachineEvent { u8 kind; const char* const* names; float frame; };        // 0, 8, 0x10
struct ResMachineEvents { u16 count; u32 offsets[1]; const ResMachineEvent* Get(int i) const { return reinterpret_cast<const ResMachineEvent*>(reinterpret_cast<const char*>(this) + offsets[i]); } };
__attribute__((always_inline)) inline bool HasOwn(Pane* pane) { return strcmp(pane->name, "RootPane") == 0 && StateMachine::Get(pane) != nullptr; }
__attribute__((always_inline)) inline bool HasParts(Pane* pane) { Parts* parts = DynamicCast<Parts>(pane); return parts != nullptr && StateMachine::Get(parts->layout->rootPane) != nullptr; }
__attribute__((always_inline)) inline bool IsMachinePane(Pane* pane) { if (strcmp(pane->name, "RootPane") == 0) { if (StateMachine::Get(pane)) { return true; } } if (Parts* parts = DynamicCast<Parts>(pane)) { if (StateMachine::Get(parts->layout->rootPane)) { return true; } } return false; }
__attribute__((always_inline)) inline StateMachine* FindMachine(Pane* pane) {
    for (; pane != nullptr; pane = pane->parent) {
        if (HasOwn(pane) || HasParts(pane)) { return StateMachine::Get(pane); }
    }
    return nullptr;
}
__attribute__((always_inline)) inline int GetEventKind(u8 kind) { switch (kind) { case 0x10: return 8; case 0x11: return 9; case 0x12: return 10; default: NN_UNEXPECTED_DEFAULT; } }
__attribute__((always_inline)) inline void SendEvents(Pane* pane, const ResAnimationInfo* info, float frame, const u32* offsets) {
    for (int i = 0; i < info->count; ++i) {
        const ResMachineEvents* events = reinterpret_cast<const ResAnimationTarget*>(reinterpret_cast<const char*>(info) + offsets[i])->GetKeys<ResMachineEvents>(); const int count = events->count;
        for (int k = 0; k < count; ++k) {
            const ResMachineEvent* event = events->Get(k); if (!(event->frame <= frame && frame <= event->frame + 0.1f)) { continue; }
            if (event->names[0] == nullptr && event->names[1] == nullptr && event->names[2] == nullptr) { continue; }
            StateMachine* machine = strcmp(event->names[0], "body") == 0 ? FindMachine(pane) : StateMachine::Get(DynamicCast<Parts>(pane)->layout->rootPane);
            if (machine != nullptr) { machine->pool.Send(GetEventKind(event->kind), event->names[0], event->names[1], event->names[2], 0); }
        }
    }
}
// 0x114d950 _ZN2nn4ui2d18AnimTransformBasic18AnimatePaneContentEPNS0_4PaneEPKNS0_19ResAnimationContentE
void AnimTransformBasic::AnimatePaneContent(Pane* pane, const ResAnimationContent* content) {
    const u32* infoOffsets = content->GetInfoOffsets();
    for (int i = 0; i < content->count; ++i) {
        const ResAnimationInfo* info = reinterpret_cast<const ResAnimationInfo*>(reinterpret_cast<const char*>(content) + infoOffsets[i]);
        const u32* offsets = info->GetOffsets(); switch (info->kind) {
        case 'APLF': AnimateTransform(pane, info, frame); break;
        case 'IVLF': AnimateVisibility(pane, info, frame, offsets); break;
        case 'AMSF': SendEvents(pane, info, frame, offsets); break;
        case 'CVLF': AnimateVertexColors(pane, info, frame); break;
        case 'SDLF': AnimateShadow(pane, info, frame); break;
        case 'TMLF': AnimateMask(pane, info, frame); break;
        case 'SPLF': AnimateShape(pane, info, frame); break;
        case 'NWLF': AnimateWindow(static_cast<Window*>(pane), info, frame); break;
        case 'TCLF': AnimateText(static_cast<TextBox*>(pane), info, frame); break;
        }
    }
}
} }  // namespace nn::ui2d
