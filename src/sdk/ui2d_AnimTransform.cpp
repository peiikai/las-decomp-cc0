// nn::ui2d::AnimTransformBasic: binds the contents of an animation to panes, materials and user data.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
namespace {
class AnimationTexture : public TextureInfo { public: virtual void V8(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual bool IsValid() const; };   // the view of a TextureInfo that is needed here
inline AnimationTexture* AsTexture(void* p) { return static_cast<AnimationTexture*>(p); }
struct TextureAccessor { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48(); virtual void V50(); virtual void V58(); virtual void V60(); virtual void V68(); virtual void* AcquireTexture(gfx::Device* device, const char* name); };
const int MaterialNameSize = 28;
const int PaneNameSize = 24;
}
// 0x114c980 _ZN2nn4ui2d18AnimTransformBasicC2Ev
AnimTransformBasic::AnimTransformBasic() : resource(nullptr), frame(0.0f), enabled(true), textures(nullptr), binds(nullptr), bindCount(0), bindCapacity(0) {}

// 0x114c9b0 _ZN2nn4ui2d18AnimTransformBasicD2Ev
// 0x114ca00 _ZN2nn4ui2d18AnimTransformBasicD0Ev
AnimTransformBasic::~AnimTransformBasic() {
    if (binds) Layout::FreeMemory(binds);
    if (textures) Layout::FreeMemory(textures);
}

// 0x114ca60 _ZN2nn4ui2d18AnimTransformBasic13ClearResourceEv
void AnimTransformBasic::ClearResource() {
    resource = nullptr;
    if (binds) Layout::FreeMemory(binds);
    binds = nullptr;
    if (textures) Layout::FreeMemory(textures);
    textures = nullptr;
}

// 0x114caa0 _ZN2nn4ui2d18AnimTransformBasic11SetResourceEPNS_3gfx6DeviceEPNS0_16ResourceAccessorEPKNS0_17ResAnimationBlockEt
void AnimTransformBasic::SetResource(gfx::Device* device, ResourceAccessor* accessor, const ResAnimationBlock* block, u16 count) {
    resource = block;
    textures = nullptr;
    if (block->fileCount > 0) {
        textures = Layout::NewArray<void*>(block->fileCount);
        if (textures) {
            const u32* offsets = block->GetFileOffsets();
            for (int i = 0; i < block->fileCount; ++i) textures[i] = reinterpret_cast<TextureAccessor*>(accessor)->AcquireTexture(device, reinterpret_cast<const char*>(offsets) + offsets[i]);
        }
    }
    binds = Layout::NewArray<BindInfo>(count);
    if (binds) bindCapacity = count;
}

// 0x114cbb0 _ZN2nn4ui2d18AnimTransformBasic8BindPaneEPNS0_4PaneEb
void AnimTransformBasic::BindPane(Pane* pane, bool recursive) {
    const ResAnimationBlock* block = resource;
    const u32* offsets = block->GetContentOffsets();
    for (int i = 0; i < block->animContCount; ++i) {
        const ResAnimationContent* content = block->GetContent(offsets[i]);
        switch (content->type) {
        case ResAnimationContent::Type_Pane:
        case ResAnimationContent::Type_3:
        case ResAnimationContent::Type_4:
            if (Pane* target = pane->FindPaneByName(content->name, recursive)) AddBind(target, content);
            break;
        case ResAnimationContent::Type_Material:
            if (Material* target = pane->FindMaterialByName(content->name, recursive)) BindMaterialContent(target, content);
            break;
        case ResAnimationContent::Type_UserData:
            if (Pane* target = pane->FindPaneByName(content->name, recursive))
                if (const ResExtUserData* data = target->FindExtUserDataByName(content->GetTargetName())) AddBind(data, content);
            break;
        }
    }
}

// 0x114cd30 _ZN2nn4ui2d18AnimTransformBasic19BindMaterialContentEPNS0_8MaterialEPKNS0_19ResAnimationContentE
bool AnimTransformBasic::BindMaterialContent(Material* material, const ResAnimationContent* content) {
    if (bindCount >= bindCapacity) return false;
    bool isEnabled = true;
    if (content) {
        const u32* infoOffsets = content->GetInfoOffsets();
        for (int i = 0; i < content->count; ++i) {
            const ResAnimationInfo* info = reinterpret_cast<const ResAnimationInfo*>(reinterpret_cast<const char*>(content) + infoOffsets[i]);
            const u32* offsets = info->GetOffsets();
            for (int k = 0; k < info->count; ++k) {
                const ResAnimationTarget* target = reinterpret_cast<const ResAnimationTarget*>(reinterpret_cast<const char*>(info) + offsets[k]);
                switch (info->kind) {
                case 0x434d4c46:                                           // "FLMC", colors
                    if (target->target >= 0x38) isEnabled = false;
                    if (target->curveType != 2) isEnabled = false;
                    break;
                case 0x53544c46:                                           // "FLTS", texture matrices
                    if (target->index >= 3) isEnabled = false;
                    if (target->index >= material->texMatrixCount) isEnabled = false;
                    if (target->target >= 5) isEnabled = false;
                    if (target->curveType != 2) isEnabled = false;
                    break;
                case 0x50544c46:                                           // "FLTP", texture patterns
                    if (textures == nullptr) isEnabled = false;
                    if (material->texMapCount <= target->index) isEnabled = false;
                    if (target->curveType != 1) isEnabled = false;
                    if (target->target != 0) isEnabled = false;
                    for (int n = 0; n < resource->fileCount; ++n) if (!AsTexture(textures[n])->IsValid()) { isEnabled = false; break; }
                    break;
                case 0x4d494c46:                                           // "FLIM", indirect textures
                    if (!material->hasIndirect) isEnabled = false;
                    if (target->target >= 3) isEnabled = false;
                    if (target->curveType != 2) isEnabled = false;
                    break;
                case 0x43414c46:                                           // "FLAC", the alpha test
                    if (!material->hasAlphaTest) isEnabled = false;
                    if (target->target != 0) isEnabled = false;
                    if (target->curveType != 2) isEnabled = false;
                    break;
                case 0x53464c46:                                           // "FLFS", shadow of a font
                    if (!material->hasFontShadow) isEnabled = false;
                    if (target->target >= 7) isEnabled = false;
                    if (target->curveType != 2) isEnabled = false;
                    break;
                case 0x41475646:                                           // "FVGA"
                    if (target->index >= 3) isEnabled = false;
                    if (target->index >= material->projectionCount) isEnabled = false;
                    if (target->target != 0) isEnabled = false;
                    if (target->curveType != 2) isEnabled = false;
                    break;
                }
            }
        }
    }
    if (isEnabled) { BindInfo* bind = &binds[bindCount]; ++bindCount; bind->target = material; bind->content = content; }
    return true;
}

// 0x114d090 _ZN2nn4ui2d18AnimTransformBasic9BindGroupEPNS0_5GroupE
void AnimTransformBasic::BindGroup(Group* group) {
    const ResAnimationBlock* block = resource;
    const u32* offsets = block->GetContentOffsets();
    for (int i = 0; i < block->animContCount; ++i) {
        const ResAnimationContent* content = block->GetContent(offsets[i]);
        switch (content->type) {
        case ResAnimationContent::Type_Pane:
        case ResAnimationContent::Type_3:
        case ResAnimationContent::Type_4:
            for (PaneLink& link : group->GetPaneList()) if (EqualsName(content->name, link.target->name, PaneNameSize)) { AddBind(link.target, content); break; }
            break;
        case ResAnimationContent::Type_Material:
            for (PaneLink& link : group->GetPaneList()) if (Material* material = link.target->FindMaterialByName(content->name, false)) { BindMaterialContent(material, content); break; }
            break;
        case ResAnimationContent::Type_UserData:
            for (PaneLink& link : group->GetPaneList()) if (EqualsName(content->name, link.target->name, PaneNameSize)) {
                if (const ResExtUserData* data = link.target->FindExtUserDataByName(content->GetTargetName())) AddBind(data, content);
                break;
            }
            break;
        }
    }
}

// 0x114d270 _ZN2nn4ui2d18AnimTransformBasic12BindMaterialEPNS0_8MaterialE
void AnimTransformBasic::BindMaterial(Material* material) {
    const ResAnimationBlock* block = resource;
    const u32* offsets = block->GetContentOffsets();
    for (int i = 0; i < block->animContCount; ++i) {
        const ResAnimationContent* content = block->GetContent(offsets[i]);
        if (content->type == ResAnimationContent::Type_Material && EqualsName(material->name, content->name, MaterialNameSize) && !BindMaterialContent(material, content)) return;
    }
}

// 0x114d320 _ZN2nn4ui2d18AnimTransformBasic10BindPaneAsEPNS0_4PaneES3_
void AnimTransformBasic::BindPaneAs(Pane* pane, Pane* source) {
    const ResAnimationBlock* block = resource;
    const u32* offsets = block->GetContentOffsets();
    for (int i = 0; i < block->animContCount; ++i) {
        const ResAnimationContent* content = block->GetContent(offsets[i]);
        switch (content->type) {
        case ResAnimationContent::Type_Pane:
            if (EqualsName(source->name, content->name, PaneNameSize) && !AddBind(pane, content)) return;
            break;
        case ResAnimationContent::Type_Material:
            for (int k = 0, count = source->GetMaterialCount(); k < count; ++k) {
                Material* material = source->GetMaterial(k);
                if (!material || !EqualsName(material->name, content->name, MaterialNameSize)) continue;
                Material* target = pane->GetMaterial(k);
                if (target && !BindMaterialContent(target, content)) return;
            }
            break;
        case ResAnimationContent::Type_UserData:
            if (EqualsName(source->name, content->name, PaneNameSize) && pane)
                if (const ResExtUserData* data = pane->FindExtUserDataByName(content->GetTargetName())) if (!AddBind(data, content)) return;
            break;
        }
    }
}

// 0x114d520 _ZN2nn4ui2d18AnimTransformBasic10UnbindPaneEPNS0_4PaneE
void AnimTransformBasic::UnbindPane(Pane* pane) {
    for (int i = 0, count = bindCount; i < count; ++i) {
        const BindInfo* bind = &binds[i];
        if (bind->target == pane) { RemoveBind(i); break; }
        for (u32 k = 0, dataCount = pane->GetExtUserDataCount(); k < dataCount; ++k) if (&pane->GetExtUserDataArray()[k] == bind->target) { RemoveBind(i); break; }
    }
    for (int i = 0, count = pane->GetMaterialCount(); i < count; ++i) if (Material* material = pane->GetMaterial(i)) UnbindMaterial(material);
}

// 0x114d700 _ZN2nn4ui2d18AnimTransformBasic14UnbindMaterialEPNS0_8MaterialE
void AnimTransformBasic::UnbindMaterial(Material* material) {
    for (int i = 0, count = bindCount; i < count; ++i) if (binds[i].target == material) { RemoveBind(i); break; }
}

// 0x114d770 _ZN2nn4ui2d18AnimTransformBasic7AnimateEv
void AnimTransformBasic::Animate() {
    if (!enabled) return;
    for (int i = 0, count = bindCount; i < count; ++i) {
        const BindInfo* bind = &binds[i];
        switch (bind->content->type) {
        case ResAnimationContent::Type_Pane:
        case ResAnimationContent::Type_3: AnimatePaneContent(static_cast<Pane*>(bind->target), bind->content); break;
        case ResAnimationContent::Type_Material: AnimateMaterialContent(static_cast<Material*>(bind->target), bind->content); break;
        case ResAnimationContent::Type_UserData: AnimateUserData(static_cast<ResExtUserData*>(bind->target), bind->content); break;
        case ResAnimationContent::Type_4: AnimatePaneExtension(static_cast<Pane*>(bind->target), bind->content); break;
        }
    }
}
} }
