// nn::ui2d::VectorTexture: a texture that the vector graphics of a layout are drawn into. Apart from the class itself all names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
namespace nn { namespace gfx { class DepthStencilView; } namespace ui2d {
struct MultisampleInfo { void SetDefault(); u8 sampleCount, p1; u16 flags; int sampleMask; };        // 0x113dfc0
struct RasterizerInfo { RasterizerInfo() { memset(this, 0, sizeof *this); SetDefault(); } void SetDefault(); u8 fillMode, frontFace, cullMode, primitiveKind; u16 isRasterEnabled : 1, isMultisampleEnabled : 1, isDepthClipEnabled : 1, isScissorEnabled : 1, rest : 12; UNKNOWN(6, 0x18); MultisampleInfo multisample; UNKNOWN(20, 0x40); };        // 0x113dfe0
struct SampleState { SampleState(); ~SampleState(); void Initialize(gfx::Device* device, const RasterizerInfo& info); void Finalize(gfx::Device* device); u64 data[6]; };       // 0x1146240, 0x1146250, 0x1146260, 0x1146430
struct DepthViewInfo { DepthViewInfo() { memset(this, 0, sizeof *this); SetDefault(); } void SetDefault(); u8 dimension; UNKNOWN(1, 0x18); void* texture; UNKNOWN(20, 0x30); };        // 0x113e230
extern bool (*g_AllocateDepth)(void** texture, void** memory, void** pool, void* layout, const ImageInfo* info, void* user, int kind);       // 0x1c95ab0
extern void (*g_FreeDepth)(void* texture, void* memory, void* pool, void* layout, void* user, int kind); extern void* g_DepthUser;       // 0x1c95ac0, 0x1c95ab8
namespace vg {
class LayerBase { public: virtual ~LayerBase(); };
class Layer : public LayerBase { public: virtual ~Layer(); virtual void Initialize(gfx::Device* device, Layout* layout, int width, int height); virtual void Finalize(gfx::Device* device); virtual void Calculate(DrawInfo& info, const Matrix4& view, float time); virtual void Draw(DrawInfo& info, Shader* shader, gfx::CommandBuffer& commands); };
inline void PathMemory::Finalize() { if (start != nullptr) { Layout::FreeMemory(start); start = nullptr; size = 0; next = nullptr; } }
inline void Graphics::Finalize(gfx::Device* device) { if (root != nullptr) { root->Finalize(device); root->~Layer(); root = nullptr; } if (resource != nullptr) { resource = nullptr; } memory.Finalize(); }
inline float32x4_t MakeRow(float x, float y, float z, float w) { const float32x2_t a = { x, y }, b = { z, w }; return vcombine_f32(a, b); }
inline void SetOrtho(Matrix4* out, float left, float right, float bottom, float top) {
const float w = 1.0f / (right - left), h = 1.0f / (top - bottom); out->v[0] = MakeRow(2.0f * w, 0.0f, 0.0f, -(right + left) * w); out->v[1] = MakeRow(0.0f, 2.0f * h, 0.0f, -(top + bottom) * h); out->v[2] = float32x4_t{ 0.0f, 0.0f, -0.002f, -0.0f }; out->v[3] = float32x4_t{ 0.0f, 0.0f, 0.0f, 1.0f };
}
}
// 0x1186840 _ZN2nn4ui2d13VectorTextureC2EPKc
VectorTexture::VectorTexture(const char* name) : RenderTargetTexture(name), time(0.0f), sampleCount(0), flags(0), depthTexture(nullptr), depthMemory(nullptr), depthMemoryPool(nullptr) {
    clearColor.x = clearColor.y = clearColor.z = clearColor.w = 0.0f; isVisible = true; isChanged = false; sampleTarget = nullptr; sampleState = nullptr;
}
// 0x1186910 _ZN2nn4ui2d13VectorTextureC2EPKS1_PNS_3gfx6DeviceEPNS0_6LayoutE
VectorTexture::VectorTexture(const VectorTexture* source, gfx::Device* device, Layout* layout) : RenderTargetTexture(source->name), time(0.0f), sampleCount(0), flags(0), depthTexture(nullptr), depthMemory(nullptr), depthMemoryPool(nullptr) {
    clearColor.x = clearColor.y = clearColor.z = clearColor.w = 0.0f; isVisible = true; isChanged = false; sampleTarget = nullptr; sampleState = nullptr;
    graphics.Copy(source->graphics, device, layout); sampleCount = source->sampleCount; CreateTargets(device, layout);
}
// 0x1186cd0 _ZN2nn4ui2d13VectorTextureD2Ev
VectorTexture::~VectorTexture() {}
// 0x1186d50 _ZN2nn4ui2d13VectorTexture10InitializeEPmPNS_3gfx6DeviceEPNS0_16ResourceAccessorEPNS0_6LayoutEPKNS0_16ResVectorTextureEPKcPKv
bool VectorTexture::Initialize(size_t* constantSize, gfx::Device* device, ResourceAccessor* accessor, Layout* layout, const ResVectorTexture* resource, const char* name, const void* data) {
    char text[71]; util::SNPrintf(text, sizeof text, "%s_%d", name, resource->index);
    switch (static_cast<u16>(resource->antialias)) { case 1: sampleCount = 2; break; case 2: sampleCount = 4; break; case 3: sampleCount = 8; break; default: sampleCount = 0; break; }
    graphics.Initialize(constantSize, device, layout, accessor, static_cast<const vg::ResFile*>(data), 0, 0); CreateTargets(device, layout); return true;
}
// 0x1186e30 _ZN2nn4ui2d13VectorTexture8FinalizeEPNS_3gfx6DeviceE
void VectorTexture::Finalize(gfx::Device* device) { DeleteTargets(device); graphics.Finalize(device); RenderTargetTexture::Finalize(device); }
// 0x1186ec0 _ZN2nn4ui2d13VectorTexture13DeleteTargetsEPNS_3gfx6DeviceE
void VectorTexture::DeleteTargets(gfx::Device* device) {
    depthView.Finalize(device); g_FreeDepth(depthTexture, depthMemory, depthMemoryPool, nullptr, g_DepthUser, 0); depthMemory = nullptr; depthMemoryPool = nullptr; depthTexture = nullptr;
    if (sampleState != nullptr) { sampleState->Finalize(device); Layout::DeleteObj(sampleState); sampleState = nullptr; }
    if (sampleTarget != nullptr) { sampleTarget->Finalize(device); Layout::DeleteObj(sampleTarget); sampleTarget = nullptr; }
}
// OPEN 0x1186f90 _ZN2nn4ui2d13VectorTexture9CalculateERNS0_8DrawInfoE: 29 lines, the order of the instructions that build the rows of the matrix
void VectorTexture::Calculate(DrawInfo& info) {
    if (!isVisible || !isChanged) { return; }
    if (graphics.root == nullptr) { return; }
    const float width = graphics.resource->width, height = graphics.resource->height;
    if (info.originLowerLeft) { vg::SetOrtho(&graphics.shader.view, 0.0f, width, height, 0.0f); } else { vg::SetOrtho(&graphics.shader.view, 0.0f, width, 0.0f, height); }
    graphics.root->Calculate(info, graphics.shader.view, time);
}
// OPEN 0x1186a20 _ZN2nn4ui2d13VectorTexture13CreateTargetsEPNS_3gfx6DeviceEPNS0_6LayoutE: 4 words, order of the constants 2 and 1 in the second image info
void VectorTexture::CreateTargets(gfx::Device* device, Layout* layout) {
    const int width = static_cast<int>(graphics.resource->width), height = static_cast<int>(graphics.resource->height);
    if (sampleCount > 0) {
        sampleTarget = Layout::NewObj<RenderTarget>();
        { ImageInfo info; info.SetWidth(width); info.SetHeight(height); info.SetFormat(0xb01); info.SetAccess(0xa0); info.SetDimension(2); info.SetSampleCount(sampleCount); info.SetMipCount(1); if (!sampleTarget->IsInitialized()) { CreateRenderTarget(sampleTarget, device, layout, info, 0); } }
        RasterizerInfo state; state.cullMode = 0; state.isMultisampleEnabled = true; state.isDepthClipEnabled = true; state.isScissorEnabled = true; state.multisample.SetDefault(); state.multisample.sampleCount = sampleCount;
        sampleState = Layout::NewObj<SampleState>(); sampleState->Initialize(device, state);
    }
    { ImageInfo info; info.SetWidth(width); info.SetHeight(height); info.SetFormat(0xb01); info.SetAccess(0xa0); info.SetMipCount(1); info.SetDimension(2); if (!target->IsInitialized()) { CreateRenderTarget(target, device, layout, info, 0); } }
    ImageInfo info; info.SetWidth(width); info.SetHeight(height); info.SetFormat(0x1307); info.SetAccess(0x100); info.SetDimension(2); info.SetMipCount(1); info.SetDepth(1); info.SetSampleCount(sampleCount);
    g_AllocateDepth(&depthTexture, &depthMemory, &depthMemoryPool, nullptr, &info, g_DepthUser, 0);
    DepthViewInfo view; view.dimension = sampleCount > 0 ? 6 : 1; view.texture = depthTexture; new (static_cast<void*>(&depthView)) DepthView(); depthView.Initialize(device, view);
}
// 0x1187050 _ZN2nn4ui2d13VectorTexture4DrawEPNS_3gfx6DeviceERNS0_8DrawInfoERNS2_13CommandBufferE
void VectorTexture::Draw(gfx::Device* device, DrawInfo& info, gfx::CommandBuffer& commands) {
    if (!isChanged) { return; }
    isChanged = false; if (!isVisible) { return; }
    isVisible = false;
    gfx::ColorTargetView* const colorTarget = info.colorTarget; const void* const depth = info.resetTexture; const ScissorInfo scissor = info.scissor; const ViewportInfo viewport = info.viewport; const void* const state = info.resetRasterizerState;
    BeginDraw(info, commands);
    if (graphics.root != nullptr) { graphics.shader.textureCount = 0; graphics.root->Draw(info, &graphics.shader, commands); }
    info.colorTarget = colorTarget; info.resetTexture = depth; info.viewport = viewport; info.scissor = scissor; info.resetRasterizerState = state;
    info.ResetVertexState(); info.stateLoaded = true; info.LoadDepthState(commands);
    if (sampleTarget != nullptr) { commands.Resolve(target->texture, 0, 0, sampleTarget->GetColorTargetView(), nullptr); }
}
// 0x11871a0 _ZN2nn4ui2d13VectorTexture9BeginDrawERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void VectorTexture::BeginDraw(DrawInfo& info, gfx::CommandBuffer& commands) {
    RenderTarget* to = target; if (sampleTarget != nullptr) { to = sampleTarget; }
    ViewportInfo viewport; { const TextureSize size = to->GetSize(); viewport.SetDefault(); viewport.x = 0.0f; viewport.y = 0.0f; viewport.width = size.width; viewport.height = size.height; }
    ScissorInfo scissor; { const TextureSize size = to->GetSize(); scissor.SetDefault(); scissor.x = 0; scissor.y = 0; scissor.width = size.width; scissor.height = size.height; }
    gfx::ColorTargetView* const view = to->GetColorTargetView(); commands.ClearColor(view, clearColor.x, clearColor.y, clearColor.z, clearColor.w, nullptr);
    info.resetTexture = &depthView; info.colorTarget = view; info.viewport = viewport; info.scissor = scissor; if (sampleState != nullptr) { info.resetRasterizerState = sampleState; }
    info.LoadDepthState(commands);
}
} }
