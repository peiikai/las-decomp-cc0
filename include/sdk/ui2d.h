// nn::ui2d, the layout library: panes, layouts and their animations. Offsets are certain, most member names are guesses.
#pragma once
#include <arm_neon.h>
#include "sdk/base.h"

namespace nn { namespace gfx {
class Device; class Texture; struct ColorTargetView; struct ViewportScissorState; struct Vector4;
struct TextureSubresource { void SetDefault(); u16 mipLevel; int arrayIndex; };           // 0x113e250
struct TextureCopyRegion {                                                 // 0x24 bytes; names after the public SDK documents
    void SetDefault();                                                     // 0x113e260
    void SetOffset(int u, int v) { offsetU = u; offsetV = v; }
    void SetSize(int w, int h) { width = w; height = h; }
    int offsetU, offsetV, offsetW, width, height, depth; u16 mipLevel; int arrayStart, arrayLength;
};
class CommandBuffer {
public:
    void ClearColor(ColorTargetView* view, float r, float g, float b, float a, const void* range);      // 0x113f7a0
    void ClearColor(ColorTargetView* view, const float* color, const void* range);      // 0x113f7d0
    void SetRenderTargets(int count, const ColorTargetView* const* views, const void* depth);           // 0x113ee90
    void SetViewportScissorState(const ViewportScissorState* state);       // 0x113ef90
    void SetConstantBuffer(int slot, int stage, const void* address, size_t size);                       // 0x113fe40
    void DrawIndexed(int primitive, int indexFormat, const void* indices, int count, int base);          // 0x113ea20
    void SetBlendState(const void* state);                                 // 0x113ec40, a guess
    void FlushMemory(int access); void InvalidateMemory(int access);       // 0x113fb20, 0x113fb50
    void ClearDepthStencil(const void* view, float depth, int stencil, int mode, const void* range);     // 0x113f9e0
    void SetDepthStencilState(const void* state);                          // 0x113ecf0, a guess
    void SetVertexBuffer(int index, const void* address, long stride, size_t size);                 // 0x113ef40
    void SetTextureAndSampler(int slot, int stage, const void* texture, const void* sampler);           // 0x113fdc0
    void BlitImage(Texture* target, const TextureCopyRegion& to, const Texture* source, const TextureCopyRegion& from, int flags);     // 0x113f5f0
    void Resolve(Texture* target, int mipLevel, int arrayIndex, const ColorTargetView* source, const void* region);      // 0x113fb00
    UNKNOWN(0, 0xb8); struct NVNcommandBuffer* native;
};
class Texture { public: void* p0; struct NVNtexture* native; };
class Buffer { public: void GetGpuAddress(void* out) const; UNKNOWN(0, 0x48); };           // 0x113e5b0
} }
namespace nn { namespace ui2d {
using font::DynamicCast;
class Pane; class Layout; struct DrawInfo; class Material; class GroupContainer; class ControlCreator; class TextureInfo; class GraphicsResource; class Group;
struct PaneExtension { int kind; void* value; };
struct ResExtUserDataList; struct BuildArgSet; struct BuildContext; struct BuildResSet; struct BuildResult; struct PartsBuildDataSet; struct ResPane;
struct CalculateContext; struct RenderTargetTextureLifetime;

inline bool EqualsName(const char* a, const char* b, int length) {           // names are 24 bytes and need no zero at the end
    for (int i = 0; i < length; ++i) {
        if (a[i] != b[i]) return false;
        if (a[i] == '\0') return true;
    }
    return true;
}

struct Size { float width, height; };
struct TextureSize { TextureSize() {} TextureSize(const TextureSize& o) : width(o.width), height(o.height) {} u16 width, height; };
struct BuildResult { size_t memorySize, bufferMemorySize; };
struct Matrix34 { float m[3][4]; };
struct Matrix44x { float32x4_t m[4]; };
struct Matrix34x { typedef float Row __attribute__((ext_vector_type(4))); Row m[3]; };
struct GpuAddress { GpuAddress() : address(0), p8(0) {} void Offset(long n) { address += n; } u64 address, p8; };
} namespace gfx { namespace detail { class MemoryPool; } } namespace font { class RectDrawer; } namespace ui2d {
class GraphicsResource { public: typedef bool (*RegisterSampler)(u64* slot, const void* sampler, void* user);
    void Initialize(gfx::Device* device, int charCountMax, gfx::detail::MemoryPool* pool, long offset, size_t size, font::RectDrawer* drawer, float lodBias);      // 0x1152560, a guess
    void Finalize(gfx::Device* device); void RegisterSamplers(RegisterSampler callback, void* user);      // 0x11537f0, 0x1153c60, guesses
    UNKNOWN(0, 0x68); size_t constantBufferAlignment, vertexBufferAlignment, indexBufferAlignment; UNKNOWN(80, 0x248); GpuAddress quadIndices; };
struct ViewportInfo { void SetDefault(); ViewportInfo() : x(0.0f), y(0.0f), width(0.0f), height(0.0f), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr) {} float x, y, width, height; void *p10, *p18, *p20, *p28; };      // 0x30 bytes, the second half is not known
struct ScissorInfo { void SetDefault(); ScissorInfo() : x(0), y(0), width(0), height(0), p10(nullptr), p18(nullptr) {} int x, y, width, height; void *p10, *p18; };
void SetViewport(ViewportInfo* viewport, ScissorInfo* scissor, float width, float height);             // 0x1174fc0, a guess
struct ConstantBuffer {                                                    // memory for shader constants, given out one after the other; font::GpuBuffer?
    size_t Allocate(size_t size, size_t alignment) {
        const size_t aligned = (size + alignment - 1) & ~(alignment - 1);
        if (isAtomic) return __atomic_fetch_add(sharedOffset, aligned, __ATOMIC_ACQ_REL);
        const size_t old = offset; offset += aligned; return old;
    }
    size_t AllocateFromEnd(size_t n) { size_t end; if (isAtomic) { end = __atomic_add_fetch(sharedEndOffset, n, __ATOMIC_ACQ_REL); } else { endOffset += n; end = endOffset; } return size - end; }      // for what only lives in one frame
    struct { u32 isAtomic : 1, countsOnly : 1, bits0 : 30; }; UNKNOWN(4, 8); gfx::Buffer* buffers;          // 8, countsOnly is a guess: set while the size needed is measured
    GpuAddress* addresses; size_t size; UNKNOWN(20, 0x30); int current;                 // 0x10, 0x30
    u8* mapped;                                                            // 0x38
    union { size_t offset; size_t* sharedOffset; }; union { size_t endOffset; size_t* sharedEndOffset; };      // 0x40, 0x48
};
struct DrawInfo {
    void SetLayout(Layout* layout);                                        // 0x1151f90
    void ResetGraphicsState();                                             // 0x1151fb0
    NN_RUNTIME_TYPEINFO_ROOT()
    DrawInfo(); virtual ~DrawInfo();                                       // 0x1151ea0, 0x1152240
    Matrix44x projection;                                                  // 0x10
    Matrix34x view, matrix;                                                 // 0x50, 0x80
    util::Float2 locationScale;                                            // 0xb0
    GraphicsResource* graphics;                                            // 0xb8
    Layout* layout;                                                        // 0xc0
    void ResetVertexState();                                               // 0x1151fc0, a guess
    void SetProjection(const Matrix44x& matrix); void CopyProjection(void* out) const; void CopyView(void* out);     // 0x1152090, 0x11521d0, 0x11521f0, guesses
    void ResetLoadState() { p188 = 0; p18a = 0; }
    bool RecordShader(const struct ShaderInfo* shader, u16 variation);     // 0x1152100, a guess
    void LoadDepthState(gfx::CommandBuffer& commands);                     // 0x1152140, a guess
    void LoadVertexState(gfx::CommandBuffer& commands);                    // 0x11520e0, a guess
    gfx::ColorTargetView* GetColorTarget() const { return colorTarget; }
    const ViewportInfo& GetViewport() const { return viewport; }
    const ScissorInfo& GetScissor() const { return scissor; }
    typedef bool (*CopyCallback)(gfx::CommandBuffer& commands, gfx::ColorTargetView* to, const long* toSlot, const long* fromSlot, gfx::ViewportScissorState* state, const Pane* pane, void* user);
    ConstantBuffer* constants; ConstantBuffer* vertices; const gfx::Texture* frameBuffer; int frameBufferWidth, frameBufferHeight; UNKNOWN(e8, 0xf8);
    gfx::ColorTargetView* colorTarget; ViewportInfo viewport; ScissorInfo scissor;                      // 0xf8, 0x100, 0x130
    const void *resetTexture, *resetDepthState, *resetRasterizerState;       // 0x150, 0x158, 0x160, guesses
    void (*drawCallback)(DrawInfo& info, Pane* pane, void* user); void* drawUser; CopyCallback copyCallback; void* copyUser; union { struct __attribute__((packed)) { u16 p188; u8 p18a; }; u8 texGenSources[3]; }; u8 matrixLoaded, stateLoaded; union { struct { u8 blendFlags : 4, bits18d : 4; }; s8 textureCount; }; u8 calculateLocation : 1, calculateHidden : 1, calculateTransparent : 1, originLowerLeft : 1, bit4 : 4;
    const struct ShaderInfo* recordedShader; u16 recordedVariation;          // 0x190, 0x198
};
struct CalculateContext {                                                  // 0x28 bytes
    CalculateContext(const DrawInfo& info, Layout* layout);                // 0x1168aa0
    void* resource; const Matrix34x* matrix; util::Float2 locationScale;                     // 0, 8, 0x10
    float alpha; bool location, calculateHidden, calculateTransparent, influenced;   // 0x18
    Layout* layout;                                                        // 0x20
};
struct Rect { Rect() : left(0.0f), top(0.0f), right(0.0f), bottom(0.0f) {} Rect(const Rect& o) : left(o.left), top(o.top), right(o.right), bottom(o.bottom) {} float left, top, right, bottom; };

class AnimResource {
public:
    AnimResource() : file(nullptr), block(nullptr), tag(nullptr), share(nullptr) {}
    explicit AnimResource(const void* file) { Set(file); }
    void Set(const void* file);                                            // 0x114eeb0
    u16 GetGroupCount() const;                                             // 0x114efd0
    const struct AnimationGroupRef* GetGroupArray() const;                 // 0x114eff0
    bool IsDescendingBind() const;                                         // 0x114f010
    u16 GetAnimationShareInfoCount() const;                                // 0x114f030
    const struct AnimationShareInfo* GetAnimationShareInfoArray() const;   // 0x114f050
    u16 CalculateAnimationCount(Group* group, bool descending) const;      // 0x114f070
    const struct ResAnimationBlock* GetResourceBlock() const { return block; }

    const void* file; const ResAnimationBlock* block; const struct ResAnimationTagBlock* tag; const struct ResAnimationShareBlock* share;
};
struct AnimationGroupRef { char name[33]; u8 flag; u8 padding[2]; };
class Group; class Pane; class Layout; class ResourceAccessor; class AnimTransformBasic;
void BindGroup(AnimTransformBasic* animation, Group* group, bool enabled);                    // 0x11741d0
bool IsIncluded(const Pane* pane, Group* group, bool descending);
class AnimPaneTree {                                                       // copies the animation of one pane to others
public:
    AnimPaneTree(Pane* pane, const class AnimResource& resource);          // 0x114f160
    AnimTransformBasic* Bind(gfx::Device* device, Layout* layout, Pane* pane, ResourceAccessor* accessor) const;           // 0x114f340
    bool IsEnabled() const { return linkCount > 0; }
    void Initialize(Pane* pane, const AnimResource& resource);             // 0x114f190, a guess
    AnimResource resource; const struct ResAnimationContent* paneContent; const ResAnimationContent* materialContents[9]; u16 linkCount; u8 materialCount;       // 0x20, 0x28, 0x70, 0x72
};
struct AnimationShareInfo { char srcPaneName[25]; char targetGroupName[27]; };
struct ResAnimationTarget { u8 index, target, curveType, padding; u16 keyCount, p6; u32 keysOffset; template <class T> const T* GetKeys() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + keysOffset); } };
struct ResAnimationInfo { u32 kind; u8 count, padding[3]; const u32* GetOffsets() const { return reinterpret_cast<const u32*>(this + 1); } };
struct ResAnimationContent {                                               // what is animated on one pane, one material or one value
    enum Type { Type_Pane, Type_Material, Type_UserData, Type_3, Type_4 };
    bool HasTargetName() const { return type == Type_4 || type == Type_UserData; }
    const char* GetTargetName() const {
        if (!HasTargetName()) return nullptr;
        const u32* names = reinterpret_cast<const u32*>(reinterpret_cast<const char*>(this) + offsets[1]);
        return reinterpret_cast<const char*>(names) + names[0];
    }
    const u32* GetInfoOffsets() const { return reinterpret_cast<const u32*>(reinterpret_cast<const char*>(this) + (HasTargetName() ? offsets[0] : 0x20)); }
    char name[28]; u8 count, type; u8 padding[2]; u32 offsets[2];   // 0x1c; the offsets begin at 0x20, or where the first one says
};
struct ResAnimationBlock {
    const u32* GetFileOffsets() const { return reinterpret_cast<const u32*>(this + 1); }
    const u32* GetContentOffsets() const { return reinterpret_cast<const u32*>(reinterpret_cast<const char*>(this) + animContOffsetsOffset); }
    const ResAnimationContent* GetContent(u32 offset) const { return reinterpret_cast<const ResAnimationContent*>(reinterpret_cast<const char*>(this) + offset); }
    u32 kind, size; u16 frameSize; u8 isLooped, padding; u16 fileCount, animContCount; u32 animContOffsetsOffset;
};

class ResourceAccessor;

struct ResExtUserData;
struct AnimTransform { NN_RUNTIME_TYPEINFO_ROOT_STATIC() };
// Table 0x1c5e7e8, 0x40 bytes.
class AnimTransformBasic {
public:
    AnimTransformBasic();                                                  // 0x114c980
    NN_RUNTIME_TYPEINFO(AnimTransform)
    virtual ~AnimTransformBasic();                                         // 8
    virtual void SetFrame(float value) { frame = value; }                  // 0x18
    virtual void SetEnabled(bool value);                                   // 0x20, 0x114c930
    virtual void Animate();                                                // 0x28
    virtual void AnimatePane(Pane* pane); virtual void AnimateMaterial(Material* material);      // 0x30, 0x38
    virtual void SetResource(gfx::Device* device, ResourceAccessor* accessor, const ResAnimationBlock* block);           // 0x40
    virtual void SetResource(gfx::Device* device, ResourceAccessor* accessor, const ResAnimationBlock* block, u16 bindCount);   // 0x48
    virtual void BindPane(Pane* pane, bool recursive);                     // 0x50
    virtual void BindGroup(Group* group);                                  // 0x58
    virtual void BindMaterial(Material* material);                         // 0x60
    virtual void BindPaneAs(Pane* pane, Pane* source);                     // 0x68, a guess: what the animation holds for source is bound to pane
    virtual void UnbindPane(Pane* pane);                                   // 0x70
    virtual void UnbindGroup(Group* group); virtual void UnbindMaterial(Material* material);
    virtual void UnbindAll();                                              // 0x88
    virtual void ClearResource();                                          // 0x90, a guess
    virtual void AnimatePaneContent(Pane* pane, const ResAnimationContent* content);         // 0x98, these names are guesses
    virtual void AnimateMaterialContent(Material* material, const ResAnimationContent* content);                       // 0xa0
    virtual void AnimateUserData(ResExtUserData* data, const ResAnimationContent* content);  // 0xa8
    virtual void AnimatePaneExtension(Pane* pane, const ResAnimationContent* content);       // 0xb0
    u16 GetFrameMax() const; bool IsLooped() const; bool IsEmpty() const;   // 0x114c910, 0x114c940, 0x114c960, guesses
    bool BindMaterialContent(Material* material, const ResAnimationContent* content);        // 0x114cd30, a guess
    bool AddBind(const void* target, const ResAnimationContent* content) {
        if (bindCount >= bindCapacity) return false;
        BindInfo* bind = &binds[bindCount++];
        bind->target = const_cast<void*>(target); bind->content = content;
        return true;
    }
    void RemoveBind(int i) {
        if (i + 1 < bindCount) binds[i] = binds[bindCount - 1];
        --bindCount;
    }
    util::IntrusiveListNode link;   // 8
    const ResAnimationBlock* resource;   // 0x18
    float frame;                    // 0x20
    bool enabled;                   // 0x24
    void** textures;                // 0x28
    struct BindInfo { BindInfo() : target(nullptr), content(nullptr) {} void* target; const ResAnimationContent* content; }* binds;   // 0x30
    u16 bindCount, bindCapacity;    // 0x38
};

struct PaneLink { util::IntrusiveListNode link; Pane* target; };

struct ResGroup { u32 kind, size; char name[34]; u16 paneCount; char paneNames[1][24]; };
class Group {                                                              // table 0x1c84b38, 0x38 bytes
public:
    Group(const ResGroup* resource, Pane* root);                           // 0x115e090
    Group();                                                               // 0x115e060
    Group(const Group& other, Pane* root);                                 // 0x115e1b0
    virtual ~Group();
    void AppendPane(Pane* pane);                                           // 0x115e160
    util::IntrusiveList<PaneLink, 0>& GetPaneList() { return paneList; }
    util::IntrusiveListNode link;   // 8
    util::IntrusiveList<PaneLink, 0> paneList;   // 0x18
    const char* name;               // 0x28
    bool userAllocated;             // 0x30
};

class GroupContainer {
public:
    GroupContainer() {}
    ~GroupContainer();                                                     // 0x115e3a0
    void AppendGroup(Group* group);                                        // 0x115e440
    Group* FindGroupByName(const char* name) const;                              // 0x115e460
    util::IntrusiveList<Group, 8>& GetGroupList() { return groups; }
    util::IntrusiveList<Group, 8> groups;
};

class PaneBase {                                                           // table 0x1c84df0
public:
    PaneBase();                                                            // 0x1165670
    virtual ~PaneBase();
    util::IntrusiveListNode link;                // 8
};
class Pane : public PaneBase {
public:
    Pane(const Pane& other) { Copy(other, nullptr, nullptr, nullptr); }
    Pane(const Pane& other, gfx::Device* device, class Layout* layout, const struct RenderTargetStack* stack) { Copy(other, device, layout, stack); }
    void Copy(const Pane& other, gfx::Device* device, class Layout* layout, const struct RenderTargetStack* stack);       // 0x1166520, a guess
    Pane(const ResPane* block, const BuildArgSet& args);                   // 0x11656b0
    Pane(BuildResult* result, gfx::Device* device, const ResPane* block, const BuildArgSet& args);                   // 0x1165da0
    virtual ~Pane();
    NN_RUNTIME_TYPEINFO_ROOT()
    virtual void Finalize(gfx::Device* device);                            // 0x18
    virtual util::Unorm8x4 GetVertexColor(int index) const;                // 0x20
    virtual void SetVertexColor(int index, const util::Unorm8x4& color);   // 0x28
    virtual u8 GetVertexColorElement(int index) const;                     // 0x30
    virtual void SetVertexColorElement(int index, u8 value);               // 0x38
    virtual u8 GetColorElement(int index) const;                           // 0x40
    virtual void SetColorElement(int index, u8 value);                     // 0x48
    virtual u8 GetMaterialCount() const;                                   // 0x50
    virtual Material* GetMaterial(int index) const;                        // 0x58
    virtual Pane* FindPaneByName(const char* name, bool recursive);        // 0x60
    virtual const Pane* FindPaneByName(const char* name, bool recursive) const;           // 0x68
    virtual Material* FindMaterialByName(const char* name, bool recursive);               // 0x70
    virtual const Material* FindMaterialByName(const char* name, bool recursive) const;   // 0x78
    virtual void BindAnimation(AnimTransformBasic* animation, bool recursive, bool enable);    // 0x80
    virtual void UnbindAnimation(AnimTransformBasic* animation, bool recursive);          // 0x88
    virtual void UnbindAnimationSelf(AnimTransformBasic* animation);       // 0x90
    virtual void Calculate(DrawInfo& info, CalculateContext& context, bool force);        // 0x98
    virtual void Draw(DrawInfo& info, gfx::CommandBuffer& commands);       // 0xa0
    virtual void DrawSelf(DrawInfo& info, gfx::CommandBuffer& commands);   // 0xa8
    virtual void Vb0(gfx::CommandBuffer& commands);
    virtual void LoadMatrix(DrawInfo& info);                               // 0xb8
    virtual Pane* FindPaneByNameRecursive(const char* name);               // 0xc0
    virtual const Pane* FindPaneByNameRecursive(const char* name) const;   // 0xc8
    virtual Material* FindMaterialByNameRecursive(const char* name);       // 0xd0
    virtual const Material* FindMaterialByNameRecursive(const char* name) const;   // 0xd8
    void CalculateGlobalMatrix(CalculateContext& context, bool force);     // 0x1168270
    void SetName(const char* name);                                        // 0x1165dd0, a guess
    PaneExtension* FindExtension(int kind) const;                          // 0x11668d0, a guess
    PaneExtension* GetExtensionData(int kind);                             // 0x11662a0, a guess
    void SetExtension(int kind, const void* data, int size);               // 0x1166320, a guess
    void AppendChild(Pane* child);                                         // 0x1166ca0
    void AppendChildAfter(Pane* position, Pane* child);                    // 0x1166ce0, a guess
    void RemoveChild(Pane* child);                                         // 0x1166d10
    Rect GetPaneRect() const;                                      // 0x1166d50
    util::Float2 GetVtxPos() const;                                        // 0x1166de0
    void DrawChildren(DrawInfo& info, gfx::CommandBuffer& commands);       // 0x1168060, a guess
    void CalculateMatrix(CalculateContext& context);                       // 0x11674b0, a guess
    bool NeedsCapture() const;                                             // 0x1167090, a guess
    bool IsWaitingForTarget() const;                                       // 0x1167170, a guess
    void GetProjection(struct Matrix44x* out) const;                       // 0x1168730, a guess
    void SetUpProjections(DrawInfo& info);                                 // 0x1168810, a guess
    void LoadCaptureState(gfx::CommandBuffer& commands, DrawInfo& info);   // 0x1168a70, a guess
    bool SkipIfHidden();                                                   // 0x1168620, a guess
    void SetGlobalMatrix(const Matrix34x& parent, const Matrix34x* local);
    void AddSystemDataIndex();
    void UpdateExtensions();
    void SetExtUserData(ResExtUserDataList* list) { extUserData = list; extensions = 0; UpdateExtensions(); }
    const ResExtUserDataList* GetExtUserDataHeader() const { return extUserData; }
    void SetUserData(const char* data) { util::Strlcpy(userData, data, 9); }
    void Initialize(BuildResult* result, gfx::Device* device, const ResPane* block, const BuildArgSet& args);        // 0x11656f0
    void BuildBehavior(BuildResult* result, gfx::Device* device, const BuildArgSet& args);                           // 0x11663a0, a guess
    void InsertSystemData(const void* data, int size);                     // 0x1167af0, a guess
    void AppendSystemData(const void* data, int size, bool first);         // 0x1167c60, a guess
    void AddSystemData(int kind, const void* data, int size, bool first);  // 0x1167910, a guess
    Material* GetMaterial() const;                                         // 0x11682f0
    u16 GetExtUserDataCount() const;                                       // 0x1168370
    const struct ResExtUserData* GetExtUserDataArray() const;              // 0x11683a0
    const ResExtUserData* FindExtUserDataByName(const char* name) const;   // 0x11683e0
    void GetPartsScale(util::Float2* scale, const Pane* pane) const;      // 0x11661b0, a guess
    template <class T> const T* GetExtension(int kind) const;
    template <class T> bool FindExtension(int kind, const T** data) const;
    template <class T> T* GetExtensionValue(int kind) const;
    bool ContainsExtension(int kind) const;
    bool HasExtension(int kind) const { return (extensions >> kind & 1) != 0; }
    bool IsUserAllocated() const { return userAllocated; }

    Pane* parent;                                // 0x18
    util::IntrusiveList<Pane, 8> children;       // 0x20
    util::Float3 translate, rotate;              // 0x30
    util::Float2 scale;                          // 0x48
    Size size;                                   // 0x50
    union { u8 flags; struct { u8 visible : 1, influencedAlpha : 1, locationAdjust : 1, userAllocated : 1, dirtyMatrix : 1, bit5 : 1, ownMatrix : 1, drawn : 1; }; };   // 0x58
    u8 alpha, globalAlpha;                       // 0x59
    u8 origin;                                   // 0x5b, two bits each: x, y, x of the parent, y of the parent
    union { u8 flagsEx; struct { u8 bits5c : 2, ownsExtUserDataCopy : 1, bit5c3 : 1, calculated : 1, bit5c5 : 1, ownsExtUserData : 1, bit5c7 : 1; }; };   // 0x5c
    u32 extensions;                              // 0x60, one bit for each kind of system data
    UNKNOWN(64, 0x70);
    Matrix34x globalMatrix;                       // 0x70
    const Matrix34x* userMatrix;                  // 0xa0
    ResExtUserDataList* extUserData;             // 0xa8
    char name[25];                               // 0xb0
    char userData[9];                            // 0xc9
    void SetTransformElement(int index, float value) { 
        reinterpret_cast<float*>(this)[index + 12] = value;
        dirtyMatrix = true; }   // a guess
    int GetOriginX() const { return origin & 3; }
    int GetOriginY() const { return origin >> 2 & 3; }
};

struct ResExtUserData {                                                    // 0xc bytes
    const char* GetName() const { return nameOffset ? reinterpret_cast<const char*>(this) + nameOffset : nullptr; }
    u32 nameOffset, dataOffset; u16 count; u8 type, padding;
};
// The first entry holds the system data of the pane: blocks that begin with their kind. Block 0 (kind 0x15) says where each kind is.
struct ResSystemData { u16 p0, count; u32 offsets[1]; };
struct SystemDataIndex { int kind; s8 index[16]; };
struct ResExtUserDataList {
    const ResExtUserData* GetArray() const { return reinterpret_cast<const ResExtUserData*>(this + 1); }
    ResExtUserData* GetArray() { return reinterpret_cast<ResExtUserData*>(this + 1); }
    // The same address, worked out through the structure. The code differs.
    static const void* GetBlockInList(const ResExtUserData* entry, int i) {
        const u32 at = entry->dataOffset;
        return reinterpret_cast<const u8*>(entry) + (reinterpret_cast<const ResSystemData*>(reinterpret_cast<const u8*>(entry) + at)->offsets[i] + at);
    }
    static const void* GetBlock(const ResExtUserData* entry, int i) {
        const u32 at = entry->dataOffset;
        return reinterpret_cast<const u8*>(entry) + (*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(entry) + (at + sizeof(u32) + i * sizeof(u32))) + at);
    }
    u32 kind, size; u16 count, padding;
};
template <class T> inline const T* Pane::GetExtension(int kind) const {
    if (extensions == 0) return nullptr;
    const ResExtUserData* entry = extUserData->GetArray();
    const SystemDataIndex* map = static_cast<const SystemDataIndex*>(ResExtUserDataList::GetBlock(entry, 0));
    if (map->kind != 0x15) return nullptr;
    const int i = map->index[kind > 15 ? kind - 9 : kind];
    if (i < 0) return nullptr;
    return static_cast<const T*>(ResExtUserDataList::GetBlock(entry, i));
}
inline bool Pane::ContainsExtension(int kind) const {
    if (extensions == 0) return false;
    const SystemDataIndex* map = static_cast<const SystemDataIndex*>(ResExtUserDataList::GetBlockInList(extUserData->GetArray(), 0));
    return map->kind == 0x15 && map->index[kind > 15 ? kind - 9 : kind] >= 0;
}
template <class T> inline T* Pane::GetExtensionValue(int kind) const {      // blocks that hold one pointer
    struct Block { int kind; T* value; };
    if (extensions == 0) return nullptr;
    const ResExtUserData* entry = extUserData->GetArray();
    const SystemDataIndex* map = static_cast<const SystemDataIndex*>(ResExtUserDataList::GetBlock(entry, 0));
    if (map->kind != 0x15) return nullptr;
    const int i = map->index[kind > 15 ? kind - 9 : kind];
    if (i < 0) return nullptr;
    return static_cast<const Block*>(ResExtUserDataList::GetBlock(entry, i))->value;
}
template <class T> inline bool Pane::FindExtension(int kind, const T** data) const {
    if (!HasExtension(kind)) return false;
    const ResExtUserData* entry = extUserData->GetArray();
    const SystemDataIndex* map = static_cast<const SystemDataIndex*>(ResExtUserDataList::GetBlock(entry, 0));
    if (map->kind != 0x15) return false;
    const int i = map->index[kind > 15 ? kind - 9 : kind];
    if (i < 0) return false;
    *data = static_cast<const T*>(ResExtUserDataList::GetBlock(entry, i));
    return true;
}
struct ResTexSrt { float values[5]; };
inline float Limit(float value, float low, float high) { const float a = value < low ? low : value; return a > high ? high : a; }
struct MaterialConstants;
struct ShaderInfo {
    const void* GetVertexShader(int variation) const; const void* GetPixelShader(int variation) const;
    void SetCodeType(u32 type); void SetSourceType(u32 type); void Load(gfx::CommandBuffer& commands, int variation) const; void Finalize(gfx::Device* device, bool isShared);     // 0x1154af0, 0x1154950
    void Initialize(gfx::Device* device, void* file);      // 0x1154150
    int GetTextureSlotCount() const;      // 0x1154620, 0x1154670, 0x1154b70, guesses
    const int* GetTextureSlots(int variation) const { return &textureSlots[variation * GetTextureSlotCount()]; }
    int GetConstantSlot(int variation) const { return constantSlots[variation]; } int GetGeometrySlot(int variation) const { return geometrySlots[variation]; } int GetPixelSlot(int variation) const { return pixelSlots[variation]; }
    ShaderInfo() : file(nullptr), flags(0), vertexStates(nullptr), constantSlots(nullptr), geometrySlots(nullptr), pixelSlots(nullptr), textureSlots(nullptr), variations(nullptr) {}
    void* file; u32 flags; void* vertexStates; const int *constantSlots, *geometrySlots, *pixelSlots; const int* textureSlots; const struct VariationTable* variations;       // 0x18, 0x30, 0x38
};
class Material {                                                           // 0x50 bytes
public:
    Material(const Material& other, gfx::Device* device);                  // 0x1161710
    struct CopyArgs { gfx::Device* device; void* p8; Layout* layout; const struct RenderTargetStack* stack; };
    Material(const Material& other, const CopyArgs& args);                 // 0x11619d0
    Material(BuildResult* result, gfx::Device* device, const struct ResMaterial* block, const ResMaterial* own, const BuildArgSet& args) { Initialize(result, device, block, own, args); }
    void Initialize(BuildResult* result, gfx::Device* device, const ResMaterial* block, const ResMaterial* own, const BuildArgSet& args);        // 0x115f520, these names are guesses
    void BuildCaptures(BuildResult* result, gfx::Device* device, const BuildArgSet& args);                             // 0x1160c00
    virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18();
    virtual void SetUp(DrawInfo& info, u8 alpha, int colorKind, bool p4, const Matrix34x& matrix, const Size& size, const ResExtUserData* userData, u16 userDataCount);   // 0x20, a guess
    bool ReserveMemory(int textures, int texSrts, int texGens, int tevStages, bool alphaCompare, int blendModes, bool indirect, int projections, bool fontShadow, bool detailed, bool combiner, int vectors);      // 0x1160300, a guess
    void InitializeMemory(int textures, int texSrts, int texGens, int tevStages, int alphaCompare, int blendModes, int indirect, int projections, int fontShadow, int detailed, int combiner, int vectors);   // 0x1162160, a guess
    void InitializeBlendState(gfx::Device* device); void Copy(const Material& other, const CopyArgs& args); void CopyTextures(const Material& other, const CopyArgs& args);      // 0x11609e0, 0x1161750, 0x11619f0, guesses
    MaterialConstants* GetConstants(DrawInfo& info) const;                 // 0x1162c40, a guess
    void* GetConstants2(DrawInfo& info) const;                             // 0x1163f60, a guess
    void Allocate(DrawInfo& info);                                         // 0x1165040, a guess
    void SetUpBlend(DrawInfo& info);                                       // 0x1161670, a guess
    void Load(DrawInfo& info, gfx::CommandBuffer& commands);               // 0x1163e20, a guess
    void LoadA(gfx::CommandBuffer& commands, DrawInfo& info);              // 0x1165390, these names are guesses
    void LoadB(gfx::CommandBuffer& commands, DrawInfo& info);              // 0x1165410
    void LoadC(gfx::CommandBuffer& commands, DrawInfo& info);              // 0x1165490
    void LoadD(gfx::CommandBuffer& commands);                              // 0x1165590
    void LoadE(gfx::CommandBuffer& commands, DrawInfo& info);              // 0x11651f0
    void LoadShader(gfx::CommandBuffer& commands);                         // 0x1165660
    void SetUpTextures(DrawInfo& info, const Matrix34x& matrix, const Size& size); void SetUpProjection(DrawInfo& info, const Matrix34x& matrix, const Size& size, const struct TexProjection& projection, int index);      // 0x1162c60, 0x11634d0, guesses
    void SetUpPixel(DrawInfo& info, const ResExtUserData* userData, u16 userDataCount, const Size& size); void SetUpDetailed(DrawInfo& info); void SetUpUser(DrawInfo& info, const ResExtUserData* userData, u16 userDataCount, const Size& size);      // 0x11630f0, 0x1163f80, 0x1164570
    void SetUpUserColors(struct UserConstants* constants); void SetUpUserMatrices(UserConstants* constants, const DrawInfo& info); void SetUpUserData(UserConstants* constants, const ResExtUserData* data, u16 count);      // 0x1164690, 0x1164840, 0x11649f0
    void DeleteBlendState(gfx::Device* device); void DeleteTextures(gfx::Device* device); void Finalize(gfx::Device* device);      // 0x1161590, 0x1161f60, 0x11620f0
    void AcquireTextures(gfx::Device* device, const struct BuildResSet* resources, const struct BuildArgSet& args, const ResMaterial* block, const struct ResTextureMap* maps, const u32* usage, const struct ResVectorParameter* vectors);      // 0x1160540, a guess
    class CaptureTexture* SetCaptureTexture(struct TextureMap* map, const struct BuildResSet* resources, const struct BuildArgSet& args, const char* name) const;      // 0x1160b30
    void CountConstants(size_t* size, gfx::Device* device) const;          // 0x1160900
    void InitializeShader(gfx::Device* device, const struct BuildArgSet& args, const struct BuildResSet* resources);        // 0x1160830
    bool AcquireUserShader(gfx::Device* device, const struct BuildArgSet& args, const struct BuildResSet* resources);       // 0x1160e80
    bool AcquireDetailedShader(gfx::Device* device, const struct BuildResSet* resources); bool GetShaderKey(size_t* length, u32* key, const struct BuildArgSet& args);      // 0x1160f50, 0x11611d0
    const struct MaterialBits& GetBits() const { return *reinterpret_cast<const struct MaterialBits*>(&colors + 1); }
    bool HasShader() const { return (flags & 3) != 0; }
    void SetColorElement(int index, int value);                            // 0x114f8e0
    void SetElement(int index, float value) {                              // the colors as numbers of 0 to 255, then the constant colors
        if (index <= 28) { SetColorElement(index, static_cast<int>(Limit(value + 0.5f, 0.0f, 255.0f))); return; }
        const u32 row = (index - 28) / 4;
        if (row > 1) return;
        switch ((index - 28) & 3) { case 0: colors[row].x = value; break; case 1: colors[row].y = value; break; case 2: colors[row].z = value; break; case 3: colors[row].w = value; break; }
    }
    ResTexSrt* GetTexSrts() const { return reinterpret_cast<ResTexSrt*>(static_cast<char*>(memory) + textureCount * 16); }
    void SetTexSrtElement(u32 index, int element, float value) { GetTexSrts()[index].values[element] = value; }
    struct Color { float x, y, z, w; };
    Color* colors;
    union {
        struct { u32 textureCount : 2, bits10 : 15, usesVertexColor : 1, bits12 : 14; union { u8 flags; struct { u8 texSrtCount : 2, bits14 : 6; }; }; };
        struct { u32 : 2, texMatrixCount : 2, : 5, hasAlphaTest : 1, : 2, hasIndirect : 1, : 2, hasFontShadow : 1, : 2, projectionCount : 2; };
        struct { u32 bits10All : 32, texMapCount : 2, : 6; u8 p15; };      // texSrtCount again, as one group of 40 bits: one function reads it like this
    };
    void* memory; const struct ShaderInfo* shader; const char* name; u32 constantsOffset;     // 0x18, 0x20, 0x28, 0x30
    u32 constants2Offset; struct ShaderExtra* extra; void* blendState; u8 blendFlags : 4, bits48 : 4; u8 p49; u16 shaderVariation;                        // 0x48
};

} namespace font { class DispStringBuffer; template <class Char> class TextWriter; template <class Char> class TagProcessorBase; struct CharTransform; struct Rectangle; } namespace ui2d {
namespace detail {
struct TexCoordQuad { util::Float2 v[4]; };
struct TexCoordArray {                                                     // 0x11518f0, 0x1151920, 0x1151980
    void Initialize(); void Free(); void Reserve(int count); void SetSize(int count); void SetCoord(int index, const TexCoordQuad& quad); void Copy(const void* source, int count);
    u8 capacity, size; TexCoordQuad* data;                                 // 0, 1, 8
};
}
class Picture : public Pane {                                              // table 0x1c85038, 0x100 bytes
public:
    Picture(BuildResult* result, gfx::Device* device, const struct ResPicture* block, const ResPicture* own, const BuildArgSet& args);      // 0x116cbd0
    Picture(const Picture& other, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) : Pane(other, device, layout, stack), material(nullptr) { shapeKind = 0; shape = nullptr; CopyFrom(other, device, layout, stack); }
    NN_RUNTIME_TYPEINFO(Pane)
    virtual void Finalize(gfx::Device* device);                            // 0x116d410
    virtual void SetVertexColor(int index, const util::Unorm8x4& color);   // 0x116d6a0
    virtual void Calculate(DrawInfo& info, CalculateContext& context, bool force);        // 0x116daf0
    virtual void DrawSelf(DrawInfo& info, gfx::CommandBuffer& commands);   // 0x116efc0
    void AppendTexture(const class TextureInfo* texture);                  // 0x116d550, the slot at 0xe0
    void CopyFrom(const Picture& other, gfx::Device* device, Layout* layout, const RenderTargetStack* stack); void CopyShape(const Picture& other);        // 0x116d0f0, 0x116d270, these names are guesses
    void BuildShape(BuildResult* result, gfx::Device* device, const struct ResPicture* block, const BuildArgSet& args, u32 index);           // 0x116cdc0
    void BuildProceduralShape(BuildResult* result, gfx::Device* device);   // 0x116d000
    struct ShapeInfo*& GetShape() { return shape; } const u8& GetShapeKind() const { return reinterpret_cast<const u8*>(this)[0xf0]; }
    void AllocateShape(DrawInfo& info);                                    // 0x116e0e0
    void SetUpProceduralShape(DrawInfo& info);                             // 0x116e260
    float SetUpCorners(struct ProceduralShapeConstants* constants, const struct ResProceduralShape* shape) const;         // 0x116e5b0
    void SetUpShadow(ProceduralShapeConstants* constants, float radius, bool isUsed, float size, bool knocksOut, int blend, float angle, float distance, const float* color, int type, bool isOuter) const;       // 0x116e8d0
    void SetUpGradation(ProceduralShapeConstants* constants, const ResProceduralShape* shape) const;                      // 0x116ea80
    void SetUpOuterShadow(DrawInfo& info, const ResProceduralShape* shape, const struct ProceduralShapeSlots* slots);     // 0x116ecd0
    void DrawOuterShadow(DrawInfo& info, gfx::CommandBuffer& commands, const ResProceduralShape* shape, const ProceduralShapeSlots* slots);        // 0x116ee80
    Material* material; util::Unorm8x4 vertexColors[4];                    // 0xd8, 0xe0
    union { detail::TexCoordArray texCoords; struct { u64 shapeKind; struct ShapeInfo* shape; }; };      // 0xf0: 4 when it is a body
};
class TextBox : public Pane {
public:
    struct StringArg { u32 flags; const char* name; const void* text; size_t bufferLength; int length; };     // 0, 8, 0x10, 0x18, 0x20
    TextBox(BuildResult* result, gfx::Device* device, StringArg* string, const struct ResTextBox* block, const ResTextBox* property, const BuildArgSet& args);      // 0x116fa70
    TextBox(const TextBox& other, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) : Pane(other, device, layout, stack) { CopyFrom(other, device); }
    NN_RUNTIME_TYPEINFO(Pane)
    virtual void Finalize(gfx::Device* device);                            // 0x11710e0
    virtual void BuildString(BuildResult* result, gfx::Device* device, const BuildArgSet& args, const StringArg& string);      // 0xe0, 0x1170750, a guess
    virtual void AllocateStringBuffer(gfx::Device* device, u16 length); virtual void AllocateStringBuffer(gfx::Device* device, u16 length, u16 drawnLength);  // 0xe8, guesses
    virtual void FreeStringBuffer(gfx::Device* device);                    // 0xf8, 0x1172670
    virtual int SetString(const u16* text, u16 offset); virtual int SetStringUtf8(const char* text, u16 offset);                      // 0x100, 0x11726f0, 0x11727c0
    virtual int SetString(const u16* text, u16 offset, u16 count); virtual int SetStringUtf8(const char* text, u16 offset, u16 count);       // 0x110, 0x1172880, 0x1172940
    struct ResString { const void* text; u16 length; u32 bufferLength; };
    struct DrawRect { DrawRect(float l, float t, float r, float b) : left(l), top(t), right(r), bottom(b) {} DrawRect(const DrawRect& r) : left(r.left), top(r.top), right(r.right), bottom(r.bottom) {} float left, top, right, bottom; };      // returned in memory, so it is not a plain struct
    virtual DrawRect GetTextDrawRect() const; virtual void SetUpWriter(font::TextWriter<u16>* writer) const; virtual void SetUpWriter(font::TextWriter<char>* writer) const;      // 0x120, 0x1171340, 0x1172a20, 0x1172b90
    virtual bool InitializeString(gfx::Device* device, const BuildArgSet& args, const ResString& string);       // 0x1170940, a guess
    virtual bool InitializeStringUtf8(gfx::Device* device, const BuildArgSet& args, const ResString& string);   // 0x1170a20, a guess
    virtual util::Unorm8x4 GetVertexColor(int index) const;                // 0x1171200
    virtual void SetVertexColor(int index, const util::Unorm8x4& color);   // 0x1171220
    virtual u8 GetVertexColorElement(int index) const;                     // 0x11712b0
    virtual void SetVertexColorElement(int index, u8 value);               // 0x11712e0
    float GetElement(int index) const;                                     // 0x1172d40, a guess
    void SetElement(int index, float value);                               // 0x1172d00, a guess
    void CopyFrom(const TextBox& other, gfx::Device* device); void CopyMembers(const TextBox& other, gfx::Device* device);                // 0x1170f90, 0x1170e70, guesses
    template <class Char> float CalculateCharacterScale(float* width, font::TagProcessorBase<Char>* processor) const;      // 0x1172fa0, 0x1173200, a guess
    template <class Char> void UpdateCharacterTransforms(font::TagProcessorBase<Char>* processor);          // 0x1171d00, 0x1172080, a guess
    void CalculateCharacterTransform(struct font::CharTransform* transform, float frame) const;             // 0x1172d70, a guess
    virtual void Calculate(DrawInfo& info, CalculateContext& context, bool force);                          // 0x1171b00
    void BuildConstantBuffer(DrawInfo& info); void SetUpConstants(void* content) const;     // 0x1171340, 0x1171840, 0x1171640
    void SetTagProcessor(void* processor) {
        changed |= tagProcessor != processor;
        if (tagProcessor != processor) tagProcessor = processor;
    }
    struct LineInfo { float values[2]; void* memory; u8 loopKind, origin, curveCount; float centerOffset, fixedWidth; int fixedAlignment; struct Curve { const struct ResFloatCurve* keys; int target; } curves[1]; }; struct LineOffset { float *x, *widths; };
    template <class C> int CopyString(const C* from, u16 offset, int count);
    u16 GetBufferLength() const { return textLimit == 0 ? 0 : textLimit - 1; }
    UNKNOWN(d2, 0xd8);
    template <class Char> void SetUpWriterImpl(font::TextWriter<Char>* writer) const;
    void* text; const char* textId; util::Unorm8x4 colors[2]; void* font; Size fontSize; float lineSpace, charSpace;          // 0xd8, 0xe0, 0xe8, 0xf0, 0xf8, 0x100
    void* tagProcessor;             // 0x108
    u16 textLimit, textLength;      // 0x110
    u16 lineAlignment : 2, changed : 1, isShadowUsed : 1, isBorderInvisible : 1, isBorderDrawnTwice : 1, isWidthLimited : 1, isAnimatedByCharacter : 1, isCenterCeiling : 1, isSplitByWidth : 1, isShadowAlphaAutomatic : 1, isRightToLeft : 1, isOriginCentered : 1, isWidthFixed : 1, isLineHeightIncluded : 1, isSpaceInserted : 1;      // 0x114, guesses
    struct { u8 x : 2, y : 2, : 4; } textOrigin; bool isUtf8; float italicRatio; float shadowOffset[2], shadowScale[2]; util::Unorm8x4 shadowColors[2]; float shadowItalicRatio;        // 0x116, 0x118, 0x11c, 0x124, 0x12c, 0x134
    LineOffset* lineOffset; Material* material; font::DispStringBuffer* dispString; LineInfo* lineInfo;             // 0x138
};

class Parts : public Pane {                                                // table 0x1c84f28, 0xf0 bytes
public:
    Parts(); Parts(const ResPane* block, const ResPane* source, const BuildArgSet& args);       // 0x116c920
    Parts(const Parts& other);                                             // 0x116c970
    virtual ~Parts();
    NN_RUNTIME_TYPEINFO(Pane)
    virtual Pane* FindPaneByNameRecursive(const char* name);               // 0x116ca20
    virtual Material* FindMaterialByNameRecursive(const char* name);       // 0x116ca70
    util::IntrusiveListNode partsLink;           // 0xd8
    Layout* layout;                              // 0xe8
};

// A texture a part of the layout is drawn into: a captured pane, or vector graphics.
struct Vector4f { typedef float Type __attribute__((ext_vector_type(4))); void Set(float x, float y, float z, float w) { v = Type{x, y, z, w}; } Type v; };
struct ImageInfo {                                                         // 0x40 bytes; gfx::TextureInfo
    ImageInfo() : data{} { SetDefault(); }
    void SetDefault();                                                     // 0x113e1b0
    void SetDimension(int value) { reinterpret_cast<u8*>(data)[1] = value; }
    void SetMipCount(int value) { reinterpret_cast<u16*>(data)[3] = value; }
    void SetArrayLength(int value) { reinterpret_cast<u16*>(data)[4] = value; }
    void SetFormat(int value) { reinterpret_cast<int*>(data)[3] = value; }
    void SetAccess(int value) { reinterpret_cast<int*>(data)[4] = value; }
    void SetWidth(int value) { reinterpret_cast<int*>(data)[5] = value; }
    void SetHeight(int value) { reinterpret_cast<int*>(data)[6] = value; }
    void SetDepth(int value) { reinterpret_cast<int*>(data)[7] = value; }
    void SetSampleCount(int value) { reinterpret_cast<u16*>(data)[4] = value; }
    u64 data[8];
};
class TextureInfo {                                                        // table 0x1c854a8?, a guess
public:
    TextureInfo() : p8(-1) {}
    NN_RUNTIME_TYPEINFO_ROOT()
    long p8;
};
class PlaceholderTextureInfo : public TextureInfo {                        // table 0x1c85488, a texture that is known by its name only
public:
    NN_RUNTIME_TYPEINFO(TextureInfo)
    explicit PlaceholderTextureInfo(const char* name); virtual ~PlaceholderTextureInfo(); virtual void Finalize(gfx::Device* device); char* name;
};
class DrawnTextureInfo : public TextureInfo { public: NN_RUNTIME_TYPEINFO(TextureInfo) };          // type object 0x1ccf710, the name is a guess
class RenderTarget : public DrawnTextureInfo {                                                       // table 0x1c854e8, 0xd8 bytes; the name is a guess
public:
    NN_RUNTIME_TYPEINFO(DrawnTextureInfo)
    RenderTarget() : n10(0), texture(nullptr), p20(nullptr), p28(nullptr), p30(nullptr), owner(nullptr), nd0(0), slot(-1) {}
    virtual ~RenderTarget();                                               // 8
    virtual void Finalize(gfx::Device* device);                            // 0x18
    virtual TextureSize GetSize() const; virtual void V28();
    virtual bool IsInitialized() const;                                    // 0x30
    virtual void V38(); virtual const void* GetTextureView() const; virtual class RenderTargetTexture* GetOwner() const;          // 0x40, 0x48
    int n10; gfx::Texture* texture; void *p20, *p28, *p30; class RenderTargetTexture* owner;       // 0x10, 0x18
    gfx::ColorTargetView* GetColorTargetView() { return reinterpret_cast<gfx::ColorTargetView*>(&colorView); }
    gfx::ViewportScissorState* GetViewportScissorState() { return reinterpret_cast<gfx::ViewportScissorState*>(&textureView); }
    struct ColorView { ColorView(); u64 data[9]; } colorView;               // 0x40, 0x1147ac0
    struct TextureView { TextureView(); u64 data[9]; } textureView;         // 0x88, 0x1146c90
    int nd0, slot;                                                         // 0xd0
};
void CreateRenderTarget(RenderTarget* target, gfx::Device* device, Layout* layout, const ImageInfo& info, int slot);     // 0x1173ae0
class RenderTargetTexture {                                                // table 0x1c5e9f8
public:
    explicit RenderTargetTexture(const char* name);                        // 0x11517a0
    NN_RUNTIME_TYPEINFO_ROOT()
    virtual ~RenderTargetTexture();                                        // 0x1151840
    virtual void Finalize(gfx::Device* device);                            // 0x18, 0x1151870
    virtual void Calculate(DrawInfo& info);                                // 0x20
    virtual void Draw(gfx::Device* device, DrawInfo& info, gfx::CommandBuffer& commands);   // 0x28
    int GetOrder() const { return order; }
    RenderTarget* target;           // 8
    char* name;                     // 0x10
    u8 order;                       // 0x18
};
struct ResCaptureTexture { u32 usage; u32 paneNameOffset; UNKNOWN(8, 0x10); util::Float4 clearColor; u16 format; u8 captureFrameBuffer, firstFrameOnly; u16 filter; };
float GetTextureScale(const ResCaptureTexture* resource);                  // 0x1174c40, a guess
struct ResVectorTexture { u32 nameOffset; int index; UNKNOWN(8, 0xa); short antialias; };        // 4, 0xa: guesses
struct ResCaptureTextureList; struct ResVectorTextureList;
const ResCaptureTexture* FindCaptureTexture(const ResCaptureTextureList* list, const char* name);        // 0x1174bd0
const ResVectorTexture* FindVectorTexture(const ResVectorTextureList* list, const char* name);           // 0x1174c50

class CaptureTexture : public RenderTargetTexture {                        // table 0x1c84320, 0x70 bytes
public:
    explicit CaptureTexture(const char* name);                             // 0x1155e60
    NN_RUNTIME_TYPEINFO(RenderTargetTexture)
    virtual ~CaptureTexture();
    virtual void Finalize(gfx::Device* device);                            // 0x11561d0
    virtual void Draw(gfx::Device* device, DrawInfo& info, gfx::CommandBuffer& commands);   // 0x1156240
    virtual Pane* GetPane() const;                                         // 0x30
    virtual void ResetDrawn();                                             // 0x38
    void Initialize(gfx::Device* device, Layout* layout, const ResCaptureTexture* resource, Pane* pane);      // 0x1155f60
    void Initialize(gfx::Device* device, Layout* layout, const CaptureTexture* source, Pane* pane);           // 0x1156160
    bool CreateTargets(gfx::Device* device, Layout* layout, int slot);     // 0x1156010
    RenderTarget* second;           // 0x20
    void CopyFrameBuffer(const DrawInfo& info, gfx::CommandBuffer& commands);                // 0x11564b0, a guess
    void CopyToTarget(const DrawInfo& info, gfx::CommandBuffer& commands);                   // 0x1156810, a guess
    float scale;                    // 0x28
    Layout* layout;                 // 0x30
    Pane* pane;                     // 0x38
    int filter, format;             // 0x40
    Vector4f clearColor;            // 0x50
    u16 captureFrameBuffer : 1, firstFrameOnly : 1, sizeKnown : 1, drawn : 1, rest : 12;   // 0x60
};
namespace vg {                                                             // behind the VectorTexture, all names are guesses
struct Matrix4 { Matrix4() {} float32x4_t v[4]; void SetIdentity() { v[0] = float32x4_t{ 1.0f, 0.0f, 0.0f, 0.0f }; v[1] = float32x4_t{ 0.0f, 1.0f, 0.0f, 0.0f }; v[2] = float32x4_t{ 0.0f, 0.0f, 1.0f, 0.0f }; v[3] = float32x4_t{ 0.0f, 0.0f, 0.0f, 1.0f }; } };
struct PathMemory {
    void* Allocate(size_t size) { u8* p = next; next = p + size; return p; }
    void* Allocate(size_t size, size_t alignment) { u8* p = reinterpret_cast<u8*>((reinterpret_cast<size_t>(next) + (alignment - 1)) & -alignment); next = p + size; return p; }
    template <class T, int Alignment> T* Create(int n) { T* p = static_cast<T*>(Allocate(n * sizeof(T), Alignment)); if (p == nullptr) { return nullptr; } for (int i = 0; i < n; ++i) { new (static_cast<void*>(p + i)) T(); } return p; }
    template <class T> T* Create(int n) { T* p = static_cast<T*>(Allocate(n * sizeof(T))); if (p == nullptr) { return nullptr; } for (int i = 0; i < n; ++i) { new (static_cast<void*>(p + i)) T(); } return p; }
    PathMemory() : start(nullptr), size(0), next(nullptr) {}
    void Initialize(size_t n); void Finalize();
    u8* start; size_t size; u8* next;                                      // 0x10
};
struct ShaderSlots { int variation, constants, colors, textures[3]; };     // 0x18 bytes
struct Shader {                                                            // shader and slots, one set for each number of textures
    Shader() : info(nullptr), callback(nullptr), user(nullptr), textureCount(0) { view.SetIdentity(); memset(slots, 0, sizeof slots); memset(textures, 0, sizeof textures); }
    void Initialize(const struct ShaderInfo* info);                        // 0x11812c0
    int GetIndex() const { return textureCount < 0 ? 0 : textureCount; }
    Matrix4 view; const struct ShaderInfo* info; void (*callback)(DrawInfo& info, gfx::CommandBuffer& commands, void* user); void* user;       // 0x40, 0x48, 0x50
    ShaderSlots slots[4]; mutable const void* textures[3]; mutable int textureCount;       // 0x58, 0xb8, 0xd0
};
struct ResFile : util::BinaryFileHeader { UNKNOWN(0, 0x20); float width, height; };
struct ResBlock; class Layer;
struct Graphics {                                                          // 0x120 bytes
    Graphics() : resource(nullptr), root(nullptr), width(1), height(1) {}
    bool Initialize(size_t* constantSize, gfx::Device* device, Layout* layout, class ResourceAccessor* accessor, const ResFile* file, int width, int height);       // 0x1186220
    void Finalize(gfx::Device* device);
    void Copy(const Graphics& source, gfx::Device* device, Layout* layout);      // 0x1185c40
    size_t CreateLayers(gfx::Device* device, Layout* layout, Layer* parent, const ResBlock* block, int width, int height);      // 0x1185df0
    static size_t GetMemorySize(const ResFile* file, const ResBlock* block);     // 0x1186430
    const ResFile* resource; Layer* root; int width, height; Shader shader; PathMemory memory;       // 0, 8, 0x10, 0x20, 0x100
};
}
class VectorTexture : public RenderTargetTexture {                         // 0x1d0 bytes
public:
    NN_RUNTIME_TYPEINFO(RenderTargetTexture)
    explicit VectorTexture(const char* name);                              // 0x1186840
    VectorTexture(const VectorTexture* source, gfx::Device* device, Layout* layout);         // 0x1186910
    bool Initialize(size_t* constantSize, gfx::Device* device, class ResourceAccessor* accessor, Layout* layout, const ResVectorTexture* resource, const char* name, const void* data);  // 0x1186d50
    virtual ~VectorTexture();                                              // 0x1186cd0
    virtual void Finalize(gfx::Device* device);                            // 0x1186e30
    virtual void Calculate(DrawInfo& info);                                // 0x1186f90
    virtual void Draw(gfx::Device* device, DrawInfo& info, gfx::CommandBuffer& commands);   // 0x1187050
    void BeginDraw(DrawInfo& info, gfx::CommandBuffer& commands);          // 0x11871a0
    void SetTime(float value);                                              // 0x11872e0, a guess
    void CreateTargets(gfx::Device* device, Layout* layout); void DeleteTargets(gfx::Device* device);      // 0x1186a20, 0x1186ec0
    vg::Graphics graphics;                                                 // 0x20
    util::Float4 clearColor; float time; int sampleCount;                  // 0x140, 0x150, 0x154
    union { u8 flags; struct { u8 isVisible : 1, isChanged : 1, flagBits : 6; }; };       // 0x158, guesses
    void *depthTexture, *depthMemory, *depthMemoryPool;                    // 0x160, guesses
    struct DepthView { DepthView(); ~DepthView(); void Initialize(gfx::Device* device, const struct DepthViewInfo& info); void Finalize(gfx::Device* device); u64 data[9]; } depthView;      // 0x178, 0x1147be0, 0x1147c00, 0x1147cd0
    RenderTarget* sampleTarget; struct SampleState* sampleState;           // 0x1c0, 0x1c8
};
struct RenderTargetTextures { int captureCount, vectorCount; RenderTargetTexture** textures; };

struct ResourceAccessorBase { NN_RUNTIME_TYPEINFO_ROOT() };
namespace vg { struct NameList; }
class ResourceAccessor : public ResourceAccessorBase {                     // table 0x1c5e8f8
public:
    NN_RUNTIME_TYPEINFO(ResourceAccessorBase)
    virtual ~ResourceAccessor();
    virtual void V18(); virtual void V20(); virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48();
    virtual void* GetResource(u32 type, const char* name);        // 0x50
    virtual void V58(); virtual void V60(); virtual void* GetFont(gfx::Device* device, const char* name);      // 0x68, a guess
    virtual const TextureInfo* AcquireTexture(gfx::Device* device, const char* name);          // 0x70
    virtual const TextureInfo* AcquirePartsTexture(char* outName, int outSize, const vg::NameList& parts, bool isShared, gfx::Device* device, const char* name);        // 0x78, 0x116f500, a guess
    virtual const TextureInfo* AcquirePrefixedTexture(char* outName, int outSize, gfx::Device* device, const char* prefix, const char* name);         // 0x80, 0x116f400, a guess
    virtual void* AcquireFont(gfx::Device* device, const char* name);      // 0x88
    virtual void* AcquireShader(gfx::Device* device, u32 kind, size_t keyLength, const void* key);  // 0x90
};

struct ResPartsProperty { char name[24]; u8 usage, basicUsage, materialUsage, padding; u32 propertyOffset, extUserDataOffset, paneInfoOffset; };    // 0x28
struct PartsBuildDataSet {                                                 // 0x30 bytes
    int propertyCount; const ResPartsProperty* properties; const char* base;
    Pane* partsPane;                // 0x18
    const BuildResSet* resources;   // 0x20
    util::Float2 magnify;           // 0x28
    const void* GetProperty(const ResPartsProperty* property) const { return base + property->propertyOffset; }
    bool GetValue(float* value, const char* name) const {
        const ResPartsProperty* property = Find(name);
        if (!property) return false;
        *value = *reinterpret_cast<const float*>(base + property->propertyOffset);
        return true;
    }
    const ResPartsProperty* Find(const char* name) const {
        for (int i = 0; i < propertyCount; ++i) if (EqualsName(name, properties[i].name, 24)) return &properties[i];
        return nullptr;
    }
};

// While a layout is built: which textures its parts are drawn into, one entry for each nested layout.
struct RenderTargetPool;
struct CaptureEntry {
    struct Source { CaptureTexture* texture; const char* paneName; };
    CaptureEntry() : texture(nullptr), resource(nullptr), source{} {}
    CaptureTexture* texture;        // 0
    const ResCaptureTexture* resource;   // 8
    Source source;                  // 0x10
    util::IntrusiveListNode link;   // 0x20
};
struct VectorEntry { VectorEntry() : texture(nullptr) {} VectorTexture* texture; util::IntrusiveListNode link; };
template <class T, int Offset> struct CountedList : util::IntrusiveList<T, Offset> {
    CountedList() : count(0) {}
    void push_back(T& t) { util::IntrusiveList<T, Offset>::push_back(t); ++count; }
    int count;                      // 0x10
};
struct RenderTargetTextureLifetime {                                       // 0x68 bytes
    RenderTargetTextureLifetime() : layout(nullptr), captureResources(nullptr), vectorResources(nullptr), parts(nullptr), pool(nullptr) {}
    CaptureTexture* AddCaptureTexture(const char* name);
    VectorTexture* AddVectorTexture(const char* name);
    CaptureTexture* AddCaptureTextureWithResource(const char* name);
    CaptureTexture* AddCaptureTexture(bool* created, CaptureTexture* source);
    CaptureTexture* FindCaptureTexture(const char* name) const;
    VectorTexture* AddVectorTexture(gfx::Device* device, Layout* layout, const VectorTexture* source);
    void SetCaptureResource(const char* name);
    void InitializeVectorTexture(size_t* constantSize, gfx::Device* device, Layout* owner, ResourceAccessor* accessor, const char* name);

    void SetCaptureResources(const ResCaptureTextureList* list) { captureResources = list; }
    void SetVectorResources(const ResVectorTextureList* list) { vectorResources = list; }
    void SetUp(const PartsBuildDataSet* build, RenderTargetPool* from) { parts = build; pool = from; captures.count = 0; vectors.count = 0; }
    CaptureEntry* FindCapture(const char* name) const;
    VectorTexture* FindVector(const char* name) const;
    const ResCaptureTexture* FindPartsCapture(const char* paneName) const;
    void SetResource(CaptureEntry* entry);

    util::IntrusiveListNode link;                        // 0
    Layout* layout;                                      // 0x10
    const ResCaptureTextureList* captureResources;       // 0x18
    const ResVectorTextureList* vectorResources;         // 0x20
    const PartsBuildDataSet* parts;                      // 0x28
    RenderTargetPool* pool;                              // 0x30
    CountedList<CaptureEntry, 0x20> captures;            // 0x38
    CountedList<VectorEntry, 8> vectors;                 // 0x50
};
struct RenderTargetPool {
    explicit RenderTargetPool(void* memory);
    CaptureEntry* captures; int captureCount, captureMax;             // 0
    VectorEntry* vectors; int vectorCount, vectorMax;                 // 0x10
    RenderTargetTextureLifetime* layouts; int layoutCount, layoutMax; // 0x20
};
struct RenderTargetStack {
    explicit RenderTargetStack(void* memory) : stack(nullptr), depth(0), depthMax(0), layouts(nullptr), layoutCount(0), pool(nullptr), memory(memory) {}
    static size_t GetMemorySize();
    bool IsValid() const;
    void Initialize();
    void Finalize();
    void Push(Layout* layout, const PartsBuildDataSet* build);
    void AddLayout(Layout* layout, const PartsBuildDataSet* build);
    void Pop() { depth = depth - 1 < 0 ? 0 : depth - 1; }
    RenderTargetTextureLifetime* GetCurrent() const;
    RenderTargetTextureLifetime* At(int index) const;                      // 0x115a580
    int GetTop() const;                                                    // 0x115a590
    RenderTargetTextureLifetime* FromTop(int distance) const;              // 0x115a5a0
    void InitializeTextures(gfx::Device* device);

    RenderTargetTextureLifetime** stack;                 // 0
    int depth, depthMax;                                 // 8
    util::IntrusiveList<RenderTargetTextureLifetime, 0>* layouts;   // 0x10
    int layoutCount;                                     // 0x18
    RenderTargetPool* pool;                              // 0x20
    void* memory;                                        // 0x28
};

struct ResBlock { u32 kind, size; };
struct ResFileHeader { u32 signature; u16 byteOrder, headerSize; u32 version, fileSize; u16 blockCount, padding; };
struct ResPane {                                                           // 0x54 bytes
    ResBlock block; u8 flags, basePosition, alpha, flagsEx; char name[24]; char userData[8];
    util::Float3 translate, rotate; util::Float2 scale; Size size;
};
struct ResParts : ResPane { u32 propertyCount; util::Float2 magnify; };    // 0x60, then the properties and the name of the layout
struct ResLayout { ResBlock block; u8 centered, padding[3]; Size size, partsSize; char name[1]; };
struct BuildResSet {
    const void *textures, *fonts, *materials;                              // 0
    const void* shapes;                                                    // 0x18, guess
    const ResCaptureTextureList* captures;                                 // 0x20
    const ResVectorTextureList* vectors;                                   // 0x28
    ResourceAccessor* accessor;                                            // 0x30
    Layout* layout;                                                        // 0x38
};
struct BuildOption { bool f0; const void *p8, *p10; bool f18, f19, f1a; };
struct BuildArgSet {                                                       // 0xd8 bytes
    util::Float2 magnify; Size partsSize;                                  // 0
    void* controls; void* textures;                                        // 0x10
    Layout* layout; Layout* bodyLayout;                                    // 0x20
    const BuildResSet* ownResources; const BuildResSet* resources;         // 0x30, resources: of the layout that holds this part
    u16 usage, basicUsage, materialUsage;                                  // 0x40
    const void* paneInfo;                                                  // 0x48
    const char* partsNames[8]; int partsDepth, overrideDepth;              // 0x50
    Pane* parent;                                                          // 0x98
    RenderTargetStack* renderTargets;                                      // 0xa0
    u8 a8; const void *b0, *b8, *extUserData;                              // 0xa8
    u8 c8, c9, ca; u32 version; u8 d0, inAlignment;                        // 0xc8
};
class CapturePane : public Pane { public: NN_RUNTIME_TYPEINFO(Pane) CapturePane(const ResPane* block, const ResPane* property, const BuildArgSet& args); CapturePane(const CapturePane& other); virtual void Calculate(DrawInfo& info, CalculateContext& context, bool force); };       // table 0x1c84230, 0x1155bf0, 0x1155c30
struct BuildContext {                                                      // 0x150 bytes
    void Next(const ResFileHeader* header);
    BuildResSet resources; BuildArgSet args;
    int index;                                                             // 0x118
    const ResBlock* block; const ResBlock* extUserData;                    // 0x120
    u32 kind; int nextIndex; const ResBlock* nextBlock;                    // 0x130
    Pane* lastPane; int groupNest;                                         // 0x140
};

typedef void* (*AllocateFunction)(size_t size, size_t alignment, void* userData);
typedef void (*FreeFunction)(void* memory, void* userData);

class Layout {
public:
    NN_RUNTIME_TYPEINFO_ROOT()
    Layout(); Layout(gfx::Device* device, const Layout& source, Layout* owner, const char* rootName, RenderTargetStack* stack) { CopyLayout(device, source, owner, rootName, stack); }
    virtual ~Layout();
    virtual void DeleteAnimTransform(AnimTransformBasic* animation);       // 0x18
    virtual void BindAnimation(AnimTransformBasic* animation);             // 0x20
    virtual void UnbindAnimation(AnimTransformBasic* animation);           // 0x28
    virtual void UnbindAnimation(Pane* pane);                              // 0x30
    virtual void UnbindAllAnimation();                                     // 0x38
    virtual bool BindAnimationAuto(gfx::Device* device, const AnimResource& resource);    // 0x40
    virtual void Animate();                                                // 0x48
    virtual void UpdateAnimFrame(float progress);                          // 0x50
    virtual void AnimateAndUpdateAnimFrame(float progress);                // 0x58
    virtual void Draw(DrawInfo& info, gfx::CommandBuffer& commands);       // 0x60
    virtual void SetTagProcessor(void* processor);                         // 0x68
    virtual bool Build(BuildResult* result, gfx::Device* device, const void* resource, ResourceAccessor* accessor, const BuildArgSet& args, const PartsBuildDataSet* parts);                                              // 0x70
    virtual Pane* BuildPane(BuildResult* result, gfx::Device* device, const ResPane* block, const PartsBuildDataSet* parts, BuildArgSet& args, const BuildResSet& resources, u32 kind);                                         // 0x78
    virtual Layout* CreatePartsLayout(const char* name, const PartsBuildDataSet& build, BuildArgSet& args);        // 0x80
    virtual Pane* CreatePane(BuildResult* result, gfx::Device* device, u32 kind, const void* block, const void* property, const BuildArgSet& args);                                            // 0x88
    virtual Layout* BuildPartsLayout(BuildResult* result, gfx::Device* device, const char* name, const PartsBuildDataSet& build, BuildArgSet& args);  // 0x90
    virtual void Calculate(DrawInfo& info, bool force);                    // 0x98
    virtual void Va0();
    virtual void CalculateRenderTargets(DrawInfo& info);                   // 0xa8

    void Finalize(gfx::Device* device);
    bool BuildWithOption(BuildResult* result, gfx::Device* device, ResourceAccessor* accessor, void* controls, void* textures, const void* resource, const struct BuildOption& option, bool share);
    bool BuildWithName(BuildResult* result, gfx::Device* device, ResourceAccessor* accessor, void* controls, void* textures, const struct BuildOption& option, const char* name, bool share);
    static void SetRenderTargetCapacity(int captures, int vectors, int layouts, int depth);
    void CreateRenderTargetTextures(RenderTargetTextureLifetime* entry);
    void CopyLayout(gfx::Device* device, const Layout& source, Layout* owner, const char* rootName, RenderTargetStack* renderTargets);
    void BuildStateMachine(const BuildContext& context, gfx::Device* device, const PartsBuildDataSet* parts);
    void CalculateGlobalMatrix(DrawInfo& info, bool force);
    AnimTransformBasic* CreateAnimTransformBasic();
    const void* GetAnimResourceData(const char* tag);
    class GroupAnimator* CreateGroupAnimator(gfx::Device* device, const char* tag, bool enabled);
    void DrawRenderTargets(gfx::Device* device, DrawInfo& info, gfx::CommandBuffer& commands);
    static void SetTagProcessorImpl(Pane* pane, void* processor);
    Parts* FindPartsPaneByName(const char* name);
    void* AcquireFont(gfx::Device* device, const char* name);
    void* AcquireShader(gfx::Device* device, u32 kind, size_t keyLength, const void* key);
    const void* GetLayoutResourceData(const char* name);

    static AllocateFunction g_Allocate; static FreeFunction g_Free; static void* g_UserData; static class PaneFactory* g_PaneFactory;
    static int g_CaptureMax, g_VectorMax, g_LayoutMax, g_DepthMax;      // sizes of the lists used while render targets are collected
    static void SetAllocator(AllocateFunction allocate, FreeFunction free, void* userData);
    static void* AllocateMemory(size_t size, size_t alignment); static void* AllocateMemory(size_t size); static void FreeMemory(void* memory);
    template <class T> static T* NewObj() { void* p = AllocateMemory(sizeof(T)); return p ? new (p) T() : nullptr; }
    template <class T, int Alignment = 4, class A> static T* NewObj(A a) { void* p = AllocateMemory(sizeof(T), Alignment); return p ? new (p) T(a) : nullptr; }
    template <class T, class A, class B> static T* NewObj(A a, B b) { void* p = AllocateMemory(sizeof(T)); return p ? new (p) T(a, b) : nullptr; }
    template <class T, int Alignment, class A, class B, class C> static T* NewObj(A a, B b, C c) { void* p = AllocateMemory(sizeof(T), Alignment); return p ? new (p) T(a, b, c) : nullptr; }
    template <class T> static T* NewArray(int count) {
        T* p = static_cast<T*>(AllocateMemory(sizeof(T) * count));
        if (!p) return nullptr;
        for (int i = 0; i < count; ++i) new (&p[i]) T();
        return p;
    }
    template <class T> static void DeleteObj(T* p) { if (p) { p->~T(); FreeMemory(p); } }

    template <class T> T* CreateAnimator() { T* made = NewObj<T>(); if (made) animations.push_back(*made); return made; }
    util::IntrusiveList<AnimTransformBasic, 8> animations;   // 8
    Pane* rootPane;                              // 0x18
    GroupContainer* groups;                      // 0x20
    Size size;                                   // 0x28
    const char* name;                            // 0x30
    const ResExtUserDataList* extUserData;       // 0x38
    ResourceAccessor* accessor;                  // 0x40
    util::IntrusiveList<Parts, 0xd8> parts;      // 0x48
    RenderTargetTextures* renderTargets;         // 0x58
};

struct ControlSource { ControlSource(const ResBlock* block, const ResBlock* extUserData); void* p0; const void* p8; u16 u10, u12; const void *p18, *p20, *p28, *p30; const ResBlock* p38; };   // 0x115d870
class ControlCreator { public: virtual ~ControlCreator(); virtual void CreateControl(gfx::Device* device, Layout* layout, const ControlSource& source); };
Pane* ClonePaneTree(const Pane* source, Layout* rootOwner, gfx::Device* device, Layout* layout, RenderTargetStack* renderTargets);   // 0x1174fe0
// The state machine of a layout ("stm1"). Names are guesses.
struct ResVariableTarget { char unknown[0x20]; const char (*paneNames)[0x24]; u16 paneCount; };                        // 0x30 bytes
struct ResVariable { char name[0x24]; float initial, minimum, maximum; UNKNOWN(30, 0x38); ResVariableTarget* targets; UNKNOWN(40, 0x44); u16 targetCount; };   // 0x48 bytes
struct ResKey { float frame; int p4; u8 b8; UNKNOWN(9, 0x30); int values[4]; UNKNOWN(40, 0x44); int link; u8 hasLink; UNKNOWN(49, 0x4c); char names[3][0x20]; };        // 0xac bytes
struct ResFrame { char name[0x20]; int p20, p24, p28; u8 b2c; UNKNOWN(2d, 0x30); ResKey* data; u16 count; UNKNOWN(3a, 0x40); };                  // 0x40 bytes
struct ResCondition { char variable[0x24]; float value; UNKNOWN(28, 0x38); char first[0x38], second[0x38]; };
struct ResStateValue { char name[0x20]; u32 kind; float values[4]; UNKNOWN(34, 0x38); };
struct ResState { char name[0x20]; ResStateValue* values; const char (*names)[0x80]; u16 valueCount; };                                // 0x38 bytes
struct ResTransition { UNKNOWN(0, 8); int p8; UNKNOWN(c, 0x10); u8 b10, b11, b12, b13; UNKNOWN(14, 0x18); char from[0x20], to[0x20], name[0x20]; ResFrame* frames; u16 frameCount; UNKNOWN(82, 0x88); int conditionKind, conditionOperator; ResCondition* condition; UNKNOWN(98, 0xa0); };
struct ResLayer { char name[0x40]; char paneName[0x20]; u8 mode; UNKNOWN(61, 0x68); ResState* states; ResTransition* transitions; u16 stateCount, transitionCount; };       // 0x80 bytes
struct ResStateMachine {
    ResBlock block; char name[0x20];
    ResLayer* layers; ResVariable* variables; char* user;                  // 0x28
    u16 layerCount, variableCount, userCount, relocated;                   // 0x40
};
class StateMachine;
struct Variable {
    struct Observer {                                                      // the panes that a variable moves
        void Notify(float from, float to) { previous = from; value = to; state = 0; changed = true; }
        util::IntrusiveListNode link; const ResVariableTarget* resource; Pane** panes; int count; float previous, value; int unknown_2c, state; bool changed; u8 unknown_35[3];
    };
    util::IntrusiveListNode link;   // 0
    char name[0x1c];                // 0x10
    float initial, minimum, maximum;   // 0x2c
    void* p38;
    float value; int p44, kind = 0;   // 0x40
    util::IntrusiveList<Observer, 0> observers;   // 0x50
};
struct EventPool {
    struct Event {
        Event() : kind(0), p14(0), a(nullptr), b(nullptr), c(nullptr), d(0), p34(0) {}
        void Set(int newKind, const void* newA, const void* newB, const void* newC, int newD) { a = newA; b = newB; kind = newKind; c = newC; d = newD; }
        util::IntrusiveListNode link; int kind, p14; const void *a, *b, *c; int d, p34;
    };
    EventPool() : events(nullptr) {}
    void Initialize();                                                     // 0x115a9b0
    void Send(int kind, const void* a, const void* b, const void* c, int d) {
        if (unused.empty()) return;
        auto it = unused.begin(); Event& event = *it;
        unused.erase(it);
        event.Set(kind, a, b, c, d);
        used.push_back(event);
    }
    void Send(int kind) {
        if (unused.empty()) return;
        auto it = unused.begin(); Event& event = *it;
        unused.erase(it);
        
        event.a = nullptr; event.kind = kind; event.b = event.c = nullptr; event.d = 0;

        used.push_back(event);
    }
    Event* events; util::IntrusiveList<Event, 0> used, unused;
};
struct VariableSet {
    VariableSet() : machine(nullptr), pool(nullptr) {}
    void Finalize();                                                       // 0x117e2b0
    bool Add(const ResVariable* resource);                                 // 0x117e3a0
    Variable* Create(const char* name, float initial, float minimum, float maximum);
    Variable* CreateUnique(const char* name, float initial, float minimum, float maximum);
    Pane* FindPane(const char* name) const;
    void NotifyLayers3(Variable* v, const char* name) { NotifyLayers(name, v); }
    float GetValue(const char* name) const { return Get(name)->value; }
    Variable* Get(const char* name) const { for (auto it = variables.begin(); it != variables.end(); ++it) if (strcmp(it->name, name) == 0) return &*it; return nullptr; }
    void Initialize(Variable* variable, const char* name, int kind, float initial, float minimum, float maximum);         // 0x117dec0
    Variable* Find(const char* name) const;                                // 0x117e5d0
    Variable* FindForWrite(const char* name);                              // 0x117e650
    void NotifyVariable(Variable::Observer* observer, float previous, float value);   // 0x117e630
    void NotifyLayers2(Variable* variable) { pool->Send(7, variable->name, variable, nullptr, 1); }
    void NotifyLayers(const char* name, Variable* variable);               // 0x117e6b0
    bool SetValue(const char* name, float value);                          // 0x117e990
    StateMachine* machine; EventPool* pool; util::IntrusiveList<Variable, 0> variables;
};
// What a layer moves: one track for each value of a pane, a state holds one set of values for each track.
struct Track {                                                             // 0x38 bytes
    struct Item { Item() : signature(0), count(0), data(nullptr) {} u32 signature; int count; u8* data; };
    Track() : name(nullptr), kind(0), index(0), type(0), count(0), items(nullptr), p30(nullptr) {}
    void Initialize(const char* name, int kind, int index, int type, u32 signature, int count, const u8* data);          // 0x115bd00
    util::IntrusiveListNode link; char* name; int kind; u8 index, type; int count; Item* items; const void* p30;
};
struct TrackValues {                                                       // 0x20 bytes
    struct Item { Item() : count(0), values(nullptr) {} int count; float* values; };
    void Finalize() {
        for (int i = 0; i < count; ++i) if (items[i].values) Layout::FreeMemory(items[i].values);
        if (items) Layout::FreeMemory(items);
    }
    void Set(const float* from) { for (int i = 0; i < count; ++i) for (int k = 0; k < items[i].count; ++k) items[i].values[k] = k < 4 ? from[k] : 0.0f; }
    util::IntrusiveListNode link; int count; Item* items;
};
struct TrackValueList : util::IntrusiveList<TrackValues, 0> {
    TrackValues* Get(int index) const { int i = 0; for (auto it = begin(); it != end(); ++it, ++i) if (i == index) return &*it; return nullptr; }
};
void CreateTrackValues(TrackValueList* values, const util::IntrusiveList<Track, 0>& tracks);                             // 0x115c1a0
struct State {                                                             // 0x28 bytes
    State() : name(nullptr) {}
    void Initialize(const char* name, const util::IntrusiveList<Track, 0>& tracks);                                      // 0x115c380
    void Finalize();                                                       // 0x1169020
    util::IntrusiveListNode link; char* name; TrackValueList values;
};
class TransitionCondition { public: TransitionCondition() : kind(0) {} virtual ~TransitionCondition(); virtual bool IsSatisfied(const struct TransitionEvent& event) const; u8 kind; };       // 0x10
struct TransitionEvent { UNKNOWN(0, 0x10); int kind; union { const void* values[3]; struct { const char* name; const struct Variable* variable; }; }; };             // 0x10, 0x18, a guess
class Condition0 : public TransitionCondition { public: Condition0() {} virtual ~Condition0(); };                         // table 0x1c84598
class LayerCondition : public TransitionCondition { public: LayerCondition() {} void SetLayer(const ResLayer* to) { layer = to; } const ResLayer* layer; };
class Condition1 : public LayerCondition { public: Condition1() {} virtual ~Condition1(); virtual bool IsSatisfied(const TransitionEvent& event) const; };   // 0x1c845e8
class Condition2 : public LayerCondition { public: Condition2() {} virtual ~Condition2(); virtual bool IsSatisfied(const TransitionEvent& event) const; };   // 0x1c84628
class Condition3 : public TransitionCondition { public: Condition3() {} virtual ~Condition3(); };                         // 0x1c84668
class ConditionNames : public TransitionCondition { public: ConditionNames() : first(nullptr), second(nullptr), resource(nullptr) {} virtual ~ConditionNames(); virtual bool IsSatisfied(const TransitionEvent& event) const; const void *first, *second; const ResCondition* resource; };   // 0x1c846a8
class ConditionVariable : public TransitionCondition {                      // 0x1c846e8
public:
    ConditionVariable() : compare(0), value(0.0f), previous(0.0f), changed(0) {}
    virtual ~ConditionVariable();
    virtual bool IsSatisfied(const TransitionEvent& event) const;
    void SetValue(float to) { if (value != to) value = to; }
    char name[0x1b]; int compare; float value, previous; int changed;
};
class ConditionTarget : public TransitionCondition { public: ConditionTarget(const ResLayer* layer, const char* name) : layer(layer), name(name) {} virtual ~ConditionTarget(); const ResLayer* layer; const char* name; };   // 0x1c84728
class Condition8 : public TransitionCondition { public: Condition8() {} virtual ~Condition8(); };                         // 0x1c84768
struct Transition {                                                        // 0x40 bytes
    template <class T> struct Header {                                     // both keys and their lists begin with it
        Header() : a(0), b(0), c(0), d(0) {}
        void Set(T newA, T newB, u8 newC, int newD) { a = newA; b = newB; c = newC; d = newD; }
        T a, b; u8 c; int d;
    };
    struct Key : Header<float> {                                           // 0x38 bytes, a is the frame and b the rate
        Key() : linked(false) {}
        void Initialize(const ResKey& from) {
            Set(from.frame, 1.0f, from.b8, from.p4); linked = from.hasLink != 0;
            if (linked) { link = from.link; kind = from.hasLink; names[0] = from.names[0]; names[1] = from.names[1]; names[2] = from.names[2]; }
            else { values[0] = from.values[0]; values[1] = from.values[1]; values[2] = from.values[2]; values[3] = from.values[3]; }
        }
        union { int values[4]; struct { int link, kind; const char* names[3]; }; }; bool linked;
    };
    struct Frame : Header<int> {                                           // 0x20 bytes
        Frame() : count(0), data(nullptr) {}
        Key* GetKey(int i) const { return i < count ? &data[i] : nullptr; }
        void Create(int a, int b, u8 c, int d, int size) { Set(a, b, c, d); count = size; data = Layout::NewArray<Key>(size); }
        void Create(int size) { count = size; data = Layout::NewArray<Key>(size); }
        int count; Key* data;
    };
    struct Curves {
        Curves() : p0(0), count(0), frames(nullptr) {}
        void Finalize() {
            if (frames) {
                for (int i = 0; i < count; ++i) { Frame& frame = frames[i]; if (frame.data) Layout::FreeMemory(frame.data); frame.data = nullptr; frame.count = 0; }
                if (frames) Layout::FreeMemory(frames);
            }
            frames = nullptr; count = 0;
        }
        Frame* GetFrame(int i) const { return &frames[i]; }
        int p0, count; Frame* frames;
    };
    Transition() : from(nullptr), to(nullptr), name(nullptr), b28(false), b29(false), b2a(false), condition(nullptr), curves(nullptr) {}
    void Initialize(const char* from, const char* to, const char* name, bool b28, bool b29, bool b2a);                  // 0x115c620
    void SetCondition(TransitionCondition* to) { condition = to; }
    void Finalize();                                                       // 0x1168f30
    util::IntrusiveListNode link; char *from, *to, *name; bool b28, b29, b2a; TransitionCondition* condition; Curves* curves;
};
class TrackBinder {                                                        // table 0x1c858f8
public:
    TrackBinder() : group(nullptr), layout(nullptr), resource(nullptr), animation(nullptr) {}
    virtual AnimTransformBasic* CreateAnimation();                         // 0x117d4b0
    void Initialize(Layout* layout, const util::IntrusiveList<Track, 0>& tracks);                                        // 0x117d340
    void Finalize();                                                       // 0x117d400
    void* ReleaseResource();                                               // 0x117d460
    Group* group; Layout* layout; void* resource; AnimTransformBasic* animation;
};
struct Playing {                                                           // 0x40 bytes
    Playing() : p10(nullptr), p18(nullptr), p20(nullptr), b28(false), b29(false), b2a(false), p30(nullptr), p38(nullptr) {}
    util::IntrusiveListNode root; void *p10, *p18, *p20; bool b28, b29, b2a; void *p30, *p38;
};
struct Layer {                                                             // 0x140 bytes
    Layer() : layout(nullptr), name(nullptr), state(nullptr), p80(nullptr), p108(0), b10c(false), b10d(false), b10e(false), noAnimation(false), pane(nullptr), mode(0) { playing[0].b28 = true; playing[1].b28 = true; b10e = false; b10d = false; }
    void Initialize(gfx::Device* device, Layout* layout, const char* name);                                              // 0x115b280
    void Start();                                                          // 0x115bc20
    void ApplyMaterial(Material* material, const Track* track, const TrackValues* values, int item);                      // 0x117d620
    void Apply(const Track* track, const TrackValues* values);             // 0x117d790
    void SetState(State* state);                                           // 0x117de20
    void Finalize();                                                       // 0x1168cd0
    util::IntrusiveListNode link; Layout* layout; char* name; State* state;                                              // 0
    util::IntrusiveList<State, 0> states; util::IntrusiveList<Track, 0> tracks;                                          // 0x28
    TrackBinder binder;                                                    // 0x48
    util::IntrusiveList<Transition, 0> transitions; void* p80;                                                           // 0x70
    Playing playing[2];                                                    // 0x88
    int p108; bool b10c, b10d, b10e, noAnimation;                          // 0x108
    Pane* pane; UNKNOWN(118, 0x128); int mode;                             // 0x110
    TrackValueList values;                                                 // 0x130
    void ClearFlags() { b10d = false; b10e = false; }
    bool HasPanes(const Layout* layout) const {
        for (auto it = tracks.begin(); it != tracks.end(); ++it) if (!layout->rootPane->FindPaneByName(it->name, true)) return false;
        return true;
    }
    bool HasTrack(int kind) const {
        for (auto it = tracks.begin(); it != tracks.end(); ++it) if (it->kind == kind) return true;
        return false;
    }
    State* FindState(const char* name) const {
        for (auto it = states.begin(); it != states.end(); ++it) if (strcmp(it->name, name) == 0) return &*it;
        return nullptr;
    }
};
class LayerListener { public: virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual void OnChange(const char* machine, const char* layer, float previous, float value); };
class MachineControl {                                                     // table 0x1c85920
public:
    explicit MachineControl(StateMachine* machine) : machine(machine) {}
    void Request(const void* value, const char* a, const char* b);                 // 0x117e720
    void Decide(const char* pane, int kind);                               // 0x117e790
    void OnValueChange(const char* pane, float previous, float value);     // 0x117e890
    virtual ~MachineControl();
    StateMachine* machine;
};
class StateMachine {                                                       // 0xe8 bytes
public:
    static StateMachine* Get(Pane* pane) { PaneExtension* extension = pane->GetExtensionData(0x13); return extension ? static_cast<StateMachine*>(extension->value) : nullptr; }
    StateMachine() : layout(nullptr), name(nullptr), current(nullptr), active(false), candidateCount(0), user(nullptr), control(nullptr), listener(nullptr), enabled(false) {}
    void Finalize();                                                       // 0x1166be0
    void SetVariable(const char* name, float value);                       // 0x117dd10
    void SetUser(const void* data, int count) { user = static_cast<const char (*)[0x80]>(data); userCount = count; }
    int FindCandidate(const char* pane) const { for (int i = 0; i < candidateCount; ++i) if (strcmp(candidates[i]->name, pane) == 0) return i; return -1; }
    struct User { UNKNOWN(0, 0x40); char part[0x20], variable[0x20]; };
    const User* GetUser(int i) const { return &reinterpret_cast<const User*>(user)[i]; }
    Layout* layout; const char* name;                                      // 0
    util::IntrusiveList<Layer, 0> layers;                                  // 0x10
    void* current; bool active; Pane* candidates[8]; int candidateCount;   // 0x20
    EventPool pool;                                                        // 0x78
    VariableSet variables; const char (*user)[0x80]; int userCount;        // 0xa0
    MachineControl* control; LayerListener* listener; bool enabled;        // 0xd0
};
struct StateMachineBuilder {
    void Build(StateMachine* machine, ResStateMachine* resource);          // 0x1157d10
    void Relocate(ResStateMachine* resource, char* base);                  // 0x115a5c0
    Layer* CreateLayer(const ResLayer* resource);                          // 0x115a840
    void CreateTracks(Layer* layer, const ResLayer* resource);             // 0x115aeb0
    void CreateStates(Layer* layer, const ResLayer* resource);             // 0x115b5d0
    void CreateTransitions(Layer* layer, const ResLayer* resource);        // 0x115b800
    void CreateCondition(Transition* transition, const ResLayer* layer, const ResTransition* resource);                  // 0x115cd90
    gfx::Device* device; Layout* layout;
};
void ClampValue(float* value, float minimum, float maximum);               // 0x1174e10, name is a guess
struct CurveKey { float Get(float t) const { return this ? start + (end - start) * t : 0.0f; } float position, x2, y2, x1, y1, start, end; u8 last : 1; };    // 0x20 bytes: a part of a curve, with the two inner points of its Bezier curve
struct Curve { float Evaluate(float position) const;                       // 0x117ecb0
    u16 count; union { const CurveKey* keys; float value; }; };
float SolveCurve(const CurveKey* key, float x);                            // 0x117eab0
class PaneFactory { public: virtual void V0(); virtual void V8(); virtual Pane* CreatePane(BuildResult* result, gfx::Device* device, u32 kind, const void* block, const void* property, const BuildArgSet& args);       // 0x1154c40
    virtual Pane* ClonePane(const Pane* pane, gfx::Device* device, Layout* layout, const RenderTargetStack* stack);                          // 0x18, 0x1155790, a guess
    virtual Pane* ClonePaneTree(const Pane* pane, Layout* partsLayout, gfx::Device* device, Layout* layout, RenderTargetStack* stack);       // 0x20, 0x1155830, a guess
    virtual Pane* CopyPane(const Pane* pane, gfx::Device* device, Layout* layout, const RenderTargetStack* stack);                           // 0x28, 0x1154f10, a guess
    };
} }
namespace nn { namespace ui2d {
class ControlAnimator : public AnimTransformBasic {                        // table 0x1c847a8; the name is a guess
public:
    ControlAnimator();                                                     // 0x115d8d0
    virtual ~ControlAnimator();
    enum { PlayOnce, PlayLoop, PlayRoundTrip }; enum { Ended = 1, TurnedAtMax = 2, TurnedAtMin = 4, StatusMask = 0xf };
    virtual void SetFrame(float step);                                     // 0x115db50, moves on by a step
    virtual void Play(int type, float speed);                              // 0xb8, 0x115d920
    virtual void PlayAuto(float speed);                                    // 0xc0, 0x115d9e0
    virtual void PlayFromCurrent(int type, float speed);                   // 0xc8, 0x115da20
    virtual void Stop(float frame);                                        // 0xd0, 0x115dab0
    virtual void StopAtCurrent(); virtual void StopAtStart(); virtual void StopAtEnd(); virtual void VF0(); virtual void VF8();      // 0xd8
    virtual void UnbindOwn();                                              // 0x100, 0x115dcb0
    void PlayFromRandomFrame(int type, float speed);                       // 0x115efe0
    void ClearStatus() { flags &= ~StatusMask; } bool CanPlay(int type, float value) const;
    float speed; int playType; u32 flags;                                  // 0x3c
};
class GroupAnimator : public ControlAnimator {                             // table 0x1c84a08; the name is a guess
public:
    GroupAnimator() : list(nullptr), count(0) {}
    virtual ~GroupAnimator();
    void Initialize(const AnimResource& resource, GroupContainer* groups, Group** memory, bool enabled);              // 0x115dcd0
    Group** list; int count;        // 0x48
};
class PartLayout : public Layout { public: NN_RUNTIME_TYPEINFO(Layout) PartLayout(gfx::Device* device, const PartLayout& source, PartLayout* owner, const char* rootName, RenderTargetStack* stack); UNKNOWN(60, 0x88);      // 0x115e4c0
    class AnimatorOwner* GetAnimators() const { return *reinterpret_cast<class AnimatorOwner* const*>(reinterpret_cast<const u8*>(this) + 0x60); } };  // table 0x1c84b68, name is a guess
class PlainAnimator : public ControlAnimator { public: PlainAnimator() : p48(nullptr) {} virtual ~PlainAnimator(); void* p48; };       // table 0x1c848d8, 0x50 bytes; the name is a guess
class PartAnimator : public ControlAnimator {                              // table 0x1c84c58, 0x70 bytes; the name is a guess
public:
    PartAnimator();                                                        // 0x115ebd0
    virtual ~PartAnimator();
    virtual void SetEnabled(bool value);                                   // 0x115ec50
    void Initialize(const AnimResource& resource, class PartLayout* layout, GroupContainer* groups, bool enabled);      // 0x115ecc0
    void PlayFromRandomFrame();                                            // 0x115f1b0
    virtual void SetFrame(float step);                                     // 0x115f250
    void Notify(int kind);
    util::IntrusiveListNode activeLink; class PartLayout* layout; const struct ResAnimationTagBlock* tag; UNKNOWN(68, 0x70);     // 0x48, 0x58
};
class AnimatorOwner {                                                      // in a part at 0x60, a guess
public:
    void AddAnimator(PartAnimator* animator);                              // 0x1187470
    virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40();
    virtual void V48(); virtual void V50(); virtual void V58(); virtual void V60(); virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void OnAnimatorEvent(int kind, PartAnimator* animator);        // 0x88
};
} }
