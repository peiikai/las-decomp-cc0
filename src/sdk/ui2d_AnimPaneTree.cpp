// level: O3 no-exceptions
// flags: -g
// nn::ui2d::AnimPaneTree: the animation of one pane, bound to other panes. Member names are guesses.
#include <string.h>
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
struct CurveKeyHermite; float GetHermiteValue(const CurveKeyHermite* keys, int count, float frame);
// 0x114f160 _ZN2nn4ui2d12AnimPaneTreeC2EPNS0_4PaneERKNS0_12AnimResourceE
AnimPaneTree::AnimPaneTree(Pane* pane, const AnimResource& from) : paneContent(nullptr), materialContents{}, linkCount(0), materialCount(0) { Initialize(pane, from); }
inline const ResAnimationContent* FindContent(const ResAnimationBlock* block, int type, const char* name) {
    const u32* offsets = block->GetContentOffsets();
    for (int i = 0; i < block->animContCount; ++i) { const ResAnimationContent* content = block->GetContent(offsets[i]); if (content->type == type && EqualsName(content->name, name, 28)) { return content; } }
    return nullptr;
}
// 0x114f190 _ZN2nn4ui2d12AnimPaneTree10InitializeEPNS0_4PaneERKNS0_12AnimResourceE
void AnimPaneTree::Initialize(Pane* pane, const AnimResource& from) {
    const ResAnimationBlock* block = from.GetResourceBlock(); u16 links = 0; const ResAnimationContent* content = FindContent(block, ResAnimationContent::Type_Pane, pane->name); if (content != nullptr) { ++links; }
    const ResAnimationContent* contents[9]; const u8 count = pane->GetMaterialCount();
    for (int i = 0; i < count; ++i) { contents[i] = FindContent(block, ResAnimationContent::Type_Material, pane->GetMaterial(i)->name); if (contents[i] != nullptr) { ++links; } }
    if (links == 0) { return; }
    resource = from; paneContent = content; materialCount = count; for (int i = 0; i < count; ++i) { materialContents[i] = contents[i]; } linkCount = links;
}
// 0x114f340 _ZNK2nn4ui2d12AnimPaneTree4BindEPNS_3gfx6DeviceEPNS0_6LayoutEPNS0_4PaneEPNS0_16ResourceAccessorE
AnimTransformBasic* AnimPaneTree::Bind(gfx::Device* device, Layout* layout, Pane* pane, ResourceAccessor* accessor) const {
    AnimTransformBasic* animation = layout->CreateAnimTransformBasic(); animation->SetResource(device, accessor, resource.GetResourceBlock(), linkCount);
    if (paneContent != nullptr) { animation->AddBind(pane, paneContent); }
    const u8 own = pane->GetMaterialCount(), count = own < materialCount ? own : materialCount;
    for (int i = 0; i < count; ++i) { if (materialContents[i] != nullptr) { if (!animation->BindMaterialContent(pane->GetMaterial(i), materialContents[i])) { break; } } }
    return animation;
}
template <class T> inline void SetUserData(ResExtUserData* data, int index, T value) { reinterpret_cast<T*>(reinterpret_cast<char*>(data) + data->dataOffset)[index] = value; }
inline void AnimateInfo(ResExtUserData* data, const ResAnimationInfo* info, float time) {
    const u32* offsets = info->GetOffsets();
    for (int k = 0; k < info->count; ++k) {
        const ResAnimationTarget* target = reinterpret_cast<const ResAnimationTarget*>(reinterpret_cast<const char*>(info) + offsets[k]); const CurveKeyHermite* keys = target->GetKeys<CurveKeyHermite>();
        switch (data->type) {
        case 1: { const int value = static_cast<int>(GetHermiteValue(keys, target->keyCount, time)); SetUserData<int>(data, target->index, value); break; }
        case 2: { const float value = GetHermiteValue(keys, target->keyCount, time); SetUserData<float>(data, target->index, value); break; }
        }
    }
}
// 0x114ea60 _ZN2nn4ui2d18AnimTransformBasic15AnimateUserDataEPNS0_14ResExtUserDataEPKNS0_19ResAnimationContentE
void AnimTransformBasic::AnimateUserData(ResExtUserData* data, const ResAnimationContent* content) {
    const u32* infoOffsets = content->GetInfoOffsets();
    for (int i = 0; i < content->count; ++i) { AnimateInfo(data, reinterpret_cast<const ResAnimationInfo*>(reinterpret_cast<const char*>(content) + infoOffsets[i]), frame); }
}
struct ResCurve; float GetCurveValue(const ResCurve* curve, float frame, float value);
inline bool SetVariableValue(VariableSet& variables, const char* name, float value) {
    Variable* variable = variables.FindForWrite(name); ClampValue(&value, variable->minimum, variable->maximum); const float previous = variable->value;
    if (value != previous) {
        variable->value = value; variables.NotifyLayers(variable->name, variable);
        for (auto it = variable->observers.begin(); it != variable->observers.end(); ++it) { variables.NotifyVariable(&*it, previous, value); }
        return true;
    }
    return false;
}
inline void SetMachineVariable(StateMachine* machine, const char* variable, float value) {
    if (!machine->variables.Find(variable)) { return; }
    const float previous = machine->variables.Find(variable)->value; if (!SetVariableValue(machine->variables, variable, value)) { return; }
    const float now = machine->variables.Find(variable)->value; if (machine->listener) { machine->listener->OnChange(machine->name, variable, previous, now); }
}
// 0x114eba0 _ZN2nn4ui2d18AnimTransformBasic20AnimatePaneExtensionEPNS0_4PaneEPKNS0_19ResAnimationContentE
void AnimTransformBasic::AnimatePaneExtension(Pane* pane, const ResAnimationContent* content) {
    const char* name = content->GetTargetName(); if (strnlen(name, 0x20) == 0) { return; }
    StateMachine* machine = StateMachine::Get(DynamicCast<Parts>(pane)->layout->rootPane); const u32* infoOffsets = content->GetInfoOffsets();
    for (int i = 0; i < content->count; ++i) {
        const ResAnimationInfo* info = reinterpret_cast<const ResAnimationInfo*>(reinterpret_cast<const char*>(content) + infoOffsets[i]); const u32* offsets = info->GetOffsets();
        for (int k = 0; k < info->count; ++k) {
            const ResAnimationTarget* target = reinterpret_cast<const ResAnimationTarget*>(reinterpret_cast<const char*>(info) + offsets[k]); const u8 curveType = target->curveType; const void* keys = target->GetKeys<void>(); float value;
            if (curveType == 3) { const float previous = machine->variables.Find(name)->value; value = GetCurveValue(static_cast<const ResCurve*>(keys), frame, previous); } else { value = GetHermiteValue(static_cast<const CurveKeyHermite*>(keys), target->keyCount, frame); }
            SetMachineVariable(machine, name, value);
        }
    }
}
} }  // namespace nn::ui2d
