// nn::ui2d::Layout: one layout file with its panes, groups, animations and nested parts.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
namespace {
template <class List> int GetCount(const List& list) { return list.count; }
template <class List> auto GetAt(const List& list, int index) -> decltype(&*list.begin()) {
    int i = 0;
    for (auto it = list.begin(); it != list.end();) { auto current = it++; if (i == index) return &*current; ++i; }
    return nullptr;
}
const char* GetName(const ResVectorTextureList* list, const ResVectorTexture* texture) { return reinterpret_cast<const char*>(list) + texture->nameOffset + 0xc; }
int CompareOrder(const void* a, const void* b) { return (*static_cast<RenderTargetTexture* const*>(a))->order - (*static_cast<RenderTargetTexture* const*>(b))->order; }
bool IsIncludedAny(GroupContainer* groups, const AnimationGroupRef* refs, int count, bool descending, const Pane* pane) {
    for (int i = 0; i < count; ++i) {
        Group* group = groups->FindGroupByName(refs[i].name);
        for (auto it = group->paneList.begin(); it != group->paneList.end(); ++it) {
            if (it->target == pane) return true;
            if (descending) for (const Pane* p = pane->parent; p; p = p->parent) if (it->target == p) return true;
        }
    }
    return false;
}
}

// 0x1156db0 _ZN2nn4ui2d6Layout8FinalizeEPNS_3gfx6DeviceE
void Layout::Finalize(gfx::Device* device) {
    if (renderTargets) {
        if (renderTargets->textures) FreeMemory(renderTargets->textures);
        DeleteObj(renderTargets);
        renderTargets = nullptr;
    }
    parts.clear();
    DeleteObj(groups);
    groups = nullptr;
    if (rootPane && !rootPane->IsUserAllocated()) {
        rootPane->Finalize(device);
        DeleteObj(rootPane);
        rootPane = nullptr;
    }
    auto end = animations.end(); auto it = animations.begin(); while (it != end) { auto current = it; ++it; animations.erase(current); DeleteObj(&*current); }
    name = nullptr; accessor = nullptr; size = Size{0, 0}; extUserData = nullptr;
}

// 0x1158850 _ZN2nn4ui2d6Layout22CalculateRenderTargetsERNS0_8DrawInfoE
void Layout::CalculateRenderTargets(DrawInfo& info) {
    for (auto it = parts.begin(); it != parts.end(); ++it) it->layout->CalculateRenderTargets(info);
    if (renderTargets && renderTargets->textures) for (int i = 0; i < renderTargets->vectorCount; ++i) renderTargets->textures[i]->Calculate(info);
}

// 0x1158cb0 _ZN2nn4ui2d6Layout21CalculateGlobalMatrixERNS0_8DrawInfoEb
void Layout::CalculateGlobalMatrix(DrawInfo& info, bool force) {
    if (!rootPane) return;
    CalculateContext context(info, this);
    rootPane->CalculateGlobalMatrix(context, force);
}

// 0x1158d00 _ZN2nn4ui2d6Layout24CreateAnimTransformBasicEv
AnimTransformBasic* Layout::CreateAnimTransformBasic() {
    AnimTransformBasic* animation = NewObj<AnimTransformBasic>();
    if (animation) animations.push_back(*animation);
    return animation;
}

// 0x1158d80 _ZN2nn4ui2d6Layout19DeleteAnimTransformEPNS0_18AnimTransformBasicE
void Layout::DeleteAnimTransform(AnimTransformBasic* animation) {
    animations.erase(animations.at(animations.ToNode(*animation)));
    DeleteObj(animation);
}

// 0x1158e10 _ZN2nn4ui2d6Layout19GetAnimResourceDataEPKc
const void* Layout::GetAnimResourceData(const char* tag) {
    char file[136];
    util::SNPrintf(file, sizeof file, "%s_%s.bflan", name, tag);
    return accessor->GetResource('anim', file);
}

// 0x1158fb0 _ZN2nn4ui2d6Layout13BindAnimationEPNS0_18AnimTransformBasicE
void Layout::BindAnimation(AnimTransformBasic* animation) { if (rootPane) animation->BindPane(rootPane, true); }

// 0x1158fe0 _ZN2nn4ui2d6Layout15UnbindAnimationEPNS0_18AnimTransformBasicE
void Layout::UnbindAnimation(AnimTransformBasic* animation) { animation->UnbindAll(); }

// 0x1158ff0 _ZN2nn4ui2d6Layout15UnbindAnimationEPNS0_4PaneE
void Layout::UnbindAnimation(Pane* pane) { for (auto it = animations.begin(); it != animations.end(); ++it) it->UnbindPane(pane); }

// 0x1159050 _ZN2nn4ui2d6Layout18UnbindAllAnimationEv
void Layout::UnbindAllAnimation() { for (auto it = animations.begin(); it != animations.end(); ++it) it->UnbindAll(); }

// 0x11594b0 _ZN2nn4ui2d6Layout9CalculateERNS0_8DrawInfoEb
void Layout::Calculate(DrawInfo& info, bool force) {
    if (!rootPane) return;
    CalculateContext context(info, this);
    info.layout = this;
    rootPane->Calculate(info, context, force);
    CalculateRenderTargets(info);
    info.layout = nullptr;
}

// OPEN 0x1159530 _ZN2nn4ui2d6Layout17DrawRenderTargetsEPNS_3gfx6DeviceERNS0_8DrawInfoERNS2_13CommandBufferE: 2 words, 'cmp #0; b.le' where we get 'cmp #1; b.lt'
void FlushMemory(gfx::CommandBuffer& commands, int flags);         // 0x113fb20
void InvalidateMemory(gfx::CommandBuffer& commands, int flags);    // 0x113fb50
void Layout::DrawRenderTargets(gfx::Device* device, DrawInfo& info, gfx::CommandBuffer& commands) {
    if (!rootPane) return;
    info.SetLayout(this);
    for (auto it = parts.begin(); it != parts.end(); ++it) it->layout->DrawRenderTargets(device, info, commands);
    if (renderTargets && renderTargets->textures) {
        int count = renderTargets->captureCount + renderTargets->vectorCount;
        int order = renderTargets->textures[0]->GetOrder();
#define T renderTargets->textures[i]
#define F FlushMemory(commands, 0x80); InvalidateMemory(commands, 0x20);
 for (int i = 0; i < count; ++i) { int previous = order; order = T->GetOrder(); if (previous != order) { F } T->Draw(device, info, commands); }
        FlushMemory(commands, 0x80);
        InvalidateMemory(commands, 0x20);
    }
    info.ResetGraphicsState();
}

// 0x1159690 _ZN2nn4ui2d6Layout4DrawERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void Layout::Draw(DrawInfo& info, gfx::CommandBuffer& commands) {
    if (!rootPane) return;
    info.SetLayout(this);
    rootPane->Draw(info, commands);
    info.ResetGraphicsState();
}

// 0x11596f0 _ZN2nn4ui2d6Layout7AnimateEv
void Layout::Animate() {
    for (auto it = animations.begin(); it != animations.end(); ++it) it->Animate();
    for (auto it = parts.begin(); it != parts.end(); ++it) it->layout->Animate();
}

// 0x1159770 _ZN2nn4ui2d6Layout15UpdateAnimFrameEf
void Layout::UpdateAnimFrame(float progress) {
    for (auto it = animations.begin(); it != animations.end(); ++it) it->SetFrame(progress);
    for (auto it = parts.begin(); it != parts.end(); ++it) it->layout->UpdateAnimFrame(progress);
}

// 0x1159800 _ZN2nn4ui2d6Layout25AnimateAndUpdateAnimFrameEf
void Layout::AnimateAndUpdateAnimFrame(float progress) {
    for (auto it = animations.begin(); it != animations.end(); ++it) { it->Animate(); it->SetFrame(progress); }
    for (auto it = parts.begin(); it != parts.end(); ++it) it->layout->AnimateAndUpdateAnimFrame(progress);
}

// OPEN 0x11598b0 _ZN2nn4ui2d6Layout19SetTagProcessorImplEPNS0_4PaneEPv: the update of the 'changed' bit is folded differently
void Layout::SetTagProcessorImpl(Pane* pane, void* processor) {
    if (TextBox* text = DynamicCast<TextBox>(pane)) text->SetTagProcessor(processor);
    for (auto it = pane->children.begin(); it != pane->children.end(); ++it) SetTagProcessorImpl(&*it, processor);
}

// 0x11599f0 _ZN2nn4ui2d6Layout19FindPartsPaneByNameEPKc
Parts* Layout::FindPartsPaneByName(const char* wanted) {
    for (auto it = parts.begin(); it != parts.end(); ++it) if (EqualsName(wanted, reinterpret_cast<const char*>(&*it) + 0xb0, 24)) return &*it;
    return nullptr;
}

// 0x1159a50 _ZN2nn4ui2d6Layout11AcquireFontEPNS_3gfx6DeviceEPKc
void* Layout::AcquireFont(gfx::Device* device, const char* file) { return accessor->AcquireFont(device, file); }

// 0x1159a60 _ZN2nn4ui2d6Layout13AcquireShaderEPNS_3gfx6DeviceEjmPKv
void* Layout::AcquireShader(gfx::Device* device, u32 kind, size_t keyLength, const void* key) { return accessor->AcquireShader(device, kind, keyLength, key); }

// 0x1159a90 _ZN2nn4ui2d6Layout17CreatePartsLayoutEPKcRKNS0_17PartsBuildDataSetERNS0_11BuildArgSetE
Layout* Layout::CreatePartsLayout(const char*, const PartsBuildDataSet&, BuildArgSet&) { return NewObj<Layout>(); }

// 0x1159bd0 _ZN2nn4ui2d6Layout21GetLayoutResourceDataEPKc
const void* Layout::GetLayoutResourceData(const char* layout) {
    char file[72];
    util::SNPrintf(file, sizeof file, "%s.bflyt", layout);
    return accessor->GetResource('blyt', file);
}


// OPEN 0x1157110 _ZN2nn4ui2d17RenderTargetStack18InitializeTexturesEPNS_3gfx6DeviceE: one register copy and the order of two loads
void RenderTargetStack::InitializeTextures(gfx::Device* device) {
    for (auto it = layouts->begin(); it != layouts->end();) {
        auto current = it++; const int count = GetCount(current->captures); Layout* layout = current->layout;
        for (int i = 0; i < count; ++i) {
            CaptureEntry* entry = GetAt(current->captures, i);
            if (entry->texture->pane) continue;
            Pane* pane = layout->rootPane->FindPaneByName(entry->source.paneName, true);
            if (entry->resource) entry->texture->Initialize(device, layout, entry->resource, pane);
            else if (entry->source.texture) entry->texture->Initialize(device, layout, entry->source.texture, pane);
        }
    }
}

// 0x11584f0 _ZNK2nn4ui2d17RenderTargetStack10GetCurrentEv
RenderTargetTextureLifetime* RenderTargetStack::GetCurrent() const {
    int index = depth - 1;
    if (index < 0 || depth > Layout::g_DepthMax) return nullptr;
    return stack[index];
}

// 0x1158920 _ZN2nn4ui2d12_GLOBAL__N_112CompareOrderEPKvS3_
// 0x1158520 _ZN2nn4ui2d6Layout26CreateRenderTargetTexturesEPNS0_27RenderTargetTextureLifetimeE
void Layout::CreateRenderTargetTextures(RenderTargetTextureLifetime* entry) {
    if (!entry) return;
    int captures = entry->captures.count, vectors = entry->vectors.count;
    int total = captures + vectors;
    if (total == 0) return;
    if (!renderTargets) renderTargets = NewObj<RenderTargetTextures>();
    int firstCapture, firstVector;
    if (!renderTargets->textures) {
        renderTargets->captureCount = captures;
        renderTargets->vectorCount = vectors;
        renderTargets->textures = NewArray<RenderTargetTexture*>(total);
        firstVector = 0; firstCapture = vectors;
    } else {
        int newCaptures = renderTargets->captureCount + captures, newVectors = renderTargets->vectorCount + vectors;
        RenderTargetTexture** textures = NewArray<RenderTargetTexture*>(newCaptures + newVectors);
        memcpy(textures, renderTargets->textures, sizeof(*textures) * renderTargets->vectorCount);
        memcpy(textures + newVectors, renderTargets->textures + renderTargets->vectorCount, sizeof(*textures) * renderTargets->captureCount);
        if (renderTargets->textures) FreeMemory(renderTargets->textures);
        firstVector = renderTargets->vectorCount; firstCapture = newVectors + renderTargets->captureCount;
        renderTargets->captureCount = newCaptures;
        renderTargets->vectorCount = newVectors;
        renderTargets->textures = textures;
    }
    for (int i = 0; i < captures; ++i) {
        auto it = entry->captures.begin();
        for (int k = 0; k < i; ++k) ++it;
        renderTargets->textures[firstCapture + i] = it->texture;
    }
    for (int i = 0; i < vectors; ++i) {
        VectorEntry* vector = GetAt(entry->vectors, i);
        renderTargets->textures[firstVector + i] = vector ? vector->texture : nullptr;
    }
    qsort(renderTargets->textures + renderTargets->vectorCount, renderTargets->captureCount, sizeof(RenderTargetTexture*), CompareOrder);
}

// 0x1158e70 _ZN2nn4ui2d6Layout19CreateGroupAnimatorEPNS_3gfx6DeviceEPKcb
GroupAnimator* Layout::CreateGroupAnimator(gfx::Device* device, const char* tag, bool enabled) {
    AnimResource resource(GetAnimResourceData(tag));
    const ResAnimationBlock* block = resource.GetResourceBlock();
    if (!block) return nullptr;
    void* memory = AllocateMemory(sizeof(GroupAnimator) + sizeof(void*) * resource.GetGroupCount());
    if (!memory) return nullptr;
    GroupAnimator* animator = new (memory) GroupAnimator();
    animator->SetResource(device, accessor, block);
    animations.push_back(*animator);
    animator->Initialize(resource, groups, reinterpret_cast<Group**>(animator + 1), enabled);
    return animator;
}

// 0x11590a0 _ZN2nn4ui2d6Layout17BindAnimationAutoEPNS_3gfx6DeviceERKNS0_12AnimResourceE
bool Layout::BindAnimationAuto(gfx::Device* device, const AnimResource& resource) {
    if (!rootPane) return false;
    if (!resource.GetResourceBlock()) return false;
    AnimTransformBasic* animation = CreateAnimTransformBasic();
    if (!animation) return false;
    bool success = true;
    const u16 groupCount = resource.GetGroupCount();
    if (groupCount == 0) {
        const ResAnimationBlock* block = resource.GetResourceBlock();
        animation->SetResource(device, accessor, block, block->animContCount);
        rootPane->BindAnimation(animation, true, false);
    } else {
        const AnimationGroupRef* refs = resource.GetGroupArray();
        u16 count = 0;
        for (int i = 0; i < groupCount; ++i) {
            Group* group = groups->FindGroupByName(refs[i].name);
            if (!group) { success = false; continue; }
            count += resource.CalculateAnimationCount(group, resource.IsDescendingBind());
        }
        animation->SetResource(device, accessor, resource.GetResourceBlock(), count);
        for (int i = 0; i < groupCount; ++i) if (Group* group = groups->FindGroupByName(refs[i].name)) BindGroup(animation, group, false);
    }
    const u16 shareCount = resource.GetAnimationShareInfoCount();
    if (shareCount > 0) {
        const AnimationShareInfo* infos = resource.GetAnimationShareInfoArray();
        for (int i = 0; i < shareCount; ++i) {
            Pane* source = rootPane->FindPaneByName(infos[i].srcPaneName, true);
            if (!source) { success = false; continue; }
            AnimPaneTree tree(source, resource);
            if (!tree.IsEnabled()) continue;
            Group* group = groups->FindGroupByName(infos[i].targetGroupName);
            if (!group) { success = false; continue; }
            for (auto it = group->paneList.begin(); it != group->paneList.end(); ++it) {
                if (it->target == source) continue;
                if (groupCount > 0 && !IsIncludedAny(groups, resource.GetGroupArray(), groupCount, resource.IsDescendingBind(), it->target)) continue;
                tree.Bind(device, this, it->target, accessor);
            }
        }
    }
    return success;
}

// 0x1159a70 _ZN2nn4ui2d6Layout10CreatePaneEPNS0_11BuildResultEPNS_3gfx6DeviceEjPKvS8_RKNS0_11BuildArgSetE
Pane* Layout::CreatePane(BuildResult* result, gfx::Device* device, u32 kind, const void* block, const void* property, const BuildArgSet& args) {
    return g_PaneFactory->CreatePane(result, device, kind, block, property, args);
}

// 0x1159b00 _ZN2nn4ui2d6Layout16BuildPartsLayoutEPNS0_11BuildResultEPNS_3gfx6DeviceEPKcRKNS0_17PartsBuildDataSetERNS0_11BuildArgSetE
Layout* Layout::BuildPartsLayout(BuildResult* result, gfx::Device* device, const char* part, const PartsBuildDataSet& build, BuildArgSet& args) {
    const void* resource = GetLayoutResourceData(part);
    Layout* layout = CreatePartsLayout(part, build, args);
    layout->Build(result, device, resource, accessor, args, &build);
    return layout;
}

// 0x1159c30 _ZN2nn4ui2d16RenderTargetPoolC2EPv
RenderTargetPool::RenderTargetPool(void* memory) {
    captureMax = Layout::g_CaptureMax;
    captures = static_cast<CaptureEntry*>(memory);
    for (int i = 0; i < captureMax; ++i) new (&captures[i]) CaptureEntry();
    memory = static_cast<char*>(memory) + sizeof(CaptureEntry) * captureMax;
    vectorMax = Layout::g_VectorMax;
    vectors = static_cast<VectorEntry*>(memory);
    for (int i = 0; i < vectorMax; ++i) new (&vectors[i]) VectorEntry();
    memory = static_cast<char*>(memory) + sizeof(VectorEntry) * vectorMax;
    layoutMax = Layout::g_LayoutMax;
    layouts = static_cast<RenderTargetTextureLifetime*>(memory);
    for (int i = 0; i < layoutMax; ++i) new (&layouts[i]) RenderTargetTextureLifetime();
    captureCount = 0;
    vectorCount = 0;
    layoutCount = 0;
}

// 0x1159d90 _ZN2nn4ui2d27RenderTargetTextureLifetime17AddCaptureTextureEPKc
CaptureTexture* RenderTargetTextureLifetime::AddCaptureTexture(const char* name) {
    CaptureTexture* texture = Layout::NewObj<CaptureTexture, 16>(name);
    CaptureEntry* entry = &pool->captures[pool->captureCount++];
    entry->texture = texture; entry->resource = nullptr; entry->source.texture = nullptr; entry->source.paneName = nullptr;
    captures.push_back(*entry);
    return texture;
}

// 0x1159e40 _ZN2nn4ui2d27RenderTargetTextureLifetime16AddVectorTextureEPKc
VectorTexture* RenderTargetTextureLifetime::AddVectorTexture(const char* name) {
    VectorTexture* texture = Layout::NewObj<VectorTexture, 16>(name);
    VectorEntry* entry = &pool->vectors[pool->vectorCount++];
    entry->texture = texture;
    vectors.push_back(*entry);
    return texture;
}

inline CaptureEntry* RenderTargetTextureLifetime::FindCapture(const char* name) const {
    if (captures.count == 0) return nullptr;
    for (auto it = captures.begin(); it != captures.end();) {
        auto current = it++;
        if (strcmp(name, current->texture->name) == 0) return &*current;
    }
    return nullptr;
}
inline VectorTexture* RenderTargetTextureLifetime::FindVector(const char* name) const {
    if (vectors.count == 0) return nullptr;
    for (auto it = vectors.begin(); it != vectors.end();) {
        VectorTexture* texture = (it++)->texture;
        if (strcmp(name, texture->name) == 0) return texture;
    }
    return nullptr;
}
// A part may bring its own settings for the captured pane.
inline const ResCaptureTexture* RenderTargetTextureLifetime::FindPartsCapture(const char* paneName) const {
    if (!parts) return nullptr;
    const ResPartsProperty* property = parts->Find(paneName);
    if (!property || property->propertyOffset == 0) return nullptr;
    const char* block = parts->base + property->propertyOffset;
    if (!block || *reinterpret_cast<const u32*>(block) != '1tpc') return nullptr;
    return reinterpret_cast<const ResCaptureTexture*>(block + 0x54);
}
inline void RenderTargetTextureLifetime::SetResource(CaptureEntry* entry) {
    const ResCaptureTexture* resource = ui2d::FindCaptureTexture(captureResources, entry->texture->name);
    const char* paneName = reinterpret_cast<const char*>(captureResources) + resource->paneNameOffset;
    const ResCaptureTexture* own = FindPartsCapture(paneName);
    entry->resource = own ? own : resource;
    entry->source.paneName = paneName;
}

// 0x1159ef0 _ZN2nn4ui2d27RenderTargetTextureLifetime29AddCaptureTextureWithResourceEPKc
CaptureTexture* RenderTargetTextureLifetime::AddCaptureTextureWithResource(const char* name) {
    CaptureTexture* texture = Layout::NewObj<CaptureTexture, 16>(name);
    CaptureEntry* entry = &pool->captures[pool->captureCount];
    ++pool->captureCount;
    entry->texture = texture; entry->resource = nullptr; entry->source = CaptureEntry::Source();
    captures.push_back(*entry);
    SetResource(entry);
    return texture;
}

// 0x115a0a0 _ZN2nn4ui2d27RenderTargetTextureLifetime17AddCaptureTextureEPbPNS0_14CaptureTextureE
CaptureTexture* RenderTargetTextureLifetime::AddCaptureTexture(bool* created, CaptureTexture* source) {
    if (created) *created = false;
    CaptureTexture* texture = FindCaptureTexture(source->name);
    if (!texture) {
        texture = Layout::NewObj<CaptureTexture, 16>(source->name);
        const char* paneName = reinterpret_cast<const char*>(source->GetPane()) + 0xb0;
        CaptureEntry* entry = &pool->captures[pool->captureCount++];
        entry->texture = texture; entry->resource = nullptr; entry->source = CaptureEntry::Source{source, paneName};
        captures.push_back(*entry);
        texture->order = source->order;
        if (created) *created = true;
    }
    return texture;
}

// 0x115a1d0 _ZNK2nn4ui2d27RenderTargetTextureLifetime18FindCaptureTextureEPKc
CaptureTexture* RenderTargetTextureLifetime::FindCaptureTexture(const char* name) const {
    if (captures.count == 0) return nullptr;
    for (auto it = captures.begin(); it != captures.end();) {
        CaptureTexture* texture = (it++)->texture;
        if (strcmp(name, texture->name) == 0) return texture;
    }
    return nullptr;
}

// 0x115a240 _ZN2nn4ui2d27RenderTargetTextureLifetime16AddVectorTextureEPNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_13VectorTextureE
VectorTexture* RenderTargetTextureLifetime::AddVectorTexture(gfx::Device* device, Layout* owner, const VectorTexture* source) {
    VectorTexture* texture = Layout::NewObj<VectorTexture, 16>(source, device, owner);
    VectorEntry* entry = &pool->vectors[pool->vectorCount++];
    entry->texture = texture;
    vectors.push_back(*entry);
    return texture;
}

// 0x115a310 _ZN2nn4ui2d27RenderTargetTextureLifetime18SetCaptureResourceEPKc
void RenderTargetTextureLifetime::SetCaptureResource(const char* name) { SetResource(FindCapture(name)); }

// OPEN 0x115a450 _ZN2nn4ui2d27RenderTargetTextureLifetime23InitializeVectorTextureEPmPNS_3gfx6DeviceEPNS0_6LayoutEPNS0_16ResourceAccessorEPKc: x24 and x25 swapped
void RenderTargetTextureLifetime::InitializeVectorTexture(size_t* constantSize, gfx::Device* device, Layout* owner, ResourceAccessor* accessor, const char* name) {
    VectorTexture* texture = FindVector(name);
    const ResVectorTexture* resource = FindVectorTexture(vectorResources, name);
    const char* source = GetName(vectorResources, resource);
    char file[72];
    util::SNPrintf(file, sizeof file, "%s.bnvg", source);
    util::BinaryFileHeader* data = static_cast<util::BinaryFileHeader*>(accessor->GetResource('bnvg', file));
    if (!data->IsRelocated()) data->GetRelocationTable()->Relocate();
    texture->Initialize(constantSize, device, accessor, owner, resource, source, data);
}

// 0x1156c80 _ZN2nn4ui2d6Layout12SetAllocatorEPFPvmmS2_EPFvS2_S2_ES2_
void Layout::SetAllocator(AllocateFunction allocate, FreeFunction free, void* userData) { g_Allocate = allocate; g_Free = free; g_UserData = userData; }

// 0x1156cb0 _ZN2nn4ui2d6Layout14AllocateMemoryEmm
void* Layout::AllocateMemory(size_t size, size_t alignment) { return g_Allocate(size, alignment, g_UserData); }

// 0x1156cd0 _ZN2nn4ui2d6Layout14AllocateMemoryEm
void* Layout::AllocateMemory(size_t size) { return g_Allocate(size, 4, g_UserData); }

// 0x1156cf0 _ZN2nn4ui2d6Layout10FreeMemoryEPv
void Layout::FreeMemory(void* memory) { g_Free(memory, g_UserData); }

// 0x1156d10 _ZN2nn4ui2d6Layout23SetRenderTargetCapacityEiiii
void Layout::SetRenderTargetCapacity(int captures, int vectors, int layouts, int depth) { g_CaptureMax = captures; g_VectorMax = vectors; g_LayoutMax = layouts; g_DepthMax = depth; }

// 0x1157100 _ZNK2nn4ui2d17RenderTargetStack7IsValidEv
bool RenderTargetStack::IsValid() const { return pool != nullptr; }
inline size_t RenderTargetStack::GetMemorySize() {
    return sizeof(*stack) * Layout::g_DepthMax + sizeof(CaptureEntry) * Layout::g_CaptureMax + sizeof(VectorEntry) * Layout::g_VectorMax
        + sizeof(RenderTargetTextureLifetime) * Layout::g_LayoutMax + sizeof(*layouts) + sizeof(*pool);
}
inline void RenderTargetStack::Initialize() {
    RenderTargetTextureLifetime** list = static_cast<RenderTargetTextureLifetime**>(memory);
    const int max = Layout::g_DepthMax;
    depthMax = max;
    stack = list;
    char* rest = reinterpret_cast<char*>(list + max);
    memset(list, 0, sizeof(*list) * max);
    layouts = new (rest) util::IntrusiveList<RenderTargetTextureLifetime, 0>();
    pool = new (rest + sizeof(*layouts)) RenderTargetPool(rest + sizeof(*layouts) + sizeof(*pool));
}
inline void RenderTargetStack::Finalize() {
    if (RenderTargetPool* current = pool) {
        current->captures = nullptr; current->vectors = nullptr; current->layouts = nullptr;
        pool = nullptr;
    }
    layouts = nullptr; stack = nullptr; memory = nullptr;
}
inline void RenderTargetStack::AddLayout(Layout* layout, const PartsBuildDataSet* build) {
    RenderTargetTextureLifetime* entry = &pool->layouts[pool->layoutCount];
    ++pool->layoutCount;
    ++layoutCount;
    entry->SetUp(build, pool);
    entry->layout = layout;
    layouts->push_back(*entry);
    stack[depth - 1] = entry;
}
inline void RenderTargetStack::Push(Layout* layout, const PartsBuildDataSet* build) {
    ++depth;
    if (pool) AddLayout(layout, build);
}

// OPEN 0x1156f80 _ZN2nn4ui2d6Layout15BuildWithOptionEPNS0_11BuildResultEPNS_3gfx6DeviceEPNS0_16ResourceAccessorEPvS9_PKvRKNS0_11BuildOptionEb: order of the loads for the size of the stack buffer
bool Layout::BuildWithOption(BuildResult* result, gfx::Device* device, ResourceAccessor* accessor, void* controls, void* textures, const void* resource, const BuildOption& option, bool share) {
    BuildArgSet args;
    args.magnify.x = 1; args.magnify.y = 1;
    args.partsSize.width = 0; args.partsSize.height = 0;
    args.controls = controls; args.textures = textures;
    args.layout = nullptr; args.bodyLayout = this;
    for (int i = 0; i < 8; ++i) args.partsNames[i] = nullptr;
    args.partsDepth = 0; args.overrideDepth = -1;
    RenderTargetStack renderTargets(__builtin_alloca(RenderTargetStack::GetMemorySize()));
    args.renderTargets = &renderTargets;
    args.a8 = option.f19; args.c8 = option.f0; args.c9 = share; args.ca = option.f18;
    args.b0 = option.p8; args.b8 = option.p10;
    args.version = static_cast<const ResFileHeader*>(resource)->version;
    args.d0 = option.f1a; args.inAlignment = false;
    bool success = Build(result, device, resource, accessor, args, nullptr);
    if (renderTargets.pool) {
        renderTargets.InitializeTextures(device);
        renderTargets.Finalize();
    }
    return success;
}

// 0x1157250 _ZN2nn4ui2d6Layout13BuildWithNameEPNS0_11BuildResultEPNS_3gfx6DeviceEPNS0_16ResourceAccessorEPvS9_RKNS0_11BuildOptionEPKcb
bool Layout::BuildWithName(BuildResult* result, gfx::Device* device, ResourceAccessor* accessor, void* controls, void* textures, const BuildOption& option, const char* file, bool share) {
    const void* resource = accessor->GetResource('blyt', file);
    if (!resource) return false;
    return BuildWithOption(result, device, accessor, controls, textures, resource, option, share);
}

// OPEN 0x1157300 _ZN2nn4ui2d6Layout9BuildPaneEPNS0_11BuildResultEPNS_3gfx6DeviceEPKNS0_7ResPaneEPKNS0_17PartsBuildDataSetERNS0_11BuildArgSetERKNS0_11BuildResSetEj: same code, three blocks in another order
Pane* Layout::BuildPane(BuildResult* result, gfx::Device* device, const ResPane* block, const PartsBuildDataSet* parts, BuildArgSet& args, const BuildResSet& resources, u32 kind) {
    args.usage = 0; args.basicUsage = 0; args.materialUsage = 0;
    args.paneInfo = nullptr;
    Pane* pane = nullptr;
    const void* property = nullptr;
    if (parts) {
        if (rootPane) { if (const ResPartsProperty* own = parts->Find(block->name)) {
            property = own->propertyOffset ? parts->base + own->propertyOffset : nullptr;
            args.usage = own->usage; args.basicUsage = own->basicUsage; args.materialUsage = own->materialUsage;
            args.paneInfo = own->paneInfoOffset ? parts->base + own->paneInfoOffset : nullptr;
            if (own->extUserDataOffset != 0) args.extUserData = own->extUserDataOffset == 1 ? nullptr : parts->base + own->extUserDataOffset;
        }} else pane = parts->partsPane;
    } else if (!rootPane && args.c8) {
        ResParts root;
        static_cast<ResPane&>(root) = *block;
        root.block.kind = '1trp';
        root.propertyCount = 0; root.magnify.x = 1; root.magnify.y = 1;
        pane = CreatePane(result, device, '1trp', &root, nullptr, args);
        static_cast<Parts*>(pane)->layout = this;
    }
    if (!pane) pane = CreatePane(result, device, kind, block, property, args);
    if (pane) {
        if (!rootPane) rootPane = pane;
        if (args.parent) args.parent->AppendChild(pane);
        if (kind == '1trp') {
            const ResParts* source = static_cast<const ResParts*>(block);
            const BuildResSet* set = &resources;
            if (property) { source = static_cast<const ResParts*>(property); set = args.resources; }
            PartsBuildDataSet build;
            build.propertyCount = source->propertyCount;
            build.properties = reinterpret_cast<const ResPartsProperty*>(source + 1);
            build.base = reinterpret_cast<const char*>(source);
            build.partsPane = pane;
            build.resources = set;
            build.magnify.x = pane->size.width / block->size.width * source->magnify.x;
            build.magnify.y = pane->size.height / block->size.height * source->magnify.y;
            for (int i = 0; i < build.propertyCount && args.overrideDepth < 0; ++i) if (build.properties[i].name[0] != '\0') { args.overrideDepth = args.partsDepth; break; }
            args.partsNames[args.partsDepth] = reinterpret_cast<const char*>(pane) + 0xb0;
            ++args.partsDepth;
            const char* layoutName = reinterpret_cast<const char*>(source) + sizeof(ResPartsProperty) * source->propertyCount + sizeof(ResParts);
            if (Layout* layout = BuildPartsLayout(result, device, layoutName, build, args)) {
                static_cast<Parts*>(pane)->layout = layout;
                this->parts.push_back(*static_cast<Parts*>(pane));
            }
            --args.partsDepth;
            if (args.overrideDepth == 0) args.overrideDepth = -1;
        }
    }
    return pane;
}

inline const ResBlock* GetNext(const ResFileHeader* header, const ResBlock* current, int index) {
    if (index + 1 < header->blockCount) return reinterpret_cast<const ResBlock*>(reinterpret_cast<const char*>(current) + current->size);
    return nullptr;
}
inline const ResBlock* TakeExtUserData(const ResFileHeader* header, const ResBlock*& current, int& index) {
    if (index + 1 >= header->blockCount) return nullptr;
    const ResBlock* next = reinterpret_cast<const ResBlock*>(reinterpret_cast<const char*>(current) + current->size);
    if (next->kind != '1dsu') return nullptr;
    current = next; ++index;
    return next;
}

// OPEN 0x11576a0 _ZN2nn4ui2d12BuildContext4NextEPKNS0_13ResFileHeaderE: 2 words, one branch the other way round
void BuildContext::Next(const ResFileHeader* header) {
    const ResBlock* current = block;
    int i = index;
    kind = current->kind;
    switch (kind) {
    case '1tyl':
        args.partsSize.width = reinterpret_cast<const ResLayout*>(current)->partsSize.width;
        args.partsSize.height = reinterpret_cast<const ResLayout*>(current)->partsSize.height;
        extUserData = TakeExtUserData(header, current, i);
        break;
    case '1nap': case '1cip': case '1txt': case '1dnw': case '1dnb': case '1trp': case '1rcs': case '1ila': case '1tpc': case '1tnc':
        extUserData = TakeExtUserData(header, current, i);
        break;
    case '1lxt': resources.textures = current; break;
    case '1lnf': resources.fonts = current; break;
    case '1tam': resources.materials = current; break;
    case '1ips': resources.shapes = current; break;
    case '1ltc': resources.captures = reinterpret_cast<const ResCaptureTextureList*>(current); break;
    case '1lgv': resources.vectors = reinterpret_cast<const ResVectorTextureList*>(current); break;
    case '1sap': args.parent = lastPane; args.inAlignment = DynamicCast<CapturePane>(args.parent) != nullptr; break;
    case '1eap': args.inAlignment = false; lastPane = args.parent; args.parent = lastPane ? lastPane->parent : nullptr; break;
    case '1srg': ++groupNest; break;
    case '1erg': --groupNest; break;
    }
    nextIndex = i + 1;
    nextBlock = GetNext(header, current, i);
}

// 0x1156d50 _ZN2nn4ui2d6LayoutC2Ev

Layout::Layout() : rootPane(nullptr), groups(nullptr), name(nullptr), extUserData(nullptr), accessor(nullptr), renderTargets(nullptr) { size.width = 0; size.height = 0; }

// 0x1156d80 _ZN2nn4ui2d6LayoutD2Ev
// 0x1156da0 _ZN2nn4ui2d6LayoutD0Ev
Layout::~Layout() { NN_SDK_ASSERT(rootPane == nullptr); }


inline const ResPartsProperty* FindProperty(int count, const ResPartsProperty* properties, const char* name) {
    for (int i = 0; i < count; ++i) if (EqualsName(name, properties[i].name, 24)) return &properties[i];
    return nullptr;
}
inline void SetMachine(Pane* pane, int kind, StateMachine* machine) {
    PaneExtension extension; extension.kind = kind; extension.value = machine;
    pane->SetExtension(kind, &extension, sizeof extension);
}
inline bool VariableSet::SetValue(const char* name, float value) {
    Variable* variable = FindForWrite(name);
    ClampValue(&value, variable->minimum, variable->maximum);
    float previous = variable->value;
    if (value == previous) return false;
    variable->value = value;
    NotifyLayers(variable->name, variable);
    for (auto it = variable->observers.begin(); it != variable->observers.end(); ++it) NotifyVariable(&*it, previous, value);
    return true;
}

// OPEN 0x1157a90 _ZN2nn4ui2d6Layout17BuildStateMachineERKNS0_12BuildContextEPNS_3gfx6DeviceEPKNS0_17PartsBuildDataSetE: registers of the inlined property search
void Layout::BuildStateMachine(const BuildContext& context, gfx::Device* device, const PartsBuildDataSet* build) {
    const int kind = 0x13;
    PaneExtension* extension = rootPane->FindExtension(kind);
    if (extension && extension->value) return;
    StateMachine* machine = NewObj<StateMachine>();
    StateMachineBuilder builder = {device, this};
    builder.Build(machine, reinterpret_cast<ResStateMachine*>(const_cast<ResBlock*>(context.block)));
    SetMachine(rootPane, kind, machine);
    if (!build) return;
    VariableSet& variables = machine->variables;
    for (auto it = machine->layers.begin(); it != machine->layers.end(); ++it) {
        const char* name = it->name;
        const ResPartsProperty* property = FindProperty(build->propertyCount, build->properties, name);
        if (!property) continue;
        float value = *reinterpret_cast<const float*>(build->base + property->propertyOffset);
        if (!variables.Find(name)) continue;
        float previous = variables.Find(name)->value;
        if (variables.SetValue(name, value)) {
            float current = variables.Find(name)->value;
            if (machine->listener) machine->listener->OnChange(machine->name, name, previous, current);
        }
    }
}

// 0x1157d10 _ZN2nn4ui2d19StateMachineBuilder5BuildEPNS0_12StateMachineEPNS0_15ResStateMachineE
void StateMachineBuilder::Build(StateMachine* machine, ResStateMachine* resource) {
    Relocate(resource, reinterpret_cast<char*>(resource));
    machine->layout = layout; machine->name = resource->name;
    machine->pool.Initialize();
    machine->variables.machine = machine; machine->variables.pool = &machine->pool;
    machine->control = Layout::NewObj<MachineControl>(machine);
    for (int i = 0; i < resource->layerCount; ++i) machine->layers.push_back(*CreateLayer(&resource->layers[i]));
    for (int i = 0; i < resource->variableCount; ++i) machine->variables.Add(&resource->variables[i]);
    machine->SetUser(resource->user, resource->userCount);
}

// OPEN 0x115a9b0 _ZN2nn4ui2d9EventPool10InitializeEv: 11 words, five stores of the constructor in another order
void EventPool::Initialize() {
    events = Layout::NewArray<Event>(20);
    for (int i = 0; i < 20; ++i) unused.push_back(events[i]);
    for (auto it = used.begin(); it != used.end();) { auto current = it++; unused.push_back(*current); }
}

// 0x1158940 _ZN2nn4ui2d6Layout10CopyLayoutEPNS_3gfx6DeviceERKS1_PS1_PKcPNS0_17RenderTargetStackE
void Layout::CopyLayout(gfx::Device* device, const Layout& source, Layout* owner, const char* rootName, RenderTargetStack* stack) {
    rootPane = nullptr; groups = nullptr;
    size = source.size; name = source.name; extUserData = source.extUserData; accessor = source.accessor;
    renderTargets = nullptr;
    if (source.renderTargets && !stack->pool) stack->Initialize();
    stack->Push(this, nullptr);
    rootPane = ClonePaneTree(source.rootPane, source.rootPane->parent ? this : nullptr, device, this, stack);
    if (rootName) rootPane->SetName(rootName);
    groups = NewObj<GroupContainer>();
    auto& list = source.groups->groups;
    for (auto it = list.begin(); it != list.end(); ++it) groups->AppendGroup(NewObj<Group, const Group&>(*it, rootPane));
    if (owner) if (Parts* parts = DynamicCast<Parts>(rootPane)) owner->parts.push_back(*parts);
    if (stack->pool) CreateRenderTargetTextures(stack->GetCurrent());
    stack->Pop();
}

// 0x115a580 _ZNK2nn4ui2d17RenderTargetStack2AtEi
RenderTargetTextureLifetime* RenderTargetStack::At(int index) const { return stack[index]; }

// 0x115a590 _ZNK2nn4ui2d17RenderTargetStack6GetTopEv
int RenderTargetStack::GetTop() const { return depth - 1; }

// 0x115a5a0 _ZNK2nn4ui2d17RenderTargetStack7FromTopEi
RenderTargetTextureLifetime* RenderTargetStack::FromTop(int distance) const { 
 return At(depth - 1 - distance);
 }

inline void CreateControl(BuildContext& context, gfx::Device* device, Layout* layout) {
    ControlSource source(context.block, context.extUserData);
    static_cast<ControlCreator*>(context.args.controls)->CreateControl(device, layout, source);
}

// 0x1157e40 _ZN2nn4ui2d6Layout5BuildEPNS0_11BuildResultEPNS_3gfx6DeviceEPKvPNS0_16ResourceAccessorERKNS0_11BuildArgSetEPKNS0_17PartsBuildDataSetE
bool Layout::Build(BuildResult* result, gfx::Device* device, const void* resource, ResourceAccessor* resources, const BuildArgSet& args, const PartsBuildDataSet* build) {
    accessor = resources;
    BuildContext context;
    memset(&context, 0, sizeof context);
    context.resources.accessor = resources; context.resources.layout = this;
    BuildArgSet& own = context.args;
    if (build) { own.magnify = build->magnify; own.resources = build->resources; }
    else { own.magnify = util::Float2{1, 1}; own.resources = nullptr; }
    own.controls = args.controls; own.textures = args.textures; own.bodyLayout = args.bodyLayout;
    own.c8 = args.c8; own.c9 = args.c9; own.ca = args.ca;
    for (int i = 0; i < 8; ++i) own.partsNames[i] = args.partsNames[i];
    own.partsDepth = args.partsDepth; own.overrideDepth = args.overrideDepth;
    own.b0 = args.b0; own.b8 = args.b8; own.renderTargets = args.renderTargets; own.a8 = args.a8;
    own.d0 = args.d0; own.inAlignment = args.inAlignment;
    own.usage = 0; own.materialUsage = 0;
    own.partsSize = Size{0, 0};
    own.layout = this;
    own.parent = nullptr;
    const ResFileHeader* header = static_cast<const ResFileHeader*>(resource);
    own.version = header->version;
    own.ownResources = &context.resources;
    own.renderTargets->Push(this, build);
    context.block = reinterpret_cast<const ResBlock*>(static_cast<const char*>(resource) + header->headerSize);
    context.Next(header);
    for (;;) {
        switch (context.kind) {
        case '1tyl': {
            const ResLayout* layout = reinterpret_cast<const ResLayout*>(context.block);
            size.width = layout->size.width; size.height = layout->size.height;
            name = layout->name;
            extUserData = reinterpret_cast<const ResExtUserDataList*>(context.extUserData);
            break;
        }
        case '1ltc': case '1lgv': {
            RenderTargetStack* stack = own.renderTargets;
            if (!stack->pool) { stack->Initialize(); if (own.renderTargets->pool) own.renderTargets->AddLayout(this, build); }
            if (context.kind == '1ltc') own.renderTargets->At(own.renderTargets->GetTop())->SetCaptureResources(context.resources.captures);
            if (context.kind == '1lgv') own.renderTargets->At(own.renderTargets->GetTop())->SetVectorResources(context.resources.vectors);
            break;
        }
        case '1nap': case '1cip': case '1txt': case '1dnw': case '1dnb': case '1trp': case '1rcs': case '1ila': case '1tpc': {
            own.extUserData = context.extUserData;
            if (Pane* pane = BuildPane(result, device, reinterpret_cast<const ResPane*>(context.block), build, own, context.resources, context.kind)) context.lastPane = pane;
            break;
        }
        case '1prg':
            if (!groups) groups = NewObj<GroupContainer>();
            else if (context.groupNest == 1) groups->AppendGroup(NewObj<Group>(reinterpret_cast<const ResGroup*>(context.block), rootPane));
            break;
        case '1tnc':
            if (own.controls) CreateControl(context, device, this);
            break;
        case '1mts': BuildStateMachine(context, device, build); break;
        }
        if (!context.nextBlock) break;
        context.block = context.nextBlock; context.index = context.nextIndex;
        context.Next(header);
    }
    if (own.renderTargets->pool) CreateRenderTargetTextures(own.renderTargets->GetCurrent());
    own.renderTargets->Pop();
    return true;
}

#undef T
inline int CopyText(char* out, const char* source, int count) {
    const char* p = source; int length = 0;
    if (count > 0) { while (--count != 0 && *p) { *out++ = *p++; ++length; } *out = 0; }
    while (*p != 0) { ++p; ++length; } return length;
}
inline char* DuplicateName(const char* text, int limit) {
    int length = 0;
    while (length < limit && text[length]) ++length;
    char* copy = static_cast<char*>(Layout::AllocateMemory(length + 1));
    CopyText(copy, text, length + 1);
    return copy;
}
template <class T> inline void Relocated(T*& pointer, char* base) { const size_t offset = reinterpret_cast<size_t>(pointer); pointer = offset ? reinterpret_cast<T*>(base + offset) : nullptr; }

// 0x115a5c0 _ZN2nn4ui2d19StateMachineBuilder8RelocateEPNS0_15ResStateMachineEPc
void StateMachineBuilder::Relocate(ResStateMachine* resource, char* base) {
    if (resource->relocated) return;
    resource->relocated = 1;
    Relocated(resource->layers, base); Relocated(resource->variables, base); Relocated(resource->user, base);
    for (int i = 0; i < resource->variableCount; ++i) {
        ResVariable& variable = resource->variables[i];
        Relocated(variable.targets, base);
        for (int k = 0; k < variable.targetCount; ++k) Relocated(variable.targets[k].paneNames, base);
    }
    for (int i = 0; i < resource->layerCount; ++i) {
        ResLayer& layer = resource->layers[i];
        Relocated(layer.states, base);
        for (int k = 0; k < layer.stateCount; ++k) { ResState& state = layer.states[k]; Relocated(state.values, base); Relocated(state.names, base); }
        Relocated(layer.transitions, base);
        for (int k = 0; k < layer.transitionCount; ++k) {
            ResTransition& transition = layer.transitions[k];
            Relocated(transition.frames, base);
            for (int n = 0; n < transition.frameCount; ++n) Relocated(transition.frames[n].data, base);
            Relocated(transition.condition, base);
        }
    }
}

// 0x115a840 _ZN2nn4ui2d19StateMachineBuilder11CreateLayerEPKNS0_8ResLayerE
inline Layer* StateMachineBuilder::CreateLayer(const ResLayer* resource) {
    Layer* layer = Layout::NewObj<Layer>();
    CreateTracks(layer, resource);
    layer->Initialize(device, layout, resource->name);
    CreateStates(layer, resource);
    CreateTransitions(layer, resource);
    layer->mode = resource->mode;
    if (resource->paneName[0]) layer->pane = layout->rootPane->FindPaneByName(resource->paneName, true);
    layer->Start();
    return layer;
}

inline int GetTextureIndex(int kind) {
    switch (kind) { case 14: case 15: case 16: return 0; case 17: case 18: case 19: return 1; case 20: case 21: case 22: return 2; default: return -1; }
}
// OPEN 0x115aeb0 _ZN2nn4ui2d19StateMachineBuilder12CreateTracksEPNS0_5LayerEPKNS0_8ResLayerE: two loop counters are in each other's registers (4 words)
inline void StateMachineBuilder::CreateTracks(Layer* layer, const ResLayer* resource) {
    const ResState* state = resource->states;
    for (int i = 0; i < state->valueCount; ++i) {
        const ResStateValue& value = state->values[i];
        Track* track = Layout::NewObj<Track>();
        const int kind = value.kind;
        switch (kind) {
        case 13: { const u8 data[] = {0, 1, 2, 3}; track->Initialize(value.name, 13, 0, 1, 'CMLF', 4, data); break; }
        case 6: { const u8 data[] = {16}; track->Initialize(value.name, 6, 0, 0, 'CVLF', 1, data); break; }
        case 16: case 19: case 22: { const u8 data[] = {0, 1}; track->Initialize(value.name, kind, GetTextureIndex(value.kind), 1, 'STLF', 2, data); break; }
        case 1: { const u8 data[] = {0, 1, 2}; track->Initialize(value.name, 1, 0, 0, 'APLF', 3, data); break; }
        case 4: { const u8 data[] = {8, 9}; track->Initialize(value.name, 4, 0, 0, 'APLF', 2, data); break; }
        case 5: { const u8 data[] = {0}; track->Initialize(value.name, 5, 0, 0, 'IVLF', 1, data); break; }
        case 10: { const u8 data[] = {0, 0}; track->Initialize(value.name, 10, 0, 0, 'TMLF', 2, data); break; }
        case 9: { const u8 data[] = {2}; track->Initialize(value.name, 9, 0, 0, 'TMLF', 1, data); break; }
        case 8: { const u8 data[] = {3, 4}; track->Initialize(value.name, 8, 0, 0, 'TMLF', 2, data); break; }
        case 14: case 17: case 20: { const u8 data[] = {3, 4}; track->Initialize(value.name, kind, GetTextureIndex(value.kind), 1, 'STLF', 2, data); break; }
        case 11: { const u8 data[] = {0, 4}; track->Initialize(value.name, 11, 0, 0, 'SPLF', 2, data); break; }
        case 26: { const void* names = &state->names[i]; const u8 data[] = {0, 0, 0, 0}; track->Initialize(value.name, 26, 0, 4, 'MSPF', 4, data); track->p30 = names; break; }
        case 12: { const u8 data[] = {4, 5, 6, 7}; track->Initialize(value.name, 12, 0, 1, 'CMLF', 4, data); break; }
        case 15: case 18: case 21: { const u8 data[] = {2}; track->Initialize(value.name, kind, GetTextureIndex(value.kind), 1, 'STLF', 1, data); break; }
        case 2: { const u8 data[] = {6, 7}; track->Initialize(value.name, 2, 0, 0, 'APLF', 2, data); break; }
        case 3: { const u8 data[] = {3, 4, 5}; track->Initialize(value.name, 3, 0, 0, 'APLF', 3, data); break; }
        case 27: { const u8 data[] = {0}; track->Initialize(value.name, 27, 0, 0, 'APLF', 0, data); break; }
        case 25: { const u8 data[] = {0}; track->Initialize(value.name, 25, 0, 3, 'AMSF', 1, data); break; }
        case 0: { const u8 data[] = {0}; track->Initialize(value.name, 0, 0, 0, 'APLF', 1, data); break; }
        default: return;
        }
        layer->tracks.push_back(*track);
    }
}

// 0x115b280 _ZN2nn4ui2d5Layer10InitializeEPNS_3gfx6DeviceEPNS0_6LayoutEPKc
inline void Layer::Initialize(gfx::Device* device, Layout* owner, const char* text) {
    if (!HasPanes(owner)) return;
    noAnimation = HasTrack(27);
    layout = owner;
    name = DuplicateName(text, 32);
    binder.Initialize(owner, tracks);
    state = nullptr;
    ClearFlags();
    CreateTrackValues(&values, tracks);
}

// 0x115b5d0 _ZN2nn4ui2d19StateMachineBuilder12CreateStatesEPNS0_5LayerEPKNS0_8ResLayerE
inline void StateMachineBuilder::CreateStates(Layer* layer, const ResLayer* resource) {
    for (int i = 0; i < resource->stateCount; ++i) {
        const ResState& source = resource->states[i];
        State* state = Layout::NewObj<State>();
        state->Initialize(source.name, layer->tracks);
        for (int k = 0; k < source.valueCount; ++k) {
            const ResStateValue& value = source.values[k];
            float values[4]; values[0] = value.values[0]; values[1] = value.values[1]; values[2] = value.values[2]; values[3] = value.values[3];
            int at = 0;
            for (auto it = state->values.begin(); it != state->values.end(); ++it, ++at) if (at == k) it->Set(values);
        }
        layer->states.push_back(*state);
    }
}

// OPEN 0x115b800 _ZN2nn4ui2d19StateMachineBuilder17CreateTransitionsEPNS0_5LayerEPKNS0_8ResLayerE: two pointers are in each other's registers (17 words)
inline void StateMachineBuilder::CreateTransitions(Layer* layer, const ResLayer* resource) {
    for (int i = 0; i < resource->transitionCount; ++i) {
        const ResTransition& source = resource->transitions[i];
        Transition* transition = Layout::NewObj<Transition>();
        transition->Initialize(source.from, source.to, source.name, source.b10 == 1, source.b11 == 1, source.b13 == 1);
        Transition::Curves* curves = Layout::NewObj<Transition::Curves>();
        transition->curves = curves;
        curves->p0 = source.p8;
        curves->count = source.frameCount;
        curves->frames = Layout::NewArray<Transition::Frame>(curves->count);
        for (int k = 0; k < source.frameCount; ++k) {
            const ResFrame& from = source.frames[k];
            Transition::Frame& frame = curves->frames[k];
            frame.Set(from.p20, from.p24, from.b2c, from.p28); frame.Create(from.count);
            for (int n = 0; n < from.count; ++n) {
                Transition::Key* key = frame.GetKey(n);
                const ResKey& value = from.data[n];
                key->a = value.frame; key->b = 1.0f; key->c = value.b8; key->d = value.p4; key->linked = value.hasLink != 0;
                if (key->linked) { key->link = value.link; key->kind = value.hasLink; key->names[0] = value.names[0]; key->names[1] = value.names[1]; key->names[2] = value.names[2]; }
                else { key->values[0] = value.values[0]; key->values[1] = value.values[1]; key->values[2] = value.values[2]; key->values[3] = value.values[3]; }
            }
        }
        layer->transitions.push_back(*transition);
        CreateCondition(transition, resource, &source);
    }
}

// 0x115bc20 _ZN2nn4ui2d5Layer5StartEv
void Layer::Start() {
    State* first = &*states.begin();
    if (FindState("In")) first = FindState("In");
    state = first;
    SetState(first);
    ClearFlags();
    void* memory = binder.ReleaseResource();
    if (memory && !noAnimation) Layout::FreeMemory(memory);
    p80 = nullptr;
}

// 0x115bd00 _ZN2nn4ui2d5Track10InitializeEPKciiijiPKh
inline void Track::Initialize(const char* text, int newKind, int newIndex, int newType, u32 signature, int size, const u8* data) {
    name = DuplicateName(text, 32);
    kind = newKind; index = newIndex; type = newType; count = 1;
    items = Layout::NewObj<Item>();
    items->signature = signature; items->count = size;
    items->data = Layout::NewArray<u8>(size);
    for (int i = 0; i < size; ++i) items->data[i] = data[i];
}

// 0x115c1a0 _ZN2nn4ui2d17CreateTrackValuesEPNS0_14TrackValueListERKNS_4util13IntrusiveListINS0_5TrackELi0EEE
inline void CreateTrackValues(TrackValueList* values, const util::IntrusiveList<Track, 0>& tracks) {
    for (auto it = tracks.begin(); it != tracks.end(); ++it) {
        TrackValues* value = Layout::NewObj<TrackValues>();
        const int count = it->count;
        value->count = count;
        value->items = Layout::NewArray<TrackValues::Item>(count);
        for (int i = 0; i < value->count; ++i) {
            const int size = it->items[i].count;
            value->items[i].count = size;
            value->items[i].values = Layout::NewArray<float>(size);
        }
        values->push_back(*value);
    }
}

// 0x115c380 _ZN2nn4ui2d5State10InitializeEPKcRKNS_4util13IntrusiveListINS0_5TrackELi0EEE
inline void State::Initialize(const char* text, const util::IntrusiveList<Track, 0>& tracks) { name = DuplicateName(text, 32); CreateTrackValues(&values, tracks); }

// 0x115c620 _ZN2nn4ui2d10Transition10InitializeEPKcS3_S3_bbb
inline void Transition::Initialize(const char* newFrom, const char* newTo, const char* newName, bool new28, bool new29, bool new2a) {
    from = DuplicateName(newFrom, 32); to = DuplicateName(newTo, 32); name = DuplicateName(newName, 32);
    b28 = new28; b29 = new29; b2a = new2a;
}

// 0x115cd90 _ZN2nn4ui2d19StateMachineBuilder15CreateConditionEPNS0_10TransitionEPKNS0_8ResLayerEPKNS0_13ResTransitionE
inline void StateMachineBuilder::CreateCondition(Transition* transition, const ResLayer* layer, const ResTransition* resource) {
    switch (resource->conditionKind) {
    case 0: transition->SetCondition(Layout::NewObj<Condition0>()); break;
    case 1: { Condition1* condition = Layout::NewObj<Condition1>(); condition->layer = layer; transition->SetCondition(condition); break; }
    case 2: { Condition2* condition = Layout::NewObj<Condition2>(); condition->layer = layer; transition->SetCondition(condition); break; }
    case 3: transition->SetCondition(Layout::NewObj<Condition3>()); break;
    case 4: {
        ConditionNames* condition = Layout::NewObj<ConditionNames>();
        condition->kind = 5; condition->second = resource->from; condition->first = layer;
        transition->SetCondition(condition); break;
    }
    case 5: {
        ConditionNames* condition = Layout::NewObj<ConditionNames>();
        const ResCondition* names = resource->condition;
        condition->kind = 5; condition->resource = names; condition->first = names->first; condition->second = names->second;
        transition->SetCondition(condition); break;
    }
    case 6: {
        ConditionVariable* condition = Layout::NewObj<ConditionVariable>();
        const ResCondition* source = resource->condition;
        util::Strlcpy(condition->name, source->variable, 25);
        condition->compare = resource->conditionOperator; condition->changed = 1;
        condition->SetValue(source->value);
        transition->SetCondition(condition); break;
    }
    case 7: transition->SetCondition(Layout::NewObj<ConditionTarget>(layer, resource->to)); break;
    case 8: transition->SetCondition(Layout::NewObj<Condition8>()); break;
    }
}
} }
