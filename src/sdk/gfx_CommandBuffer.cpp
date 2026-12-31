// nn::gfx: what a command buffer hands to the driver: states, copies and clears. Names after nn::gfx as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx_State.h"
namespace nn {
namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }
#define NN_UNEXPECTED_DEFAULT ::nn::detail::UnexpectedDefaultImpl("", "", 0)
namespace gfx { namespace detail {
struct TextureSubresource { u16 mipLevel; int arrayIndex; };
struct TextureCopyRegion { int u, v, w, width, height, depth; u16 mipLevel; int arrayStart, arrayLength; };       // 0, 4, 8, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x20
struct BufferTextureCopyRegion { int bufferOffset, imageWidth, imageHeight; TextureCopyRegion region; };        // 0, 4, 8, 0xc
struct TextureArrayRange { int start, length; };
struct BufferData { u64 state; const NVNbuffer* buffer; };
class CommandBufferData {
public:
    enum { Target_3d = 2, Target_1dArray = 3, Target_2dArray = 4, Target_2dMultisampleArray = 6 };
    void SetRasterizerState(const RasterizerStateData* state); void SetBlendState(const BlendStateData* state); void SetRenderTargets(int count, const TextureViewData* const* views, const TextureViewData* depthStencil); void SetViewportScissorState(const ViewportScissorStateData* state);
    void CopyImage(TextureData* dest, const TextureSubresource& destSubresource, int destU, int destV, int destW, const TextureData* source, const TextureCopyRegion& region); void CopyBufferToImage(TextureData* dest, const BufferData* source, const BufferTextureCopyRegion& region); void CopyImageToBuffer(BufferData* dest, const TextureData* source, const BufferTextureCopyRegion& region);
    void BlitImage(TextureData* dest, const TextureCopyRegion& destRegion, const TextureData* source, const TextureCopyRegion& region, int flags); void ClearColor(TextureViewData* view, const float* color, const TextureArrayRange* range); void ClearDepthStencil(TextureViewData* view, float depth, int stencil, int mode);
    void Barrier(int states); void SetViewports(int first, int count, const ViewportStateInfo* infos); void SetScissors(int first, int count, const ScissorStateInfo* infos);
    u8 state, flags; u8 p2[0xb6]; NVNcommandBuffer* commands;               // 1, 0xb8
};
// 0x113eb40 _ZN2nn3gfx6detail17CommandBufferData18SetRasterizerStateEPKNS1_19RasterizerStateDataE
void CommandBufferData::SetRasterizerState(const RasterizerStateData* state) {
    nvnCommandBufferBindPolygonState(commands, &state->polygonState); nvnCommandBufferSetPolygonOffsetClamp(commands, state->offsetFactor, state->offsetUnits, state->offsetClamp); nvnCommandBufferBindMultisampleState(commands, state->multisampleState);
    if (state->flags & 1) { nvnCommandBufferSetSampleMask(commands, state->sampleMask); }
    nvnCommandBufferSetDepthClamp(commands, !(state->flags & 2)); nvnCommandBufferSetRasterizerDiscard(commands, !(state->flags & 4));
    if (flags & 2) { nvnCommandBufferSetConservativeRasterEnable(commands, (state->flags & 8) != 0); }
}
// 0x113ec40 _ZN2nn3gfx6detail17CommandBufferData13SetBlendStateEPKNS1_14BlendStateDataE
void CommandBufferData::SetBlendState(const BlendStateData* state) {
    const NVNblendState* target = state->targets;
    for (size_t i = 0, count = state->targetCount; i < count; ++i, ++target) { nvnCommandBufferBindBlendState(commands, target); }
    nvnCommandBufferBindChannelMaskState(commands, &state->channelMask); nvnCommandBufferBindColorState(commands, &state->colorState); nvnCommandBufferSetBlendColor(commands, state->blendColor);
}
// 0x113ee90 _ZN2nn3gfx6detail17CommandBufferData16SetRenderTargetsEiPKPKNS1_15TextureViewDataES5_
void CommandBufferData::SetRenderTargets(int count, const TextureViewData* const* views, const TextureViewData* depthStencil) {
    const NVNtexture* textures[8] = {}; const NVNtextureView* textureViews[8] = {};
    for (int i = 0; i < count; ++i) { if (const TextureViewData* view = views[i]) { textures[i] = view->texture; textureViews[i] = view->view; } }
    const NVNtexture* depthTexture = depthStencil != nullptr ? depthStencil->texture : nullptr; const NVNtextureView* depthView = depthStencil != nullptr ? depthStencil->view : nullptr;
    nvnCommandBufferSetRenderTargets(commands, count, textures, textureViews, depthTexture, depthView);
}
// 0x113ef90 _ZN2nn3gfx6detail17CommandBufferData23SetViewportScissorStateEPKNS1_24ViewportScissorStateDataE
void CommandBufferData::SetViewportScissorState(const ViewportScissorStateData* state) {
    nvnCommandBufferSetDepthRange(commands, static_cast<float>(state->nearZ), static_cast<float>(state->farZ)); nvnCommandBufferSetViewports(commands, 0, 1, state->viewport); nvnCommandBufferSetScissors(commands, 0, 1, state->scissor);
    if (state->count > 1) {
        const int count = state->count - 1; const float* viewports = state->arrays; const float* ranges = viewports + count * 4; const int* scissors = reinterpret_cast<const int*>(ranges + count * 2);
        nvnCommandBufferSetViewports(commands, 1, count, viewports); nvnCommandBufferSetDepthRanges(commands, 1, count, ranges); nvnCommandBufferSetScissors(commands, 1, count, scissors);
    }
}
namespace {
struct RegionExtent { int v, height, w, depth; };
// The layers of an array take the place of one of the three axes.
inline RegionExtent GetExtent(const TextureCopyRegion& region, int target) {
    RegionExtent out = { region.v, region.height, region.w, region.depth };
    switch (target) {
        case CommandBufferData::Target_1dArray: out.v = region.arrayStart; out.height = region.arrayLength > 1 ? region.arrayLength : 1; break;
        case CommandBufferData::Target_2dArray: case CommandBufferData::Target_2dMultisampleArray: out.w = region.arrayStart; out.depth = region.arrayLength > 1 ? region.arrayLength : 1; break;
        default: break;
    }
    return out;
}
inline void SetRegion(NVNcopyRegion* out, const TextureCopyRegion& region, const RegionExtent& extent) { out->xoffset = region.u; out->yoffset = extent.v; out->zoffset = extent.w; out->width = region.width; out->height = extent.height; out->depth = extent.depth; }
inline void SetRegion(NVNcopyRegion* out, const TextureCopyRegion& region, int target) { const RegionExtent extent = GetExtent(region, target); SetRegion(out, region, extent); }
inline int GetImageStride(int height, int rowStride) { const int stride = height * rowStride; return height == 0 ? 0 : stride; }
inline void SetView(NVNtextureView* view, const u16& mipLevel) { nvnTextureViewSetDefaults(view); nvnTextureViewSetLevels(view, mipLevel, 1); }
inline int GetRowStride(const NVNtexture* texture, const BufferTextureCopyRegion& region) {
    if (region.imageWidth == 0 && region.imageHeight == 0) { return 0; }
    const int channelFormat = GetImageFormat(nvnTextureGetFormat(texture)) >> 8; const int width = region.imageWidth == 0 ? region.region.width : region.imageWidth; int stride = width * GetBytePerPixel(channelFormat);
    if (IsCompressedFormat(channelFormat)) { stride /= GetBlockWidth(channelFormat) * GetBlockHeight(channelFormat); }
    return stride;
}
}
// 0x113f0a0 _ZN2nn3gfx6detail17CommandBufferData9CopyImageEPNS1_11TextureDataERKNS1_18TextureSubresourceEiiiPKS3_RKNS1_17TextureCopyRegionE
void CommandBufferData::CopyImage(TextureData* dest, const TextureSubresource& destSubresource, int destU, int destV, int destW, const TextureData* source, const TextureCopyRegion& region) {
    const int sourceTarget = nvnTextureGetTarget(source->texture), destTarget = nvnTextureGetTarget(dest->texture);
    NVNcopyRegion from, to; SetRegion(&from, region, sourceTarget); to.xoffset = destU;
    if (destTarget == Target_1dArray) { to.yoffset = destSubresource.arrayIndex; } else { to.yoffset = destV; if (destTarget == Target_2dArray || destTarget == Target_2dMultisampleArray) { destW = destSubresource.arrayIndex; } }
    to.zoffset = destW; to.width = from.width; to.height = from.height; to.depth = from.depth;
    NVNtextureView fromView, toView; SetView(&fromView, region.mipLevel); SetView(&toView, destSubresource.mipLevel);
    nvnCommandBufferCopyTextureToTexture(commands, source->texture, &fromView, &from, dest->texture, &toView, &to, 0);
}
// 0x113f230 _ZN2nn3gfx6detail17CommandBufferData17CopyBufferToImageEPNS1_11TextureDataEPKNS1_10BufferDataERKNS1_23BufferTextureCopyRegionE
void CommandBufferData::CopyBufferToImage(TextureData* dest, const BufferData* source, const BufferTextureCopyRegion& region) {
    NVNcopyRegion to; SetRegion(&to, region.region, nvnTextureGetTarget(dest->texture)); NVNtextureView view; SetView(&view, region.region.mipLevel);
    const NVNbufferAddress address = nvnBufferGetAddress(source->buffer) + region.bufferOffset; const int rowStride = GetRowStride(dest->texture, region); const ptrdiff_t imageStride = GetImageStride(region.imageHeight, rowStride);
    nvnCommandBufferSetCopyRowStride(commands, rowStride); nvnCommandBufferSetCopyImageStride(commands, imageStride);
    nvnCommandBufferCopyBufferToTexture(commands, address, dest->texture, &view, &to, 0);
}
// 0x113f410 _ZN2nn3gfx6detail17CommandBufferData17CopyImageToBufferEPNS1_10BufferDataEPKNS1_11TextureDataERKNS1_23BufferTextureCopyRegionE
void CommandBufferData::CopyImageToBuffer(BufferData* dest, const TextureData* source, const BufferTextureCopyRegion& region) {
    NVNcopyRegion from; SetRegion(&from, region.region, nvnTextureGetTarget(source->texture)); NVNtextureView view; SetView(&view, region.region.mipLevel);
    const NVNbufferAddress address = nvnBufferGetAddress(dest->buffer) + region.bufferOffset; const int rowStride = GetRowStride(source->texture, region); const ptrdiff_t imageStride = GetImageStride(region.imageHeight, rowStride);
    nvnCommandBufferSetCopyRowStride(commands, rowStride); nvnCommandBufferSetCopyImageStride(commands, imageStride);
    nvnCommandBufferCopyTextureToBuffer(commands, source->texture, &view, &from, address, 0);
}
// 0x113f5f0 _ZN2nn3gfx6detail17CommandBufferData9BlitImageEPNS1_11TextureDataERKNS1_17TextureCopyRegionEPKS3_S7_i
void CommandBufferData::BlitImage(TextureData* dest, const TextureCopyRegion& destRegion, const TextureData* source, const TextureCopyRegion& region, int copyFlags) {
    NVNcopyRegion to, from; const RegionExtent toExtent = GetExtent(destRegion, nvnTextureGetTarget(dest->texture)), fromExtent = GetExtent(region, nvnTextureGetTarget(source->texture)); SetRegion(&to, destRegion, toExtent); SetRegion(&from, region, fromExtent);
    NVNtextureView toView, fromView; SetView(&toView, destRegion.mipLevel); SetView(&fromView, region.mipLevel);
    const int flag = copyFlags & 1; nvnCommandBufferCopyTextureToTexture(commands, source->texture, &fromView, &from, dest->texture, &toView, &to, flag);
}
// 0x113f7d0 _ZN2nn3gfx6detail17CommandBufferData10ClearColorEPNS1_15TextureViewDataEPKfPKNS1_17TextureArrayRangeE
void CommandBufferData::ClearColor(TextureViewData* target_, const float* color, const TextureArrayRange* range) {
    const NVNtexture* texture = target_->texture; const NVNtextureView* view = target_->view; NVNcopyRegion region = {}; int baseLevel = 0, target, layerCount = 0, levelCount, firstLayer; bool hasLayers = false;
    if (view != nullptr) { nvnTextureViewGetLevels(view, &baseLevel, &levelCount); nvnTextureViewGetTarget(view, &target); hasLayers = nvnTextureViewGetLayers(view, &firstLayer, &layerCount) == 1; } else { target = nvnTextureGetTarget(texture); }
    const int width = nvnTextureGetWidth(texture), height = nvnTextureGetHeight(texture); region.height = height; const int depth = nvnTextureGetDepth(texture); region.depth = depth;
    region.width = width >> baseLevel > 1 ? width >> baseLevel : 1;
    if (target != 0 && target != Target_1dArray) { region.height = height >> baseLevel > 1 ? height >> baseLevel : 1; if (target == Target_3d) { region.depth = depth >> baseLevel > 1 ? depth >> baseLevel : 1; if (hasLayers) { region.depth = layerCount; } } }
    if (range != nullptr) { if (target == Target_1dArray) { region.yoffset = range->start; region.height = range->length; } else if (target == Target_2dArray || target == Target_2dMultisampleArray) { region.zoffset = range->start; region.depth = range->length; } }
    else if (hasLayers) { if (target == Target_1dArray) { region.height = layerCount; } else if (target == Target_2dArray || target == Target_2dMultisampleArray) { region.depth = layerCount; } }
    nvnCommandBufferClearTexture(commands, texture, view, &region, color, 0xf);
}
// 0x113f9e0 _ZN2nn3gfx6detail17CommandBufferData17ClearDepthStencilEPNS1_15TextureViewDataEfii
void CommandBufferData::ClearDepthStencil(TextureViewData* target, float depth, int stencil, int mode) {
    const NVNtexture* texture = target->texture; const NVNtextureView* view = target->view; nvnCommandBufferSetScissor(commands, 0, 0, 0x7fffffff, 0x7fffffff); nvnCommandBufferSetRenderTargets(commands, 0, nullptr, nullptr, texture, view);
    switch (mode) {
        case 1: nvnCommandBufferClearDepthStencil(commands, depth, true, stencil, 0); break;
        case 2: nvnCommandBufferClearDepthStencil(commands, depth, false, stencil, -1); break;
        case 3: nvnCommandBufferClearDepthStencil(commands, depth, true, stencil, -1); break;
        default: NN_UNEXPECTED_DEFAULT;
    }
}
// 0x113fb50 _ZN2nn3gfx6detail17CommandBufferData7BarrierEi
void CommandBufferData::Barrier(int states) {
    const int barrier = (states & 0x200 ? 8 : 0) | (states & 0x4020 ? 0x10 : 0) | (states & 0x1000 ? 0x40 : 0) | (states & 0x2050 ? 0x20 : 0);
    if (barrier != 0) { nvnCommandBufferBarrier(commands, barrier); }
}
// 0x113fc70 _ZN2nn3gfx6detail17CommandBufferData12SetViewportsEiiPKNS1_17ViewportStateInfoE
void CommandBufferData::SetViewports(int first, int count, const ViewportStateInfo* infos) {
    struct Viewport { float x, y, width, height; }; struct Range { float nearZ, farZ; }; Viewport viewports[16]; Range ranges[16]; Viewport* viewport = viewports; Range* range = ranges;
    for (int i = 0; i < count; ++i, ++viewport, ++range) { const ViewportStateInfo* info = &infos[i]; viewport->x = info->x; viewport->y = info->y; viewport->width = info->width; viewport->height = info->height; range->nearZ = info->minDepth; range->farZ = info->maxDepth; }
    nvnCommandBufferSetViewports(commands, first, count, &viewports[0].x); nvnCommandBufferSetDepthRanges(commands, first, count, &ranges[0].nearZ);
}
// 0x113fd40 _ZN2nn3gfx6detail17CommandBufferData11SetScissorsEiiPKNS1_16ScissorStateInfoE
void CommandBufferData::SetScissors(int first, int count, const ScissorStateInfo* infos) {
    struct Rect { int x, y, width, height; }; Rect scissors[16]; Rect* scissor = scissors; for (int i = 0; i < count; ++i, ++scissor) { const ScissorStateInfo* info = &infos[i]; scissor->x = info->x; scissor->y = info->y; scissor->width = info->width; scissor->height = info->height; }
    nvnCommandBufferSetScissors(commands, first, count, &scissors[0].x);
}
} } }
