// The functions of the graphics driver that nn::gfx calls. They are pointers that are filled in when the driver is loaded. Names after the driver's own naming as far as known, others are guesses.
#pragma once
#include <stddef.h>
#include "sdk/base.h"
typedef struct NVNcommandBuffer NVNcommandBuffer; typedef struct NVNtexture NVNtexture; typedef struct NVNmemoryPool NVNmemoryPool; typedef struct NVNbuffer NVNbuffer; typedef struct NVNdevice NVNdevice; typedef u8 NVNboolean; typedef u64 NVNbufferAddress;
struct NVNtextureView { u64 data[5]; };
struct NVNprogram; struct NVNshaderData { u64 data; const void* control; }; struct NVNshaderDataExt { u64 data; const void* control; u64 rest; }; struct NVNmemoryPoolBuilder { u64 data[8]; };
struct NVNcopyRegion { int xoffset, yoffset, zoffset, width, height, depth; };
struct NVNblendState { u32 data[2]; };
struct NVNdescriptorPool; struct NVNvertexStreamState { u64 data; }; struct NVNvertexAttribState { u32 data; };
struct NVNqueue; struct NVNsync { u64 data[8]; }; struct NVNwindow; struct NVNwindowBuilder { u64 data[8]; }; struct NVNdeviceBuilder { u64 data[8]; }; typedef u64 NVNcommandHandle;
struct NVNtextureBuilder; struct NVNsamplerBuilder; struct NVNpackagedTextureLayout; struct NVNrawStorageClass;
extern void (*nvnDeviceGetInteger)(const void* device, int what, int* value);
extern "C" {
extern NVNbufferAddress (*pfnc_nvnBufferGetAddress)(const NVNbuffer* buffer);                              // 0x1c94738
extern int (*pfnc_nvnTextureGetTarget)(const NVNtexture* texture);                                         // 0x1c94878
extern int (*pfnc_nvnTextureGetWidth)(const NVNtexture* texture);                                          // 0x1c948d8
extern int (*pfnc_nvnTextureGetHeight)(const NVNtexture* texture);
extern int (*pfnc_nvnTextureGetDepth)(const NVNtexture* texture);
extern int (*pfnc_nvnTextureGetFormat)(const NVNtexture* texture);                                         // 0x1c94898
extern void (*pfnc_nvnTextureViewSetDefaults)(NVNtextureView* view);                                       // 0x1c94880
extern void (*pfnc_nvnTextureViewSetLevels)(NVNtextureView* view, int base, int count);
extern NVNboolean (*pfnc_nvnTextureViewGetLevels)(const NVNtextureView* view, int* base, int* count);      // 0x1c948c0
extern NVNboolean (*pfnc_nvnTextureViewGetTarget)(const NVNtextureView* view, int* target);
extern NVNboolean (*pfnc_nvnTextureViewGetLayers)(const NVNtextureView* view, int* first, int* count);
extern void (*pfnc_nvnCommandBufferBindPolygonState)(NVNcommandBuffer* commands, const void* state);       // 0x1c947b0
extern void (*pfnc_nvnCommandBufferSetPolygonOffsetClamp)(NVNcommandBuffer* commands, float factor, float units, float clamp);
extern void (*pfnc_nvnCommandBufferBindMultisampleState)(NVNcommandBuffer* commands, const void* state);
extern void (*pfnc_nvnCommandBufferSetSampleMask)(NVNcommandBuffer* commands, u32 mask);
extern void (*pfnc_nvnCommandBufferSetRasterizerDiscard)(NVNcommandBuffer* commands, NVNboolean isDiscarded);
extern void (*pfnc_nvnCommandBufferSetDepthClamp)(NVNcommandBuffer* commands, NVNboolean isClamped);
extern void (*pfnc_nvnCommandBufferSetConservativeRasterEnable)(NVNcommandBuffer* commands, NVNboolean isEnabled);
extern void (*pfnc_nvnCommandBufferBindBlendState)(NVNcommandBuffer* commands, const void* state);         // 0x1c947e8
extern void (*pfnc_nvnCommandBufferBindChannelMaskState)(NVNcommandBuffer* commands, const void* state);
extern void (*pfnc_nvnCommandBufferBindColorState)(NVNcommandBuffer* commands, const void* state);
extern void (*pfnc_nvnCommandBufferSetBlendColor)(NVNcommandBuffer* commands, const float* color);
extern void (*pfnc_nvnCommandBufferSetRenderTargets)(NVNcommandBuffer* commands, int count, const NVNtexture* const* textures, const NVNtextureView* const* views, const NVNtexture* depthStencil, const NVNtextureView* depthStencilView);
extern void (*pfnc_nvnCommandBufferSetDepthRange)(NVNcommandBuffer* commands, float nearZ, float farZ);
extern void (*pfnc_nvnCommandBufferSetViewports)(NVNcommandBuffer* commands, int first, int count, const float* viewports);
extern void (*pfnc_nvnCommandBufferSetScissors)(NVNcommandBuffer* commands, int first, int count, const int* scissors);
extern void (*pfnc_nvnCommandBufferSetDepthRanges)(NVNcommandBuffer* commands, int first, int count, const float* ranges);
extern void (*pfnc_nvnCommandBufferSetScissor)(NVNcommandBuffer* commands, int x, int y, int width, int height);
extern void (*pfnc_nvnCommandBufferCopyTextureToTexture)(NVNcommandBuffer* commands, const NVNtexture* from, const NVNtextureView* fromView, const NVNcopyRegion* fromRegion, const NVNtexture* to, const NVNtextureView* toView, const NVNcopyRegion* toRegion, int flags);
extern void (*pfnc_nvnCommandBufferCopyBufferToTexture)(NVNcommandBuffer* commands, NVNbufferAddress from, const NVNtexture* to, const NVNtextureView* toView, const NVNcopyRegion* toRegion, int flags);
extern void (*pfnc_nvnCommandBufferCopyTextureToBuffer)(NVNcommandBuffer* commands, const NVNtexture* from, const NVNtextureView* fromView, const NVNcopyRegion* fromRegion, NVNbufferAddress to, int flags);
extern void (*pfnc_nvnCommandBufferSetCopyRowStride)(NVNcommandBuffer* commands, ptrdiff_t stride);
extern void (*pfnc_nvnCommandBufferSetCopyImageStride)(NVNcommandBuffer* commands, ptrdiff_t stride);
extern void (*pfnc_nvnCommandBufferClearTexture)(NVNcommandBuffer* commands, const NVNtexture* texture, const NVNtextureView* view, const NVNcopyRegion* region, const float* color, int mask);
extern void (*pfnc_nvnCommandBufferClearDepthStencil)(NVNcommandBuffer* commands, float depth, NVNboolean isDepthCleared, int stencil, int stencilMask);
extern void (*pfnc_nvnCommandBufferBarrier)(NVNcommandBuffer* commands, int flags);
extern NVNboolean (*pfnc_nvnTexturePoolInitialize)(NVNdescriptorPool* pool, const NVNmemoryPool* memoryPool, ptrdiff_t offset, int count);        // 0x1c94958
extern NVNboolean (*pfnc_nvnSamplerPoolInitialize)(NVNdescriptorPool* pool, const NVNmemoryPool* memoryPool, ptrdiff_t offset, int count);
extern void (*pfnc_nvnTexturePoolFinalize)(NVNdescriptorPool* pool);
extern void (*pfnc_nvnSamplerPoolFinalize)(NVNdescriptorPool* pool);
extern void (*pfnc_nvnPolygonStateSetDefaults)(void* state);        // 0x1c952a0
extern void (*pfnc_nvnPolygonStateSetCullFace)(void* state, int face);
extern void (*pfnc_nvnPolygonStateSetFrontFace)(void* state, int face);
extern void (*pfnc_nvnPolygonStateSetPolygonMode)(void* state, int mode);
extern void (*pfnc_nvnPolygonStateSetPolygonOffsetEnables)(void* state, int enables);
extern void (*pfnc_nvnMultisampleStateSetDefaults)(void* state);        // 0x1c951e8
extern void (*pfnc_nvnMultisampleStateSetMultisampleEnable)(void* state, NVNboolean isEnabled);
extern void (*pfnc_nvnMultisampleStateSetSamples)(void* state, int samples);
extern void (*pfnc_nvnMultisampleStateSetAlphaToCoverageEnable)(void* state, NVNboolean isEnabled);
extern void (*pfnc_nvnColorStateSetDefaults)(void* state);        // 0x1c95198
extern void (*pfnc_nvnColorStateSetBlendEnable)(void* state, int index, NVNboolean isEnabled);
extern void (*pfnc_nvnColorStateSetLogicOp)(void* state, int operation);
extern void (*pfnc_nvnChannelMaskStateSetDefaults)(void* state);        // 0x1c951d0
extern void (*pfnc_nvnChannelMaskStateSetChannelMask)(void* state, int index, NVNboolean r, NVNboolean g, NVNboolean b, NVNboolean a);
extern void (*pfnc_nvnBlendStateSetDefaults)(NVNblendState* state);        // 0x1c95120
extern void (*pfnc_nvnBlendStateSetBlendTarget)(NVNblendState* state, int target);
extern void (*pfnc_nvnBlendStateSetBlendFunc)(NVNblendState* state, int source, int destination, int sourceAlpha, int destinationAlpha);
extern void (*pfnc_nvnBlendStateSetBlendEquation)(NVNblendState* state, int color, int alpha);
extern void (*pfnc_nvnVertexStreamStateSetDefaults)(NVNvertexStreamState* state);        // 0x1c95378
extern void (*pfnc_nvnVertexStreamStateSetStride)(NVNvertexStreamState* state, ptrdiff_t stride);
extern void (*pfnc_nvnVertexStreamStateSetDivisor)(NVNvertexStreamState* state, int divisor);
extern void (*pfnc_nvnVertexAttribStateSetDefaults)(NVNvertexAttribState* state);        // 0x1c95350
extern void (*pfnc_nvnVertexAttribStateSetFormat)(NVNvertexAttribState* state, int format, ptrdiff_t offset);
extern void (*pfnc_nvnVertexAttribStateSetStreamIndex)(NVNvertexAttribState* state, int stream);
extern void (*pfnc_nvnTextureViewSetLayers)(NVNtextureView* view, int first, int count);        // 0x1c94ec8
extern void (*pfnc_nvnTextureViewSetFormat)(NVNtextureView* view, int format);
extern void (*pfnc_nvnTextureViewSetSwizzle)(NVNtextureView* view, int r, int g, int b, int a);
extern void (*pfnc_nvnTextureViewSetDepthStencilMode)(NVNtextureView* view, int mode);
extern void (*pfnc_nvnTextureViewSetTarget)(NVNtextureView* view, int target);
extern void (*pfnc_nvnTextureBuilderSetDefaults)(NVNtextureBuilder* builder);        // 0x1c94d78
extern void (*pfnc_nvnTextureBuilderSetFlags)(NVNtextureBuilder* builder, int flags);
extern void (*pfnc_nvnTextureBuilderSetTarget)(NVNtextureBuilder* builder, int target);
extern void (*pfnc_nvnTextureBuilderSetWidth)(NVNtextureBuilder* builder, int width);
extern void (*pfnc_nvnTextureBuilderSetHeight)(NVNtextureBuilder* builder, int height);
extern void (*pfnc_nvnTextureBuilderSetDepth)(NVNtextureBuilder* builder, int depth);
extern void (*pfnc_nvnTextureBuilderSetLevels)(NVNtextureBuilder* builder, int levels);        // 0x1c94dc0
extern void (*pfnc_nvnTextureBuilderSetFormat)(NVNtextureBuilder* builder, int format);
extern void (*pfnc_nvnTextureBuilderSetSamples)(NVNtextureBuilder* builder, int samples);
extern void (*pfnc_nvnTextureBuilderSetPackagedTextureLayout)(NVNtextureBuilder* builder, const NVNpackagedTextureLayout* layout);        // 0x1c94e08
extern void (*pfnc_nvnTextureBuilderSetStride)(NVNtextureBuilder* builder, ptrdiff_t stride);
extern void (*pfnc_nvnSamplerBuilderSetDefaults)(NVNsamplerBuilder* builder);        // 0x1c94fe8
extern void (*pfnc_nvnSamplerBuilderSetMinMagFilter)(NVNsamplerBuilder* builder, int minFilter, int magFilter);
extern void (*pfnc_nvnSamplerBuilderSetWrapMode)(NVNsamplerBuilder* builder, int s, int t, int r);
extern void (*pfnc_nvnSamplerBuilderSetLodClamp)(NVNsamplerBuilder* builder, float minLod, float maxLod);
extern void (*pfnc_nvnSamplerBuilderSetLodBias)(NVNsamplerBuilder* builder, float bias);
extern void (*pfnc_nvnSamplerBuilderSetCompare)(NVNsamplerBuilder* builder, int mode, int function);
extern void (*pfnc_nvnSamplerBuilderSetBorderColor)(NVNsamplerBuilder* builder, const float* color);
extern void (*pfnc_nvnSamplerBuilderSetMaxAnisotropy)(NVNsamplerBuilder* builder, float anisotropy);        // 0x1c95030
extern void (*pfnc_nvnSamplerBuilderSetReductionFilter)(NVNsamplerBuilder* builder, int filter);
extern void (*pfnc_nvnQueueSubmitCommands)(NVNqueue* queue, int count, const NVNcommandHandle* handles);        // 0x1c94b58
extern void (*pfnc_nvnQueueFenceSync)(NVNqueue* queue, NVNsync* sync, int condition, int flags);
extern void (*pfnc_nvnQueueWaitSync)(NVNqueue* queue, const NVNsync* sync);
extern void (*pfnc_nvnQueuePresentTexture)(NVNqueue* queue, NVNwindow* window, int index);
extern int (*pfnc_nvnWindowGetPresentInterval)(const NVNwindow* window);        // 0x1c94c08
extern void (*pfnc_nvnWindowSetPresentInterval)(NVNwindow* window, int interval);
extern int (*pfnc_nvnWindowAcquireTexture)(NVNwindow* window, NVNsync* sync, int* index);
extern NVNboolean (*pfnc_nvnWindowInitialize)(NVNwindow* window, const NVNwindowBuilder* builder);
extern NVNboolean (*pfnc_nvnSyncInitialize)(NVNsync* sync, NVNdevice* device);        // 0x1c95658
extern void (*pfnc_nvnSyncFinalize)(NVNsync* sync);
extern int (*pfnc_nvnSyncWait)(const NVNsync* sync, u64 timeout);
extern void (*pfnc_nvnWindowBuilderSetDevice)(NVNwindowBuilder* builder, NVNdevice* device);        // 0x1c94b80
extern void (*pfnc_nvnWindowBuilderSetDefaults)(NVNwindowBuilder* builder);
extern void (*pfnc_nvnWindowBuilderSetNativeWindow)(NVNwindowBuilder* builder, void* window);
extern void (*pfnc_nvnWindowBuilderSetTextures)(NVNwindowBuilder* builder, int count, NVNtexture* const* textures);
extern void (*pfnc_nvnWindowBuilderSetPresentInterval)(NVNwindowBuilder* builder, int interval);
extern void (*pfnc_nvnDeviceBuilderSetDefaults)(NVNdeviceBuilder* builder);        // 0x1c949a8
extern void (*pfnc_nvnDeviceBuilderSetFlags)(NVNdeviceBuilder* builder, int flags);
extern NVNboolean (*pfnc_nvnDeviceInitialize)(NVNdevice* device, const NVNdeviceBuilder* builder);
extern u64 (*pfnc_nvnMemoryPoolGetBufferAddress)(const NVNmemoryPool* pool);        // 0x1c94cc0
extern NVNboolean (*pfnc_nvnProgramInitialize)(NVNprogram* program, NVNdevice* device);        // 0x1c94c40
extern void (*pfnc_nvnProgramFinalize)(NVNprogram* program);        // 0x1c94c48
extern NVNboolean (*pfnc_nvnProgramSetShaders)(NVNprogram* program, int count, const NVNshaderData* shaders);        // 0x1c94c58
extern NVNboolean (*pfnc_nvnProgramSetShadersExt)(NVNprogram* program, int count, const NVNshaderDataExt* shaders);        // 0x1c94c60
extern void (*pfnc_nvnMemoryPoolBuilderSetDevice)(NVNmemoryPoolBuilder* builder, NVNdevice* device);        // 0x1c94988
extern void (*pfnc_nvnMemoryPoolBuilderSetDefaults)(NVNmemoryPoolBuilder* builder);        // 0x1c94c70
extern void (*pfnc_nvnMemoryPoolBuilderSetFlags)(NVNmemoryPoolBuilder* builder, int flags);        // 0x1c94c80
extern void (*pfnc_nvnMemoryPoolBuilderSetStorage)(NVNmemoryPoolBuilder* builder, void* memory, size_t size);        // 0x1c94c78
extern NVNboolean (*pfnc_nvnMemoryPoolInitialize)(NVNmemoryPool* pool, const NVNmemoryPoolBuilder* builder);        // 0x1c94990
extern void (*pfnc_nvnMemoryPoolFinalize)(NVNmemoryPool* pool);        // 0x1c94998
}
// The driver's own header gives these.
inline NVNbufferAddress nvnBufferGetAddress(const NVNbuffer* buffer) { return pfnc_nvnBufferGetAddress(buffer); }
inline int nvnTextureGetTarget(const NVNtexture* texture) { return pfnc_nvnTextureGetTarget(texture); }
inline int nvnTextureGetWidth(const NVNtexture* texture) { return pfnc_nvnTextureGetWidth(texture); }
inline int nvnTextureGetHeight(const NVNtexture* texture) { return pfnc_nvnTextureGetHeight(texture); }
inline int nvnTextureGetDepth(const NVNtexture* texture) { return pfnc_nvnTextureGetDepth(texture); }
inline int nvnTextureGetFormat(const NVNtexture* texture) { return pfnc_nvnTextureGetFormat(texture); }
inline void nvnTextureViewSetDefaults(NVNtextureView* view) { return pfnc_nvnTextureViewSetDefaults(view); }
inline void nvnTextureViewSetLevels(NVNtextureView* view, int base, int count) { return pfnc_nvnTextureViewSetLevels(view, base, count); }
inline NVNboolean nvnTextureViewGetLevels(const NVNtextureView* view, int* base, int* count) { return pfnc_nvnTextureViewGetLevels(view, base, count); }
inline NVNboolean nvnTextureViewGetTarget(const NVNtextureView* view, int* target) { return pfnc_nvnTextureViewGetTarget(view, target); }
inline NVNboolean nvnTextureViewGetLayers(const NVNtextureView* view, int* first, int* count) { return pfnc_nvnTextureViewGetLayers(view, first, count); }
inline void nvnCommandBufferBindPolygonState(NVNcommandBuffer* commands, const void* state) { return pfnc_nvnCommandBufferBindPolygonState(commands, state); }
inline void nvnCommandBufferSetPolygonOffsetClamp(NVNcommandBuffer* commands, float factor, float units, float clamp) { return pfnc_nvnCommandBufferSetPolygonOffsetClamp(commands, factor, units, clamp); }
inline void nvnCommandBufferBindMultisampleState(NVNcommandBuffer* commands, const void* state) { return pfnc_nvnCommandBufferBindMultisampleState(commands, state); }
inline void nvnCommandBufferSetSampleMask(NVNcommandBuffer* commands, u32 mask) { return pfnc_nvnCommandBufferSetSampleMask(commands, mask); }
inline void nvnCommandBufferSetRasterizerDiscard(NVNcommandBuffer* commands, NVNboolean isDiscarded) { return pfnc_nvnCommandBufferSetRasterizerDiscard(commands, isDiscarded); }
inline void nvnCommandBufferSetDepthClamp(NVNcommandBuffer* commands, NVNboolean isClamped) { return pfnc_nvnCommandBufferSetDepthClamp(commands, isClamped); }
inline void nvnCommandBufferSetConservativeRasterEnable(NVNcommandBuffer* commands, NVNboolean isEnabled) { return pfnc_nvnCommandBufferSetConservativeRasterEnable(commands, isEnabled); }
inline void nvnCommandBufferBindBlendState(NVNcommandBuffer* commands, const void* state) { return pfnc_nvnCommandBufferBindBlendState(commands, state); }
inline void nvnCommandBufferBindColorState(NVNcommandBuffer* commands, const void* state) { return pfnc_nvnCommandBufferBindColorState(commands, state); }
inline void nvnCommandBufferBindChannelMaskState(NVNcommandBuffer* commands, const void* state) { return pfnc_nvnCommandBufferBindChannelMaskState(commands, state); }
inline void nvnCommandBufferSetBlendColor(NVNcommandBuffer* commands, const float* color) { return pfnc_nvnCommandBufferSetBlendColor(commands, color); }
inline void nvnCommandBufferSetRenderTargets(NVNcommandBuffer* commands, int count, const NVNtexture* const* textures, const NVNtextureView* const* views, const NVNtexture* depthStencil, const NVNtextureView* depthStencilView) { return pfnc_nvnCommandBufferSetRenderTargets(commands, count, textures, views, depthStencil, depthStencilView); }
inline void nvnCommandBufferSetDepthRange(NVNcommandBuffer* commands, float nearZ, float farZ) { return pfnc_nvnCommandBufferSetDepthRange(commands, nearZ, farZ); }
inline void nvnCommandBufferSetViewports(NVNcommandBuffer* commands, int first, int count, const float* viewports) { return pfnc_nvnCommandBufferSetViewports(commands, first, count, viewports); }
inline void nvnCommandBufferSetScissors(NVNcommandBuffer* commands, int first, int count, const int* scissors) { return pfnc_nvnCommandBufferSetScissors(commands, first, count, scissors); }
inline void nvnCommandBufferSetDepthRanges(NVNcommandBuffer* commands, int first, int count, const float* ranges) { return pfnc_nvnCommandBufferSetDepthRanges(commands, first, count, ranges); }
inline void nvnCommandBufferSetScissor(NVNcommandBuffer* commands, int x, int y, int width, int height) { return pfnc_nvnCommandBufferSetScissor(commands, x, y, width, height); }
inline void nvnCommandBufferCopyTextureToTexture(NVNcommandBuffer* commands, const NVNtexture* from, const NVNtextureView* fromView, const NVNcopyRegion* fromRegion, const NVNtexture* to, const NVNtextureView* toView, const NVNcopyRegion* toRegion, int flags) { return pfnc_nvnCommandBufferCopyTextureToTexture(commands, from, fromView, fromRegion, to, toView, toRegion, flags); }
inline void nvnCommandBufferCopyBufferToTexture(NVNcommandBuffer* commands, NVNbufferAddress from, const NVNtexture* to, const NVNtextureView* toView, const NVNcopyRegion* toRegion, int flags) { return pfnc_nvnCommandBufferCopyBufferToTexture(commands, from, to, toView, toRegion, flags); }
inline void nvnCommandBufferCopyTextureToBuffer(NVNcommandBuffer* commands, const NVNtexture* from, const NVNtextureView* fromView, const NVNcopyRegion* fromRegion, NVNbufferAddress to, int flags) { return pfnc_nvnCommandBufferCopyTextureToBuffer(commands, from, fromView, fromRegion, to, flags); }
inline void nvnCommandBufferSetCopyRowStride(NVNcommandBuffer* commands, ptrdiff_t stride) { return pfnc_nvnCommandBufferSetCopyRowStride(commands, stride); }
inline void nvnCommandBufferSetCopyImageStride(NVNcommandBuffer* commands, ptrdiff_t stride) { return pfnc_nvnCommandBufferSetCopyImageStride(commands, stride); }
inline void nvnCommandBufferClearTexture(NVNcommandBuffer* commands, const NVNtexture* texture, const NVNtextureView* view, const NVNcopyRegion* region, const float* color, int mask) { return pfnc_nvnCommandBufferClearTexture(commands, texture, view, region, color, mask); }
inline void nvnCommandBufferClearDepthStencil(NVNcommandBuffer* commands, float depth, NVNboolean isDepthCleared, int stencil, int stencilMask) { return pfnc_nvnCommandBufferClearDepthStencil(commands, depth, isDepthCleared, stencil, stencilMask); }
inline void nvnCommandBufferBarrier(NVNcommandBuffer* commands, int flags) { return pfnc_nvnCommandBufferBarrier(commands, flags); }
inline NVNboolean nvnTexturePoolInitialize(NVNdescriptorPool* pool, const NVNmemoryPool* memoryPool, ptrdiff_t offset, int count) { return pfnc_nvnTexturePoolInitialize(pool, memoryPool, offset, count); }
inline NVNboolean nvnSamplerPoolInitialize(NVNdescriptorPool* pool, const NVNmemoryPool* memoryPool, ptrdiff_t offset, int count) { return pfnc_nvnSamplerPoolInitialize(pool, memoryPool, offset, count); }
inline void nvnTexturePoolFinalize(NVNdescriptorPool* pool) { return pfnc_nvnTexturePoolFinalize(pool); }
inline void nvnSamplerPoolFinalize(NVNdescriptorPool* pool) { return pfnc_nvnSamplerPoolFinalize(pool); }
inline void nvnPolygonStateSetDefaults(void* state) { return pfnc_nvnPolygonStateSetDefaults(state); }
inline void nvnPolygonStateSetCullFace(void* state, int face) { return pfnc_nvnPolygonStateSetCullFace(state, face); }
inline void nvnPolygonStateSetFrontFace(void* state, int face) { return pfnc_nvnPolygonStateSetFrontFace(state, face); }
inline void nvnPolygonStateSetPolygonMode(void* state, int mode) { return pfnc_nvnPolygonStateSetPolygonMode(state, mode); }
inline void nvnPolygonStateSetPolygonOffsetEnables(void* state, int enables) { return pfnc_nvnPolygonStateSetPolygonOffsetEnables(state, enables); }
inline void nvnMultisampleStateSetDefaults(void* state) { return pfnc_nvnMultisampleStateSetDefaults(state); }
inline void nvnMultisampleStateSetMultisampleEnable(void* state, NVNboolean isEnabled) { return pfnc_nvnMultisampleStateSetMultisampleEnable(state, isEnabled); }
inline void nvnMultisampleStateSetSamples(void* state, int samples) { return pfnc_nvnMultisampleStateSetSamples(state, samples); }
inline void nvnMultisampleStateSetAlphaToCoverageEnable(void* state, NVNboolean isEnabled) { return pfnc_nvnMultisampleStateSetAlphaToCoverageEnable(state, isEnabled); }
inline void nvnColorStateSetDefaults(void* state) { return pfnc_nvnColorStateSetDefaults(state); }
inline void nvnColorStateSetBlendEnable(void* state, int index, NVNboolean isEnabled) { return pfnc_nvnColorStateSetBlendEnable(state, index, isEnabled); }
inline void nvnColorStateSetLogicOp(void* state, int operation) { return pfnc_nvnColorStateSetLogicOp(state, operation); }
inline void nvnChannelMaskStateSetDefaults(void* state) { return pfnc_nvnChannelMaskStateSetDefaults(state); }
inline void nvnChannelMaskStateSetChannelMask(void* state, int index, NVNboolean r, NVNboolean g, NVNboolean b, NVNboolean a) { return pfnc_nvnChannelMaskStateSetChannelMask(state, index, r, g, b, a); }
inline void nvnBlendStateSetDefaults(NVNblendState* state) { return pfnc_nvnBlendStateSetDefaults(state); }
inline void nvnBlendStateSetBlendTarget(NVNblendState* state, int target) { return pfnc_nvnBlendStateSetBlendTarget(state, target); }
inline void nvnBlendStateSetBlendFunc(NVNblendState* state, int source, int destination, int sourceAlpha, int destinationAlpha) { return pfnc_nvnBlendStateSetBlendFunc(state, source, destination, sourceAlpha, destinationAlpha); }
inline void nvnBlendStateSetBlendEquation(NVNblendState* state, int color, int alpha) { return pfnc_nvnBlendStateSetBlendEquation(state, color, alpha); }
inline void nvnVertexStreamStateSetDefaults(NVNvertexStreamState* state) { return pfnc_nvnVertexStreamStateSetDefaults(state); }
inline void nvnVertexStreamStateSetStride(NVNvertexStreamState* state, ptrdiff_t stride) { return pfnc_nvnVertexStreamStateSetStride(state, stride); }
inline void nvnVertexStreamStateSetDivisor(NVNvertexStreamState* state, int divisor) { return pfnc_nvnVertexStreamStateSetDivisor(state, divisor); }
inline void nvnVertexAttribStateSetDefaults(NVNvertexAttribState* state) { return pfnc_nvnVertexAttribStateSetDefaults(state); }
inline void nvnVertexAttribStateSetFormat(NVNvertexAttribState* state, int format, ptrdiff_t offset) { return pfnc_nvnVertexAttribStateSetFormat(state, format, offset); }
inline void nvnVertexAttribStateSetStreamIndex(NVNvertexAttribState* state, int stream) { return pfnc_nvnVertexAttribStateSetStreamIndex(state, stream); }
inline void nvnTextureViewSetLayers(NVNtextureView* view, int first, int count) { return pfnc_nvnTextureViewSetLayers(view, first, count); }
inline void nvnTextureViewSetFormat(NVNtextureView* view, int format) { return pfnc_nvnTextureViewSetFormat(view, format); }
inline void nvnTextureViewSetSwizzle(NVNtextureView* view, int r, int g, int b, int a) { return pfnc_nvnTextureViewSetSwizzle(view, r, g, b, a); }
inline void nvnTextureViewSetDepthStencilMode(NVNtextureView* view, int mode) { return pfnc_nvnTextureViewSetDepthStencilMode(view, mode); }
inline void nvnTextureViewSetTarget(NVNtextureView* view, int target) { return pfnc_nvnTextureViewSetTarget(view, target); }
inline void nvnTextureBuilderSetDefaults(NVNtextureBuilder* builder) { return pfnc_nvnTextureBuilderSetDefaults(builder); }
inline void nvnTextureBuilderSetFlags(NVNtextureBuilder* builder, int flags) { return pfnc_nvnTextureBuilderSetFlags(builder, flags); }
inline void nvnTextureBuilderSetTarget(NVNtextureBuilder* builder, int target) { return pfnc_nvnTextureBuilderSetTarget(builder, target); }
inline void nvnTextureBuilderSetWidth(NVNtextureBuilder* builder, int width) { return pfnc_nvnTextureBuilderSetWidth(builder, width); }
inline void nvnTextureBuilderSetHeight(NVNtextureBuilder* builder, int height) { return pfnc_nvnTextureBuilderSetHeight(builder, height); }
inline void nvnTextureBuilderSetDepth(NVNtextureBuilder* builder, int depth) { return pfnc_nvnTextureBuilderSetDepth(builder, depth); }
inline void nvnTextureBuilderSetLevels(NVNtextureBuilder* builder, int levels) { return pfnc_nvnTextureBuilderSetLevels(builder, levels); }
inline void nvnTextureBuilderSetFormat(NVNtextureBuilder* builder, int format) { return pfnc_nvnTextureBuilderSetFormat(builder, format); }
inline void nvnTextureBuilderSetSamples(NVNtextureBuilder* builder, int samples) { return pfnc_nvnTextureBuilderSetSamples(builder, samples); }
inline void nvnTextureBuilderSetPackagedTextureLayout(NVNtextureBuilder* builder, const NVNpackagedTextureLayout* layout) { return pfnc_nvnTextureBuilderSetPackagedTextureLayout(builder, layout); }
inline void nvnTextureBuilderSetStride(NVNtextureBuilder* builder, ptrdiff_t stride) { return pfnc_nvnTextureBuilderSetStride(builder, stride); }
inline void nvnSamplerBuilderSetDefaults(NVNsamplerBuilder* builder) { return pfnc_nvnSamplerBuilderSetDefaults(builder); }
inline void nvnSamplerBuilderSetMinMagFilter(NVNsamplerBuilder* builder, int minFilter, int magFilter) { return pfnc_nvnSamplerBuilderSetMinMagFilter(builder, minFilter, magFilter); }
inline void nvnSamplerBuilderSetWrapMode(NVNsamplerBuilder* builder, int s, int t, int r) { return pfnc_nvnSamplerBuilderSetWrapMode(builder, s, t, r); }
inline void nvnSamplerBuilderSetLodClamp(NVNsamplerBuilder* builder, float minLod, float maxLod) { return pfnc_nvnSamplerBuilderSetLodClamp(builder, minLod, maxLod); }
inline void nvnSamplerBuilderSetLodBias(NVNsamplerBuilder* builder, float bias) { return pfnc_nvnSamplerBuilderSetLodBias(builder, bias); }
inline void nvnSamplerBuilderSetCompare(NVNsamplerBuilder* builder, int mode, int function) { return pfnc_nvnSamplerBuilderSetCompare(builder, mode, function); }
inline void nvnSamplerBuilderSetBorderColor(NVNsamplerBuilder* builder, const float* color) { return pfnc_nvnSamplerBuilderSetBorderColor(builder, color); }
inline void nvnSamplerBuilderSetMaxAnisotropy(NVNsamplerBuilder* builder, float anisotropy) { return pfnc_nvnSamplerBuilderSetMaxAnisotropy(builder, anisotropy); }
inline void nvnSamplerBuilderSetReductionFilter(NVNsamplerBuilder* builder, int filter) { return pfnc_nvnSamplerBuilderSetReductionFilter(builder, filter); }
inline void nvnQueueSubmitCommands(NVNqueue* queue, int count, const NVNcommandHandle* handles) { return pfnc_nvnQueueSubmitCommands(queue, count, handles); }
inline void nvnQueueFenceSync(NVNqueue* queue, NVNsync* sync, int condition, int flags) { return pfnc_nvnQueueFenceSync(queue, sync, condition, flags); }
inline void nvnQueueWaitSync(NVNqueue* queue, const NVNsync* sync) { return pfnc_nvnQueueWaitSync(queue, sync); }
inline void nvnQueuePresentTexture(NVNqueue* queue, NVNwindow* window, int index) { return pfnc_nvnQueuePresentTexture(queue, window, index); }
inline int nvnWindowGetPresentInterval(const NVNwindow* window) { return pfnc_nvnWindowGetPresentInterval(window); }
inline void nvnWindowSetPresentInterval(NVNwindow* window, int interval) { return pfnc_nvnWindowSetPresentInterval(window, interval); }
inline int nvnWindowAcquireTexture(NVNwindow* window, NVNsync* sync, int* index) { return pfnc_nvnWindowAcquireTexture(window, sync, index); }
inline NVNboolean nvnWindowInitialize(NVNwindow* window, const NVNwindowBuilder* builder) { return pfnc_nvnWindowInitialize(window, builder); }
inline NVNboolean nvnSyncInitialize(NVNsync* sync, NVNdevice* device) { return pfnc_nvnSyncInitialize(sync, device); }
inline void nvnSyncFinalize(NVNsync* sync) { return pfnc_nvnSyncFinalize(sync); }
inline int nvnSyncWait(const NVNsync* sync, u64 timeout) { return pfnc_nvnSyncWait(sync, timeout); }
inline void nvnWindowBuilderSetDevice(NVNwindowBuilder* builder, NVNdevice* device) { return pfnc_nvnWindowBuilderSetDevice(builder, device); }
inline void nvnWindowBuilderSetDefaults(NVNwindowBuilder* builder) { return pfnc_nvnWindowBuilderSetDefaults(builder); }
inline void nvnWindowBuilderSetNativeWindow(NVNwindowBuilder* builder, void* window) { return pfnc_nvnWindowBuilderSetNativeWindow(builder, window); }
inline void nvnWindowBuilderSetTextures(NVNwindowBuilder* builder, int count, NVNtexture* const* textures) { return pfnc_nvnWindowBuilderSetTextures(builder, count, textures); }
inline void nvnWindowBuilderSetPresentInterval(NVNwindowBuilder* builder, int interval) { return pfnc_nvnWindowBuilderSetPresentInterval(builder, interval); }
inline void nvnDeviceBuilderSetDefaults(NVNdeviceBuilder* builder) { return pfnc_nvnDeviceBuilderSetDefaults(builder); }
inline void nvnDeviceBuilderSetFlags(NVNdeviceBuilder* builder, int flags) { return pfnc_nvnDeviceBuilderSetFlags(builder, flags); }
inline NVNboolean nvnDeviceInitialize(NVNdevice* device, const NVNdeviceBuilder* builder) { return pfnc_nvnDeviceInitialize(device, builder); }
inline u64 nvnMemoryPoolGetBufferAddress(const NVNmemoryPool* pool) { return pfnc_nvnMemoryPoolGetBufferAddress(pool); }
inline NVNboolean nvnProgramInitialize(NVNprogram* program, NVNdevice* device) { return pfnc_nvnProgramInitialize(program, device); }
inline void nvnProgramFinalize(NVNprogram* program) { return pfnc_nvnProgramFinalize(program); }
inline NVNboolean nvnProgramSetShaders(NVNprogram* program, int count, const NVNshaderData* shaders) { return pfnc_nvnProgramSetShaders(program, count, shaders); }
inline NVNboolean nvnProgramSetShadersExt(NVNprogram* program, int count, const NVNshaderDataExt* shaders) { return pfnc_nvnProgramSetShadersExt(program, count, shaders); }
inline void nvnMemoryPoolBuilderSetDevice(NVNmemoryPoolBuilder* builder, NVNdevice* device) { return pfnc_nvnMemoryPoolBuilderSetDevice(builder, device); }
inline void nvnMemoryPoolBuilderSetDefaults(NVNmemoryPoolBuilder* builder) { return pfnc_nvnMemoryPoolBuilderSetDefaults(builder); }
inline void nvnMemoryPoolBuilderSetFlags(NVNmemoryPoolBuilder* builder, int flags) { return pfnc_nvnMemoryPoolBuilderSetFlags(builder, flags); }
inline void nvnMemoryPoolBuilderSetStorage(NVNmemoryPoolBuilder* builder, void* memory, size_t size) { return pfnc_nvnMemoryPoolBuilderSetStorage(builder, memory, size); }
inline NVNboolean nvnMemoryPoolInitialize(NVNmemoryPool* pool, const NVNmemoryPoolBuilder* builder) { return pfnc_nvnMemoryPoolInitialize(pool, builder); }
inline void nvnMemoryPoolFinalize(NVNmemoryPool* pool) { return pfnc_nvnMemoryPoolFinalize(pool); }
namespace nn { namespace gfx { namespace detail { inline void GetInteger(const void* device, int what, int* value) { nvnDeviceGetInteger(device, what, value); } } } }
