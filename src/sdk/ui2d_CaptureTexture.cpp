// nn::ui2d::CaptureTexture: textures that panes are drawn into.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d.h"
#include <arm_neon.h>
// The graphics library calls the driver through pointers.
namespace nn { namespace gfx { struct NVNtexture; struct NVNcommandBuffer; } }
struct NVNtextureView { u64 data[5]; };
struct NVNcopyRegion { int xoffset, yoffset, zoffset, width, height, depth; };
extern "C" {
extern int (*pfnc_nvnTextureGetTarget)(const nn::gfx::NVNtexture* texture);
extern void (*pfnc_nvnTextureViewSetDefaults)(NVNtextureView* view);
extern void (*pfnc_nvnTextureViewSetLevels)(NVNtextureView* view, int base, int count);
extern void (*pfnc_nvnCommandBufferCopyTextureToTexture)(nn::gfx::NVNcommandBuffer* commands, const nn::gfx::NVNtexture* from, const NVNtextureView* fromView, const NVNcopyRegion* fromRegion, const nn::gfx::NVNtexture* to, const NVNtextureView* toView, const NVNcopyRegion* toRegion, int flags);
}
inline int nvnTextureGetTarget(const nn::gfx::NVNtexture* texture) { return pfnc_nvnTextureGetTarget(texture); }
inline void nvnTextureViewSetDefaults(NVNtextureView* view) { pfnc_nvnTextureViewSetDefaults(view); }
inline void nvnTextureViewSetLevels(NVNtextureView* view, int base, int count) { pfnc_nvnTextureViewSetLevels(view, base, count); }
inline void nvnCommandBufferCopyTextureToTexture(nn::gfx::NVNcommandBuffer* commands, const nn::gfx::NVNtexture* from, const NVNtextureView* fromView, const NVNcopyRegion* fromRegion, const nn::gfx::NVNtexture* to, const NVNtextureView* toView, const NVNcopyRegion* toRegion, int flags) {
    pfnc_nvnCommandBufferCopyTextureToTexture(commands, from, fromView, fromRegion, to, toView, toRegion, flags);
}
namespace nn { namespace ui2d {
namespace { template <class T> T Max(T a, T b) { return a > b ? a : b; } }
// OPEN 0x1155e60 _ZN2nn4ui2d14CaptureTextureC2EPKc: two stores swapped (scale before format)
CaptureTexture::CaptureTexture(const char* text)
    : RenderTargetTexture(text), second(Layout::NewObj<RenderTarget>()),  layout(nullptr), pane(nullptr), filter(0), format(0xb01), captureFrameBuffer(0), firstFrameOnly(0), sizeKnown(0), drawn(0), rest(0) {
    scale = 1.0f;
}

// 0x1155f00 _ZN2nn4ui2d14CaptureTextureD2Ev
// 0x1155f20 _ZN2nn4ui2d14CaptureTextureD0Ev
CaptureTexture::~CaptureTexture() { NN_SDK_ASSERT(second == nullptr); }

// 0x1155f60 _ZN2nn4ui2d14CaptureTexture10InitializeEPNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_17ResCaptureTextureEPNS0_4PaneE
void CaptureTexture::Initialize(gfx::Device* device, Layout* owner, const ResCaptureTexture* resource, Pane* source) {
    layout = owner; pane = source;
    if (resource->captureFrameBuffer) captureFrameBuffer = 1;
    if (resource->firstFrameOnly) firstFrameOnly = 1;
    format = resource->format;
    clearColor.Set(resource->clearColor.x, resource->clearColor.y, resource->clearColor.z, resource->clearColor.w);
    filter = resource->filter;
    scale = GetTextureScale(resource);
    if (firstFrameOnly) CreateTargets(device, layout, 0);
}

// 0x1156010 _ZN2nn4ui2d14CaptureTexture13CreateTargetsEPNS_3gfx6DeviceEPNS0_6LayoutEi
bool CaptureTexture::CreateTargets(gfx::Device* device, Layout* owner, int slot) {
    const Size size = pane->size;
    int width = Max(static_cast<int>(size.width), 1), height = Max(static_cast<int>(size.height), 1);
    ImageInfo info;
    info.SetWidth(width); info.SetHeight(height);
    info.SetFormat(format); info.SetAccess(0xa0); info.SetDimension(2); info.SetMipCount(1);
    if (!second->IsInitialized()) CreateRenderTarget(second, device, owner, info, slot);
    width = Max(static_cast<int>(size.width * scale), 1); height = Max(static_cast<int>(size.height * scale), 1);
    info.SetWidth(width); info.SetHeight(height);
    if (!target->IsInitialized()) CreateRenderTarget(target, device, owner, info, slot);
    if (second->slot == 0 && target->slot == 0) sizeKnown = 1;
    return true;
}

// OPEN 0x1156160 _ZN2nn4ui2d14CaptureTexture10InitializeEPNS_3gfx6DeviceEPNS0_6LayoutEPKS1_PNS0_4PaneE: the load in both branches is not merged by the game's compiler
void CaptureTexture::Initialize(gfx::Device* device, Layout* owner, const CaptureTexture* source, Pane* sourcePane) {
    layout = owner; pane = sourcePane;
    if (source->captureFrameBuffer) captureFrameBuffer = 1;
    if (source->firstFrameOnly) firstFrameOnly = 1;
    format = source->format;
    clearColor = source->clearColor;
    filter = source->filter; scale = source->scale;
    if (firstFrameOnly) CreateTargets(device, layout, 0);
}

// 0x11561d0 _ZN2nn4ui2d14CaptureTexture8FinalizeEPNS_3gfx6DeviceE
void CaptureTexture::Finalize(gfx::Device* device) {
    if (second) { second->Finalize(device); Layout::DeleteObj(second); second = nullptr; }
    RenderTargetTexture::Finalize(device);
}

// OPEN 0x1156240 _ZN2nn4ui2d14CaptureTexture4DrawEPNS_3gfx6DeviceERNS0_8DrawInfoERNS2_13CommandBufferE: nine words, only the registers of three saved values
void CaptureTexture::Draw(gfx::Device* device, DrawInfo& info, gfx::CommandBuffer& commands) {
    if (!pane->NeedsCapture()) return;
    const bool ownDraw = pane->HasExtension(17);
    if (ownDraw && !pane->calculated) return;
    if (firstFrameOnly) { if (drawn) return; drawn = 1; }
    if (!sizeKnown) {
        if (second->IsInitialized()) second->Finalize(device);
        if (target->IsInitialized()) target->Finalize(device);
        CreateTargets(device, layout, 1);
    }
    gfx::ColorTargetView* view = second->GetColorTargetView();
    commands.ClearColor(view, clearColor.v.x, clearColor.v.y, clearColor.v.z, clearColor.v.w, nullptr);
    if (captureFrameBuffer) CopyFrameBuffer(info, commands);
    commands.SetRenderTargets(1, &view, nullptr);
    commands.SetViewportScissorState(second->GetViewportScissorState());
    
    const ScissorInfo oldScissor = info.scissor; gfx::ColorTargetView* const oldTarget = info.colorTarget; const ViewportInfo oldViewport = info.viewport;
    ScissorInfo scissor; ViewportInfo viewport;
    const int width = pane->size.width, height = pane->size.height;
    SetViewport(&viewport, &scissor, Max(width, 1), Max(height, 1));
    info.colorTarget = view; info.viewport = viewport; info.scissor = scissor;
    if (ownDraw) pane->DrawSelf(info, commands); else pane->DrawChildren(info, commands);
    CopyToTarget(info, commands);
    info.colorTarget = oldTarget; info.viewport = oldViewport; info.scissor = oldScissor;
    info.ResetVertexState();
    info.stateLoaded = true;
}

inline float32x4_t TransformPosition(const Matrix34x& m, const util::Float3& v) {
    const float x = v.x, y = v.y, z = v.z;
    const float32x4_t r0 = m.m[0], r1 = m.m[1], r2 = m.m[2], zero = vdupq_n_f32(0.0f);
    const float32x4x2_t a = vzipq_f32(r0, r2), b = vzipq_f32(r1, zero);
    const float32x4x2_t c = vzipq_f32(a.val[0], b.val[0]), d = vzipq_f32(a.val[1], b.val[1]);
    const float32x4_t p = { x, y, z, 0.0f };
    return vaddq_f32(d.val[1], vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(c.val[0], p, 0), c.val[1], p, 1), d.val[0], p, 2));
}

// OPEN 0x11564b0 _ZN2nn4ui2d14CaptureTexture15CopyFrameBufferERKNS0_8DrawInfoERNS_3gfx13CommandBufferE: load order around the position of the pane and in the copy of the region
void CaptureTexture::CopyFrameBuffer(const DrawInfo& info, gfx::CommandBuffer& commands) {
    const int bufferWidth = info.frameBufferWidth, bufferHeight = info.frameBufferHeight;
    gfx::TextureSubresource subresource = {}; subresource.SetDefault();
    gfx::TextureCopyRegion from = {}, to = {};
    from.SetDefault(); to.SetDefault();
    const float32x4_t position = TransformPosition(pane->parent->globalMatrix, pane->translate);
    int width = static_cast<int>(pane->size.width), height = static_cast<int>(pane->size.height);
    int x = bufferWidth / 2 - width / 2 + static_cast<int>(position[0]);
    int y = bufferHeight / 2 - static_cast<int>(position[1]) - height / 2;
    int toX = 0, toY = 0;
    if (x < 0) { toX = -x; width += x; x = 0; }
    if (y < 0) { toY = -y; height += y; y = 0; }
    if (x + width > bufferWidth) width += bufferWidth - (x + width);
    if (y + height > bufferHeight) height += bufferHeight - (y + height);
    if (y >= bufferHeight || x >= bufferWidth || x + width <= 0 || y + height <= 0) return;
    const bool lowerLeft = info.originLowerLeft;
    if (lowerLeft) y = bufferHeight - (y + height);
    int fromX, fromY, fromWidth, fromHeight;
    if (info.viewport.width == 0.0f && info.viewport.height == 0.0f) {
        fromX = x; fromY = bufferHeight - height - y; fromWidth = width; fromHeight = height;
    } else {
        const float left = info.viewport.x, top = info.viewport.y;
        const float scaleX = info.viewport.width / static_cast<float>(bufferWidth), scaleY = info.viewport.height / static_cast<float>(bufferHeight);
        fromX = static_cast<int>(scaleX * static_cast<float>(x) + left);
        fromY = static_cast<int>(scaleY * static_cast<float>(bufferHeight - height - y) + top);
        fromWidth = static_cast<int>(scaleX * static_cast<float>(width));
        fromHeight = static_cast<int>(scaleY * static_cast<float>(height));
    }
    from.SetOffset(fromX, fromY); from.SetSize(fromWidth, fromHeight);
    const gfx::Texture* source = info.frameBuffer; gfx::Texture* image = second->texture;
    if (!lowerLeft) {
        const int kind = nvnTextureGetTarget(source->native);
        NVNcopyRegion fromRegion;
        fromRegion.xoffset = from.offsetU; fromRegion.yoffset = from.offsetV; fromRegion.zoffset = from.offsetW; fromRegion.depth = 1;
        fromRegion.width = from.width; fromRegion.height = from.height;
        NVNcopyRegion toRegion;
        toRegion.xoffset = toX;
        if (kind == 3) {
            toRegion.yoffset = subresource.arrayIndex; toRegion.zoffset = 0;
        } else {
            toRegion.yoffset = toY;
            if (kind == 4 || kind == 6) toRegion.zoffset = subresource.arrayIndex; else toRegion.zoffset = 0;
        }
        toRegion.width = width; toRegion.height = height; toRegion.depth = 1;
        NVNtextureView fromView, toView;
        nvnTextureViewSetDefaults(&fromView); nvnTextureViewSetLevels(&fromView, from.mipLevel, 1);
        nvnTextureViewSetDefaults(&toView); nvnTextureViewSetLevels(&toView, subresource.mipLevel, 1);
        nvnCommandBufferCopyTextureToTexture(commands.native, source->native, &fromView, &fromRegion, image->native, &toView, &toRegion, 8);
    } else {
        to.SetOffset(toX, toY); to.SetSize(width, height);
        commands.BlitImage(image, to, source, from, 0);
    }
}

// 0x1156810 _ZN2nn4ui2d14CaptureTexture12CopyToTargetERKNS0_8DrawInfoERNS_3gfx13CommandBufferE
void CaptureTexture::CopyToTarget(const DrawInfo& info, gfx::CommandBuffer& commands) {
    const DrawInfo::CopyCallback callback = info.copyCallback;
    RenderTarget* const target = this->target;
    if (callback && callback(commands, target->GetColorTargetView(), &target->p8, &second->p8, target->GetViewportScissorState(), pane, info.copyUser)) return;
    gfx::TextureCopyRegion to = {}; to.SetDefault();
    to.SetOffset(0, 0); to.width = target->GetSize().width; to.height = target->GetSize().height;
    gfx::TextureCopyRegion from = {}; from.SetDefault();
    from.SetOffset(0, 0); from.width = second->GetSize().width; from.height = second->GetSize().height;
    commands.BlitImage(target->texture, to, second->texture, from, 0);
}

// 0x1156ac0 _ZN2nn4ui2d14CaptureTexture10ResetDrawnEv
void CaptureTexture::ResetDrawn() { drawn = 0; }
} }
