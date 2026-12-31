// nn::ui2d::Pane: the tree of panes, its matrices and the extra data of a pane.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
#include <arm_neon.h>
#include "sdk/ui2d_PaneBehavior.h"
namespace nn { namespace ui2d {
class DynamicsAnimator;                                                    // the object behind extension 0x11; the name is a guess
struct ExtensionPointer { int kind; PaneBehavior* value; };
struct Alignment8 { int size; u8 margin : 1, extend : 1, last : 1; float value; };

inline void Pane::UpdateExtensions() {
    if (!extUserData) return;
    const ResExtUserData* entry = extUserData->GetArray();
    if (entry->type != 3) return;
    const int count = reinterpret_cast<const ResSystemData*>(reinterpret_cast<const u8*>(entry) + entry->dataOffset)->count;
    SystemDataIndex* map = static_cast<SystemDataIndex*>(const_cast<void*>(ResExtUserDataList::GetBlockInList(entry, 0)));
    for (int i = 0; i < count; ++i) {
        const int* kind = static_cast<const int*>(ResExtUserDataList::GetBlockInList(entry, i));
        extensions |= 1 << *kind;
        if (map->kind == 0x15) map->index[*kind > 15 ? *kind - 9 : *kind] = i;
    }
}

inline void Pane::AddSystemDataIndex() {
    SystemDataIndex map; map.kind = 0x15;
    for (int i = 0; i < 13; ++i) map.index[i] = -1;
    AddSystemData(0x15, &map, sizeof(map), true);
}

struct PaneOverride { char userData[8]; util::Float3 translate, rotate; util::Float2 scale; Size size; u8 alpha; };         // what a part may change in a pane of its layout
struct AnimationState { int kind; u32 p4[4]; };                            // extension 0x12, not set here
inline float GetOriginRate(int origin) { return origin == 0 ? 1.0f : 0.5f; }

// 0x1165670 _ZN2nn4ui2d8PaneBaseC2Ev
PaneBase::PaneBase() {}

// 0x11656b0 _ZN2nn4ui2d4PaneC2EPKNS0_7ResPaneERKNS0_11BuildArgSetE
Pane::Pane(const ResPane* block, const BuildArgSet& args) { Initialize(nullptr, nullptr, block, args); }

// 0x1165da0 _ZN2nn4ui2d4PaneC2EPNS0_11BuildResultEPNS_3gfx6DeviceEPKNS0_7ResPaneERKNS0_11BuildArgSetE
Pane::Pane(BuildResult* device, gfx::Device* shaders, const ResPane* block, const BuildArgSet& args) { Initialize(device, shaders, block, args); }

// OPEN 0x11656f0 _ZN2nn4ui2d4Pane10InitializeEPNS0_11BuildResultEPNS_3gfx6DeviceEPKNS0_7ResPaneERKNS0_11BuildArgSetE: the check after the copy of the extra data keeps a second pointer, which moves the registers
void Pane::Initialize(BuildResult* device, gfx::Device* shaders, const ResPane* block, const BuildArgSet& args) {
    parent = nullptr;
    globalMatrix.m[0] = Matrix34x::Row{1.0f, 0.0f, 0.0f, 0.0f}; globalMatrix.m[1] = Matrix34x::Row{0.0f, 1.0f, 0.0f, 0.0f}; globalMatrix.m[2] = Matrix34x::Row{0.0f, 0.0f, 1.0f, 0.0f};
    userMatrix = nullptr; extUserData = nullptr;
    flags = 0; flagsEx = 0; extensions = 0;
    const util::Float3* newTranslate = &block->translate; const util::Float3* newRotate = &block->rotate; const util::Float2* newScale = &block->scale;
    const Size* newSize = &block->size; const u8* newAlpha = &block->alpha; const char* newUserData = block->userData;
    if (const PaneOverride* change = static_cast<const PaneOverride*>(args.paneInfo)) {
        if (args.basicUsage & 8) newTranslate = &change->translate;
        if (args.basicUsage & 0x40) newRotate = &change->rotate;
        if (args.basicUsage & 0x20) newScale = &change->scale;
        if (args.basicUsage & 0x10) newSize = &change->size;
        if (args.basicUsage & 0x80) newAlpha = &change->alpha;
        if (args.basicUsage & 4) newUserData = change->userData;
    }
    origin = block->basePosition;
    SetName(block->name);
    SetUserData(newUserData);
    flagsEx = block->flagsEx;
    const ResExtUserDataList* list = static_cast<const ResExtUserDataList*>(args.extUserData);
    if (!ownsExtUserDataCopy) SetExtUserData(const_cast<ResExtUserDataList*>(list));
    else if (list) {
        ResExtUserDataList* copy = static_cast<ResExtUserDataList*>(Layout::AllocateMemory(list->size));
        ::memcpy(copy, list, list->size); extUserData = copy; UpdateExtensions();
    } else { extUserData = nullptr; extensions = 0; }
    if (extUserData && extUserData->GetArray()->type == 3) AddSystemDataIndex();
    translate.x = newTranslate->x; translate.y = newTranslate->y; translate.z = newTranslate->z;
    rotate.x = newRotate->x; rotate.y = newRotate->y; rotate.z = newRotate->z;
    scale.x = newScale->x; scale.y = newScale->y;
    if (args.resources && (args.magnify.x != 1.0f || args.magnify.y != 1.0f) && !(block->flagsEx & 1)) {
        if (block->flagsEx & 2) {
            const float rateX = GetOriginRate(GetOriginX()), rateY = GetOriginRate(GetOriginY());
            util::Float2 parentScale;
            GetPartsScale(&parentScale, args.parent);
            Size more; more.width = args.partsSize.width * args.magnify.x; more.height = args.partsSize.height * args.magnify.y;
            more.width -= args.partsSize.width; more.height -= args.partsSize.height;
            size.width = newSize->width + rateX * more.width / (parentScale.x * newScale->x);
            size.height = newSize->height + rateY * more.height / (parentScale.y * newScale->y);
        } else { size.width = newSize->width * args.magnify.x; size.height = newSize->height * args.magnify.y; }
    } else { size.width = newSize->width; size.height = newSize->height; }
    const u8 a = *newAlpha;
    alpha = a; globalAlpha = a;
    flags = block->flags;
    if (args.resources && args.basicUsage & 1) visible = args.basicUsage >> 1 & 1;
    if (ContainsExtension(6)) { AnimationState state; state.kind = 0x12; SetExtension(0x12, &state, sizeof(state)); }
    if (args.d0 && !ContainsExtension(0x14)) { ExtensionPointer pointer; pointer.kind = 0x14; pointer.value = nullptr; SetExtension(0x14, &pointer, sizeof(pointer)); }
    BuildBehavior(device, shaders, args);
    dirtyMatrix = 1;
}

// 0x1165dd0 _ZN2nn4ui2d4Pane7SetNameEPKc
void Pane::SetName(const char* text) { util::Strlcpy(name, text, 25); }

// 0x11661b0 _ZNK2nn4ui2d4Pane13GetPartsScaleEPNS_4util6Float2EPKS1_
void Pane::GetPartsScale(util::Float2* scale, const Pane* pane) const {
    scale->x = 1.0f; scale->y = 1.0f;
    for (; pane; pane = pane->parent) {
        if (DynamicCast<const Parts>(pane)) break;
        scale->x = scale->x * pane->scale.x; scale->y = scale->y * pane->scale.y;
    }
}

// 0x11668d0 _ZNK2nn4ui2d4Pane13FindExtensionEi
PaneExtension* Pane::FindExtension(int kind) const { return const_cast<PaneExtension*>(GetExtension<PaneExtension>(kind)); }

// 0x1166ca0 _ZN2nn4ui2d4Pane11AppendChildEPS1_
void Pane::AppendChild(Pane* child) { children.push_back(*child); child->parent = this; child->dirtyMatrix = 1; }

// 0x1166ce0 _ZN2nn4ui2d4Pane16AppendChildAfterEPS1_S2_
void Pane::AppendChildAfter(Pane* position, Pane* child) { children.insert(children.at(children.ToNode(*position)), *child); child->parent = this; child->dirtyMatrix = 1; }

// 0x1166d10 _ZN2nn4ui2d4Pane11RemoveChildEPS1_
void Pane::RemoveChild(Pane* child) { children.erase(children.at(children.ToNode(*child))); child->parent = nullptr; }

// 0x1166de0 _ZNK2nn4ui2d4Pane9GetVtxPosEv
util::Float2 Pane::GetVtxPos() const {
    util::Float2 at = {0.0f, 0.0f};
    switch (GetOriginX()) { case 0: at.x = -size.width / 2.0f; break; case 2: at.x = -size.width; break; default: break; }
    switch (GetOriginY()) { case 0: at.y = size.height / 2.0f; break; case 2: at.y = size.height; break; default: break; }
    return at;
}

// 0x1166d50 _ZNK2nn4ui2d4Pane11GetPaneRectEv
Rect Pane::GetPaneRect() const {
    Rect rect;
    const util::Float2 at = GetVtxPos();
    rect.left = at.x; rect.top = at.y; rect.right = rect.left + size.width; rect.bottom = rect.top - size.height;
    return rect;
}

// 0x1166e70 _ZNK2nn4ui2d4Pane21GetVertexColorElementEi
u8 Pane::GetVertexColorElement(int index) const { return index == 16 ? alpha : GetColorElement(index); }

// 0x1166e90 _ZN2nn4ui2d4Pane21SetVertexColorElementEih
void Pane::SetVertexColorElement(int index, u8 value) { if (index == 16) alpha = value; else SetColorElement(index, value); }

// 0x1166ed0 _ZN2nn4ui2d4Pane14FindPaneByNameEPKcb
Pane* Pane::FindPaneByName(const char* text, bool recursive) {
    if (EqualsName(name, text, 24)) return this;
    if (recursive) for (auto it = children.begin(); it != children.end(); ++it) if (Pane* found = it->FindPaneByNameRecursive(text)) return found;
    return nullptr;
}

// 0x1166f90 _ZNK2nn4ui2d4Pane14FindPaneByNameEPKcb
const Pane* Pane::FindPaneByName(const char* text, bool recursive) const { return const_cast<Pane*>(this)->FindPaneByName(text, recursive); }

// 0x1166fa0 _ZN2nn4ui2d4Pane18FindMaterialByNameEPKcb
Material* Pane::FindMaterialByName(const char* text, bool recursive) {
    for (int i = 0, count = GetMaterialCount(); i < count; ++i) if (Material* material = GetMaterial(i)) if (EqualsName(material->name, text, 28)) return material;
    if (recursive) for (auto it = children.begin(); it != children.end(); ++it) if (Material* found = it->FindMaterialByNameRecursive(text)) return found;
    return nullptr;
}

// 0x1167080 _ZNK2nn4ui2d4Pane18FindMaterialByNameEPKcb
const Material* Pane::FindMaterialByName(const char* text, bool recursive) const { return const_cast<Pane*>(this)->FindMaterialByName(text, recursive); }

namespace {
bool IsShadowHidden(const Pane& pane) { return pane.HasExtension(0x11) && pane.GetExtension<ExtensionPointer>(0x11)->value->IsShadowHidden(); }
bool IsMaskHidden(const Pane& pane) { return pane.HasExtension(0x11) && pane.GetExtension<ExtensionPointer>(0x11)->value->IsMaskHidden(); }
}
// 0x1167170 _ZNK2nn4ui2d4Pane18IsWaitingForTargetEv
bool Pane::IsWaitingForTarget() const {
    const bool shadow = IsShadowHidden(*this), mask = IsMaskHidden(*this);
    return shadow || mask;
}

// 0x1167090 _ZNK2nn4ui2d4Pane12NeedsCaptureEv
bool Pane::NeedsCapture() const {
    const bool shown = visible && globalAlpha != 0, waiting = IsWaitingForTarget();
    return shown || waiting;
}

// OPEN 0x1168620 _ZN2nn4ui2d4Pane12SkipIfHiddenEv: one pointer to the flag byte is shared by the two stores
bool Pane::SkipIfHidden() {
    if (NeedsCapture()) return false;
    if (influencedAlpha) drawn = 0; else calculated = 0;
    return true;
}

struct CaptureConstants { Matrix44x projection; Matrix34x view; UNKNOWN(70, 0xdc); float scale; };                      // the first part of the constant block of a material
CaptureConstants* GetMaterialConstants(const Material* material, const DrawInfo& info);                                 // 0x1162c40, a guess
inline Rect GetOriginRect(
    const Size size,
     int originX, int originY) {
    float x = 0.0f, y = 0.0f;
    switch (originX) { case 0: x = size.width * -0.5f; break; case 2: x = -size.width; break; default: break; }
    switch (originY) { case 0: y = size.height * 0.5f; break; case 2: y = size.height; break; default: break; }
    Rect rect; rect.left = x; rect.right = x + size.width; rect.top = y; rect.bottom = y - size.height;
    return rect;
}
// 0x1168730 _ZNK2nn4ui2d4Pane13GetProjectionEPNS0_9Matrix44xE
void Pane::GetProjection(Matrix44x* out) const {
    const Rect rect = GetOriginRect(size, GetOriginX(), GetOriginY());
    SetOrthographic(out, rect.left, rect.right, rect.top, rect.bottom);
}

// OPEN 0x1168810 _ZN2nn4ui2d4Pane16SetUpProjectionsERNS0_8DrawInfoE: registers of the two origin numbers, and the address form of the inlined IsWaitingForTarget
void Pane::SetUpProjections(DrawInfo& info) {
    Matrix44x projection; Matrix34x view;
    GetProjection(&projection); GetViewMatrix(&view, info);
    for (int i = 0, count = GetMaterialCount(); i < count; ++i) {
        CaptureConstants* constants = GetMaterialConstants(GetMaterial(i), info);
        
        constants->projection = projection;
        const Matrix34x::Row r0 = view.m[0], r1 = view.m[1], r2 = view.m[2];
        constants->view.m[0] = r0; constants->view.m[1] = r1; constants->view.m[2] = r2;
        if (IsWaitingForTarget()) constants->scale = 1.0f / 255.0f;
    }
}

// 0x1168230 _ZN2nn4ui2d4Pane10LoadMatrixERNS0_8DrawInfoE
void Pane::LoadMatrix(DrawInfo& info) { info.matrix = globalMatrix; info.matrixLoaded = 0; }

inline void Pane::SetGlobalMatrix(const Matrix34x& p, const Matrix34x* local) {
    const float32x4_t *P = reinterpret_cast<const float32x4_t*>(p.m), *L = reinterpret_cast<const float32x4_t*>(local->m);
    float32x4_t* out = reinterpret_cast<float32x4_t*>(globalMatrix.m);
    const float32x4_t zero = vdupq_n_f32(0.0f);
#define LAST(a) __builtin_shufflevector(zero, vdupq_laneq_f32(a, 3), 0, 1, 2, 5)
    float32x4_t r[3];
    for (int i = 0; i < 3; ++i) r[i] = vaddq_f32(LAST(P[i]), vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(L[0], P[i], 0), L[1], P[i], 1), L[2], P[i], 2));
    out[0] = r[0]; out[1] = r[1]; out[2] = r[2];
#undef LAST
}

// 0x1167210 _ZN2nn4ui2d4Pane9CalculateERNS0_8DrawInfoERNS0_16CalculateContextEb
void Pane::Calculate(DrawInfo& info, CalculateContext& context, bool force) {
    if (!visible && !context.calculateHidden) {
        if (force) dirtyMatrix = 1;
        drawn = 0;
        return;
    }
    if (context.influenced && parent) globalAlpha = static_cast<u8>(static_cast<float>(alpha) * context.alpha);
    else globalAlpha = alpha;
    if (influencedAlpha && !globalAlpha && !context.calculateTransparent) {
        if (force) dirtyMatrix = 1;
        drawn = 0;
        return;
    }
    bool changed = force || dirtyMatrix;
    if (ownMatrix) changed = true;
    else if (bit5) { SetGlobalMatrix(parent ? parent->globalMatrix : *context.matrix, userMatrix); changed = true; }
    else if (changed) { dirtyMatrix = 0; CalculateMatrix(context); }
    if (influencedAlpha && alpha != 255) {
        const float saved = context.alpha; const bool savedInfluence = context.influenced;
        context.alpha = saved * static_cast<float>(alpha) * (1.0f / 255.0f);
        context.influenced = true;
        for (auto it = children.begin(); it != children.end(); ++it) it->Calculate(info, context, changed);
        context.alpha = saved; context.influenced = savedInfluence;
    } else for (auto it = children.begin(); it != children.end(); ++it) it->Calculate(info, context, changed);
    if (HasExtension(0x11)) GetExtension<ExtensionPointer>(0x11)->value->Calculate(info);
    drawn = 1; calculated = 1;
}

// 0x1168aa0 _ZN2nn4ui2d16CalculateContextC2ERKNS0_8DrawInfoEPNS0_6LayoutE
CalculateContext::CalculateContext(const DrawInfo& info, Layout* owner)
    : resource(reinterpret_cast<void* const*>(info.graphics)[16]), matrix(&info.view), locationScale(info.locationScale), alpha(1.0f), location(info.calculateLocation), calculateHidden(info.calculateHidden),
      calculateTransparent(info.calculateTransparent), influenced(false), layout(owner) {}

// 0x1166960 _ZN2nn4ui2d4Pane8FinalizeEPNS_3gfx6DeviceE
void Pane::Finalize(gfx::Device* device) {
    if (HasExtension(0x11)) {
        const ExtensionPointer* pointer = GetExtension<ExtensionPointer>(0x11);
        pointer->value->Finalize(device);
        Layout::FreeMemory(pointer->value);
    }
    if (StateMachine* machine = GetExtensionValue<StateMachine>(0x13)) { machine->Finalize(); Layout::FreeMemory(machine); }
    for (auto it = children.begin(); it != children.end();) {
        auto current = it++;
        children.erase(current);
        if (current->userAllocated) continue;
        if (Parts* parts = DynamicCast<Parts>(&*current)) if (Layout* layout = parts->layout) { layout->Finalize(device); Layout::DeleteObj(layout); continue; }
        current->Finalize(device);
        Layout::DeleteObj(&*current);
    }
    if (ownsExtUserDataCopy || ownsExtUserData) Layout::FreeMemory(extUserData);
}

// OPEN 0x1167af0 _ZN2nn4ui2d4Pane16InsertSystemDataEPKvi: the two offsets of the entries are kept apart in the game, ours are joined
// Puts a new first entry with one block of system data before the entries of the file.
void Pane::InsertSystemData(const void* data, int length) {
    const u32 newSize = length + extUserData->size + 0x14;
    ResExtUserDataList* list = static_cast<ResExtUserDataList*>(Layout::AllocateMemory(newSize));
    *list = *extUserData;
    list->size = newSize;
    list->count = extUserData->count + 1;
    ResExtUserData* entry = list->GetArray();
    entry->nameOffset = 0; entry->dataOffset = list->count * sizeof(ResExtUserData); entry->count = 1; entry->type = 3; entry->padding = 0;
    u32 from = sizeof(ResExtUserDataList), to = 2 * sizeof(ResExtUserDataList);
    const ResExtUserData* sources = extUserData->GetArray();
    for (int i = 0; i < extUserData->count; ++i) {
        const ResExtUserData source = sources[i]; ResExtUserData& target = list->GetArray()[i + 1];
        target.nameOffset = source.nameOffset + length + 8; target.dataOffset = source.dataOffset + length + 8;
        target.count = source.count; target.type = source.type; target.padding = 0;
        from += sizeof(ResExtUserData); to += sizeof(ResExtUserData);
    }
    u8* out = reinterpret_cast<u8*>(list);
    reinterpret_cast<ResSystemData*>(out + to)->p0 = 0; reinterpret_cast<ResSystemData*>(out + to)->count = 1; to += 4;
    *reinterpret_cast<u32*>(out + to) = 8; to += 4;
    ::memcpy(out + to, data, length); to += length;
    ::memcpy(out + to, reinterpret_cast<const u8*>(extUserData) + from, extUserData->size - extUserData->count * static_cast<u32>(sizeof(ResExtUserData)) - 8);
    extUserData = list;
}

// OPEN 0x1167910 _ZN2nn4ui2d4Pane13AddSystemDataEiPKvib: two tests of the owner bits in another shape
void Pane::AddSystemData(int kind, const void* data, int length, bool first) {
    if (!extUserData) {
        const u32 total = length + 0x20;
        ResExtUserDataList* list = static_cast<ResExtUserDataList*>(Layout::AllocateMemory(total));
        list->kind = 0x31647375; list->size = total; list->count = 1;
        ResExtUserData* entry = list->GetArray();
        entry->nameOffset = 0; entry->dataOffset = 0xc; entry->count = 1; entry->type = 3; entry->padding = 0;
        reinterpret_cast<u32*>(list)[6] = 0x10000; reinterpret_cast<u32*>(list)[7] = 8;
        extUserData = list; ownsExtUserData = 1;
        ::memcpy(reinterpret_cast<u8*>(list) + 0x20, data, length);
    } else {
        ResExtUserDataList* old = nullptr;
        if (ownsExtUserDataCopy || ownsExtUserData) old = extUserData;
        if (ownsExtUserData && GetExtension<void>(kind)) return;
        if (extensions) AppendSystemData(data, length, first); else InsertSystemData(data, length);
        if (old) Layout::FreeMemory(old);
    }
    ownsExtUserData = 1;
    UpdateExtensions();
}

// 0x1166320 _ZN2nn4ui2d4Pane12SetExtensionEiPKvi
void Pane::SetExtension(int kind, const void* data, int length) {
    if (!HasExtension(0x15)) {
        AddSystemDataIndex();
    }
    AddSystemData(kind, data, length, false);
}

// 0x1167f60 _ZN2nn4ui2d4Pane4DrawERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void Pane::Draw(DrawInfo& info, gfx::CommandBuffer& commands) {
    if (!visible || !drawn) return;
    if (calculated && globalAlpha) {
        if (HasExtension(0x11)) GetExtension<ExtensionPointer>(0x11)->value->Draw(info, commands);
        else DrawSelf(info, commands);
    }
    if (influencedAlpha && !globalAlpha) return;
    for (auto it = children.begin(); it != children.end(); ++it) it->Draw(info, commands);
}

// 0x1168060 _ZN2nn4ui2d4Pane12DrawChildrenERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void Pane::DrawChildren(DrawInfo& info, gfx::CommandBuffer& commands) {
    if (influencedAlpha && !globalAlpha) return;
    for (auto it = children.begin(); it != children.end(); ++it) it->Draw(info, commands);
}

// 0x11680e0 _ZN2nn4ui2d4Pane13BindAnimationEPNS0_18AnimTransformBasicEbb
void Pane::BindAnimation(AnimTransformBasic* animation, bool recursive, bool enable) { animation->BindPane(this, recursive); animation->SetEnabled(enable); }

// 0x1168130 _ZN2nn4ui2d4Pane15UnbindAnimationEPNS0_18AnimTransformBasicEb
void Pane::UnbindAnimation(AnimTransformBasic* animation, bool recursive) {
    UnbindAnimationSelf(animation);
    if (recursive) for (auto it = children.begin(); it != children.end(); ++it) it->UnbindAnimation(animation, recursive);
}

// 0x11681a0 _ZN2nn4ui2d4Pane19UnbindAnimationSelfEPNS0_18AnimTransformBasicE
void Pane::UnbindAnimationSelf(AnimTransformBasic* animation) {
    for (int i = 0, count = GetMaterialCount(); i < count; ++i) if (Material* material = GetMaterial(i)) animation->UnbindMaterial(material);
    animation->UnbindPane(this);
}

namespace {
// One sample of the table for each of 256 steps: the values, and how much they change to the next step.
struct SinCos { float cos, sin; };
inline SinCos GetSinCos(float degrees) {
    const u32 angle = static_cast<u32>(static_cast<s64>(degrees * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatDegree180)));
    const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24];
    const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; SinCos r;
    r.sin = sample->sin + sample->sinStep * rate; r.cos = sample->cos + sample->cosStep * rate; return r;
}
}
struct PaneMatrix {
    static void GetLocalScale(util::Float2* out, const Pane& pane, const CalculateContext& context) {
        out->x = pane.scale.x; out->y = pane.scale.y;
        if (context.location && pane.locationAdjust) {
            out->x = context.locationScale.x * out->x; out->y = context.locationScale.y * out->y;
        }
    }
};
namespace {
inline float32x2_t Set2(float x, float y) { const float32x2_t r = {x, y}; return r; }
inline float32x4_t Set(float x, float y, float z, float w) { const float32x4_t r = {x, y, z, w}; return r; }
}
// OPEN 0x11674b0 _ZN2nn4ui2d4Pane15CalculateMatrixERNS0_16CalculateContextE: same size and same steps, the compiler orders the float work differently
void Pane::CalculateMatrix(CalculateContext& context) {
    const Matrix34x& p = parent ? parent->globalMatrix : *context.matrix;
    util::Float2 s; PaneMatrix::GetLocalScale(&s, *this, context);
    float x = translate.x, y = translate.y; const float z = translate.z;
    switch (origin >> 4 & 3) { case 1: x += parent->size.width * -0.5f; break; case 2: x += parent->size.width * 0.5f; break; default: break; }
    switch (origin >> 6) { case 1: y += parent->size.height * 0.5f; break; case 2: y += parent->size.height * -0.5f; break; default: break; }
    if (rotate.x == 0.0f && rotate.y == 0.0f) {
        if (rotate.z != 0.0f) {
            const SinCos a = GetSinCos(rotate.z);
            float32x4_t m[3]; 
            m[0] = vcombine_f32(Set2(a.cos * s.x, -(a.sin * s.y)), Set2(0.0f, x)); m[1] = vcombine_f32(Set2(a.sin * s.x, a.cos * s.y), Set2(0.0f, y));
            m[2] = Set(0.0f, 0.0f, 1.0f, z);
            SetGlobalMatrix(p, reinterpret_cast<const Matrix34x*>(m));
        } else {
            const float32x4_t p0 = reinterpret_cast<const float32x4_t&>(p.m[0]), p1 = reinterpret_cast<const float32x4_t&>(p.m[1]), p2 = reinterpret_cast<const float32x4_t&>(p.m[2]);
            const float32x4_t r0 = Set(s.x * p0[0], s.y * p0[1], p0[2], p0[3] + (x * p0[0] + (y * p0[1] + z * p0[2])));
            const float32x4_t r1 = Set(s.x * p1[0], s.y * p1[1], p1[2], p1[3] + (x * p1[0] + (y * p1[1] + z * p1[2])));
            const float32x4_t r2 = Set(s.x * p2[0], s.y * p2[1], p2[2], p2[3] + (x * p2[0] + (y * p2[1] + z * p2[2])));
            float32x4_t* out = reinterpret_cast<float32x4_t*>(globalMatrix.m);
            out[0] = r0; out[1] = r1; out[2] = r2;
        }
    } else {
        const SinCos a = GetSinCos(rotate.x), b = GetSinCos(rotate.y), c = GetSinCos(rotate.z);
        const float ss = a.sin * b.sin, cc = a.cos * c.cos, cs = a.cos * c.sin;
        float32x4_t m[3];
        m[0] = Set(b.cos * c.cos * s.x, (ss * c.cos - cs) * s.y, a.sin * c.sin + b.sin * cc, x);
        m[1] = Set(b.cos * c.sin * s.x, (ss * c.sin + cc) * s.y, b.sin * cs - a.sin * c.cos, y);
        m[2] = Set(-(b.sin * s.x), a.sin * b.cos * s.y, a.cos * b.cos, z);
        SetGlobalMatrix(p, reinterpret_cast<const Matrix34x*>(m));
    }
}

// 0x1168270 _ZN2nn4ui2d4Pane21CalculateGlobalMatrixERNS0_16CalculateContextEb
void Pane::CalculateGlobalMatrix(CalculateContext& context, bool force) {
    force = force || dirtyMatrix;
    if (!ownMatrix && force) { dirtyMatrix = 0; CalculateMatrix(context); }
    for (auto it = children.begin(); it != children.end(); ++it) it->CalculateGlobalMatrix(context, force);
}

// 0x11682f0 _ZNK2nn4ui2d4Pane11GetMaterialEv
Material* Pane::GetMaterial() const { return GetMaterialCount() ? GetMaterial(0) : nullptr; }

// 0x1168350 _ZNK2nn4ui2d4Pane11GetMaterialEi
Material* Pane::GetMaterial(int) const { GetMaterialCount(); return nullptr; }

// 0x1168370 _ZNK2nn4ui2d4Pane19GetExtUserDataCountEv
u16 Pane::GetExtUserDataCount() const { return extUserData ? extUserData->count - (extensions != 0) : 0; }

// 0x11683a0 _ZNK2nn4ui2d4Pane19GetExtUserDataArrayEv
const ResExtUserData* Pane::GetExtUserDataArray() const {
    if (!extUserData) return nullptr;
    if (extensions) return extUserData->count == 1 ? nullptr : extUserData->GetArray() + 1;
    return extUserData->GetArray();
}

// 0x11683e0 _ZNK2nn4ui2d4Pane21FindExtUserDataByNameEPKc
const ResExtUserData* Pane::FindExtUserDataByName(const char* text) const {
    if (const ResExtUserData* data = GetExtUserDataArray()) for (int i = 0, count = GetExtUserDataCount(); i < count; ++i, ++data) if (!strcmp(text, data->GetName())) return data;
    return nullptr;
}

// 0x1168480 _ZN2nn4ui2d4Pane23FindPaneByNameRecursiveEPKc
Pane* Pane::FindPaneByNameRecursive(const char* text) {
    if (EqualsName(name, text, 24)) return this;
    for (auto it = children.begin(); it != children.end(); ++it) if (Pane* found = it->FindPaneByNameRecursive(text)) return found;
    return nullptr;
}

// 0x1168520 _ZNK2nn4ui2d4Pane23FindPaneByNameRecursiveEPKc
const Pane* Pane::FindPaneByNameRecursive(const char* text) const { return const_cast<Pane*>(this)->FindPaneByNameRecursive(text); }

// 0x1168530 _ZN2nn4ui2d4Pane27FindMaterialByNameRecursiveEPKc
Material* Pane::FindMaterialByNameRecursive(const char* text) {
    for (int i = 0, count = GetMaterialCount(); i < count; ++i) if (Material* material = GetMaterial(i)) if (EqualsName(material->name, text, 28)) return material;
    for (auto it = children.begin(); it != children.end(); ++it) if (Material* found = it->FindMaterialByNameRecursive(text)) return found;
    return nullptr;
}

// 0x1168610 _ZNK2nn4ui2d4Pane27FindMaterialByNameRecursiveEPKc
const Material* Pane::FindMaterialByNameRecursive(const char* text) const { return const_cast<Pane*>(this)->FindMaterialByNameRecursive(text); }

// The settings of an alignment pane for this child, extension 2.
// 0x1168af0 _ZN2nn4ui2d23IsAlignmentExtendMarginEPKNS0_4PaneE
bool IsAlignmentExtendMargin(const Pane* pane) { const Alignment8* data; if (pane->FindExtension(2, &data) && data->extend) return true; return false; }
// 0x1168b50 _ZN2nn4ui2d22IsAlignmentMarginGivenEPKNS0_4PaneE
bool IsAlignmentMarginGiven(const Pane* pane) { const Alignment8* data; if (pane->FindExtension(2, &data) && data->margin) return true; return false; }
// 0x1168bb0 _ZN2nn4ui2d15IsAlignmentLastEPKNS0_4PaneE
bool IsAlignmentLast(const Pane* pane) { const Alignment8* data; if (pane->FindExtension(2, &data) && data->last) return true; return false; }
// 0x1168c10 _ZN2nn4ui2d18GetAlignmentMarginEPKNS0_4PaneE
float GetAlignmentMargin(const Pane* pane) { const Alignment8* data; if (pane->FindExtension(2, &data)) return data->value; return 0.0f; }

// 0x1166be0 _ZN2nn4ui2d12StateMachine8FinalizeEv
void StateMachine::Finalize() {
    for (auto it = layers.begin(); it != layers.end();) { auto current = it++; layers.erase(current); current->Finalize(); Layout::FreeMemory(&*current); }
    user = nullptr;
    layout = nullptr; name = nullptr;
    Layout::DeleteObj(control); control = nullptr; listener = nullptr;
    if (pool.events) Layout::FreeMemory(pool.events);
    pool.events = nullptr;
    variables.Finalize();
}

// 0x1168cd0 _ZN2nn4ui2d5Layer8FinalizeEv
void Layer::Finalize() {
    Layout::FreeMemory(name); name = nullptr; state = nullptr;
    ClearFlags();
    for (auto it = values.begin(); it != values.end();) { auto current = it++; values.erase(current); current->Finalize(); Layout::FreeMemory(&*current); }
    for (auto it = tracks.begin(); it != tracks.end();) {
        auto current = it++;
        Track& track = *current;
        Layout::FreeMemory(track.name); track.name = nullptr;
        for (int i = 0; i < track.count; ++i) { if (track.items[i].data) Layout::FreeMemory(track.items[i].data); track.items[i].data = nullptr; }
        if (track.items) Layout::FreeMemory(track.items);
        track.items = nullptr;
        tracks.erase(current); Layout::FreeMemory(&track);
    }
    for (auto it = transitions.begin(); it != transitions.end();) { auto current = it++; current->Finalize(); transitions.erase(current); Layout::FreeMemory(&*current); }
    for (auto it = states.begin(); it != states.end();) { auto current = it++; current->Finalize(); states.erase(current); Layout::FreeMemory(&*current); }
    void* memory = binder.ReleaseResource();
    if (memory && !noAnimation) Layout::FreeMemory(memory);
    p80 = nullptr;
    binder.Finalize();
}

// 0x1168f30 _ZN2nn4ui2d10Transition8FinalizeEv
void Transition::Finalize() {
    Layout::FreeMemory(from); from = nullptr; Layout::FreeMemory(to); to = nullptr; Layout::FreeMemory(name); name = nullptr;
    Layout::DeleteObj(condition); condition = nullptr;
    curves->Finalize();
    if (curves) Layout::FreeMemory(curves);
    curves = nullptr;
}

// 0x1169020 _ZN2nn4ui2d5State8FinalizeEv
void State::Finalize() {
    Layout::FreeMemory(name); name = nullptr;
    for (auto it = values.begin(); it != values.end();) { auto current = it++; values.erase(current); current->Finalize(); Layout::FreeMemory(&*current); }
}

// 0x11662a0 _ZN2nn4ui2d4Pane16GetExtensionDataEi
PaneExtension* Pane::GetExtensionData(int kind) {
    if (extensions == 0) return nullptr;
    const ResExtUserData* entry = extUserData->GetArray();
    const u32 at = entry->dataOffset;
    const SystemDataIndex* map = reinterpret_cast<const SystemDataIndex*>(reinterpret_cast<const u8*>(entry) + (reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(entry) + at)[1] + at));
    if (map->kind != 0x15) return nullptr;
    const int i = map->index[kind > 15 ? kind - 9 : kind];
    if (i < 0) return nullptr;
    return reinterpret_cast<PaneExtension*>(const_cast<u8*>(reinterpret_cast<const u8*>(entry)) + (reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(entry) + (at + i * sizeof(u32)))[1] + at));
}

// OPEN 0x1167c60 _ZN2nn4ui2d4Pane16AppendSystemDataEPKvib: the two offsets of the entries are kept apart in the game, ours are joined
void Pane::AppendSystemData(const void* data, int size, bool first) {
    const u32 more = size + 4, newSize = extUserData->size + more;
    ResExtUserDataList* list = static_cast<ResExtUserDataList*>(Layout::AllocateMemory(newSize));
    *list = *extUserData; list->size = newSize; list->count = extUserData->count;
    const ResExtUserDataList* old = extUserData;
    const ResExtUserData* array = old->GetArray();
    ResExtUserData* target = list->GetArray();
    u32 from = sizeof(ResExtUserDataList), to = sizeof(ResExtUserDataList);
    for (int i = 0; i < extUserData->count; ++i) {
        target[i].nameOffset = array[i].nameOffset + more;
        target[i].dataOffset = array[i].dataOffset + (array[i].type == 3 ? 0 : more);
        target[i].count = array[i].count; target[i].type = array[i].type; target[i].padding = 0;
        from += sizeof(ResExtUserData); to += sizeof(ResExtUserData);
    }
    const ResSystemData* system = reinterpret_cast<const ResSystemData*>(reinterpret_cast<const u8*>(extUserData) + from);
    ResSystemData* newSystem = reinterpret_cast<ResSystemData*>(reinterpret_cast<u8*>(list) + to);
    reinterpret_cast<u32&>(*newSystem) = reinterpret_cast<const u32&>(*system); newSystem->count = newSystem->count + 1;
    from += 4; to += 4;
    u32* offset = reinterpret_cast<u32*>(reinterpret_cast<u8*>(list) + to);
    u32 rest;
    if (extUserData->count == 1) rest = extUserData->size - 0x1c - system->count * 4;
    else {
        u32 next = 1;
        for (u32 i = 1; i < extUserData->count; ++i) if (extUserData->GetArray()[i].type != 0) { next = i; break; }
        rest = next * sizeof(ResExtUserData) - 4 - array[0].dataOffset + array[next].dataOffset - system->count * 4;
    }
    if (first) {
        *offset = newSystem->count * 4 + 4; to += 4;
        const u32* oldOffsets = reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(extUserData) + from);
        for (u32 i = 0; i < system->count; ++i) { offset[i + 1] = oldOffsets[i] + more; from += 4; to += 4; }
        ::memcpy(reinterpret_cast<u8*>(list) + to, data, size); to += size;
        ::memcpy(reinterpret_cast<u8*>(list) + to, reinterpret_cast<const u8*>(extUserData) + from, rest); to += rest;
    } else {
        for (u32 i = 0; i < system->count; ++i) { *reinterpret_cast<u32*>(reinterpret_cast<u8*>(list) + to) = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(extUserData) + from) + 4; from += 4; to += 4; }
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(list) + to) = rest + newSystem->count * 4 + 4; to += 4;
        ::memcpy(reinterpret_cast<u8*>(list) + to, reinterpret_cast<const u8*>(extUserData) + from, rest); to += rest;
        ::memcpy(reinterpret_cast<u8*>(list) + to, data, size); to += size;
    }
    from += rest;
    if (extUserData->count >= 2) ::memcpy(reinterpret_cast<u8*>(list) + to, reinterpret_cast<const u8*>(extUserData) + from, extUserData->size - from);
    extUserData = list;
}

template <class T> inline const T* GetBoth(const Pane* pane, int kind) { return reinterpret_cast<const T*>(pane->FindExtension(kind)); }
// OPEN 0x11663a0 _ZN2nn4ui2d4Pane13BuildBehaviorEPNS0_11BuildResultEPNS_3gfx6DeviceERKNS0_11BuildArgSetE: the two searches of the index share their exits differently
void Pane::BuildBehavior(BuildResult* result, gfx::Device* device, const BuildArgSet& args) {
    if (extensions == 0) return;
    const ResMask* mask = GetExtension<ResMask>(3); const ResShadow* shadow = GetExtension<ResShadow>(4);
    if (mask == nullptr && shadow == nullptr) return;
    ExtensionPointer pointer;
    pointer.value = Layout::NewObj<PaneBehavior>();
    pointer.kind = 0x11;
    pointer.value->Initialize(result, device, this, args);
    if (result) result->memorySize += PaneBehavior::GetMemorySize(device, mask, shadow);
    SetExtension(0x11, &pointer, sizeof(pointer));
}
template <class T> inline bool FindBlock(const ResExtUserDataList* list, int kind, const T** data) {
    const ResExtUserData* entry = list->GetArray(); const SystemDataIndex* map = static_cast<const SystemDataIndex*>(ResExtUserDataList::GetBlock(entry, 0));
    if (map->kind != 0x15) { return false; } const int i = map->index[kind > 15 ? kind - 9 : kind]; if (i < 0) { return false; } *data = static_cast<const T*>(ResExtUserDataList::GetBlock(entry, i)); return true;
}
// 0x1166520 _ZN2nn4ui2d4Pane4CopyERKS1_PNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_17RenderTargetStackE
void Pane::Copy(const Pane& other, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) {
    parent = nullptr; translate = other.translate; rotate = other.rotate; scale = other.scale; size = other.size;
    flags = other.flags; alpha = other.alpha; globalAlpha = other.globalAlpha; origin = other.origin; flagsEx = other.flagsEx; extensions = other.extensions;
    globalMatrix = other.globalMatrix; userMatrix = nullptr; extUserData = nullptr;
    SetName(other.name); SetUserData(other.userData);
    dirtyMatrix = true; bit5 = false;
    ResExtUserDataList* source = other.extUserData;
    if (!ownsExtUserDataCopy && !ownsExtUserData) { extUserData = source; }
    else {
        ResExtUserDataList* copy = static_cast<ResExtUserDataList*>(Layout::AllocateMemory(source->size));
        ::memcpy(copy, source, source->size); extUserData = copy; if (extUserData != nullptr) { ResExtUserData* entry = extUserData->GetArray(); if (entry->type == 3) { const u8* base = reinterpret_cast<u8*>(entry); const ResSystemData* data = reinterpret_cast<const ResSystemData*>(base + entry->dataOffset); const int count = data->count; SystemDataIndex* map = reinterpret_cast<SystemDataIndex*>(const_cast<u8*>(base) + (data->offsets[0] + entry->dataOffset)); for (int i = 0; i < count; ++i) { const int* kind = reinterpret_cast<const int*>(base + (reinterpret_cast<const ResSystemData*>(base + entry->dataOffset)->offsets[i] + entry->dataOffset)); extensions |= 1 << *kind; if (map->kind == 0x15) { map->index[*kind > 15 ? *kind - 9 : *kind] = i; } } } }
    }
    const ExtensionPointer* pointer; if (other.extensions != 0 && FindBlock(other.extUserData, 0x11, &pointer)) { const PaneBehavior* behavior = pointer->value;
        PaneBehavior* copy = static_cast<PaneBehavior*>(Layout::AllocateMemory(sizeof(PaneBehavior))); if (copy != nullptr) { new (copy) PaneBehavior(*behavior, this, device, layout, stack); }
        const_cast<ExtensionPointer*>(GetExtension<ExtensionPointer>(0x11))->value = copy;
    }
}
} }
