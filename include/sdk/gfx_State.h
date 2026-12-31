// nn::gfx: the state objects that a command buffer binds. Member names are guesses, offsets are known.
#pragma once
#include "sdk/nvn.h"
namespace nn { namespace gfx { namespace detail {
struct DeviceData { NVNdevice* device; };
struct RasterizerStateData { u32 polygonState, multisampleState[6]; u32 sampleMask; float offsetUnits, offsetClamp, offsetFactor; u8 state, flags; };       // 0, 4, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x2d
struct BlendStateData { NVNblendState* targets; u32 colorState, channelMask; float blendColor[4]; u32 p20; u8 state, targetCount; };       // 0, 8, 0xc, 0x10, 0x24, 0x25
struct VertexStateData { u8 state; int bufferCount, attributeCount; int memorySize; NVNvertexStreamState* buffers; NVNvertexAttribState* attributes; };       // 0, 4, 8, 0xc, 0x10, 0x18
struct ViewportScissorStateData { float* arrays; int count; u32 pc; float viewport[4]; double nearZ, farZ; int scissor[4]; u8 state; u8 scissorFlag; };       // 0, 8, 0x10, 0x20, 0x28, 0x30, 0x40, 0x41
struct ViewportStateInfo { float x, y, width, height, minDepth, maxDepth; u32 pad[6]; }; struct ScissorStateInfo { int x, y, width, height; u32 pad[4]; };       // 0x30 and 0x20 bytes
struct TextureData { u64 state; NVNtexture* texture; }; struct TextureViewData { u8 state, isShared : 1; const NVNtexture* texture; NVNtextureView* view; NVNtextureView storage; };       // 0, 1, 8, 0x10, 0x18
int GetBytePerPixel(int channelFormat); int GetBlockWidth(int channelFormat); int GetBlockHeight(int channelFormat); bool IsCompressedFormat(int channelFormat); int GetImageFormat(int driverFormat);       // 0x113ffa0, 0x113ff30, 0x113ff60, 0x113ff90, 0x1144460
size_t GetRowPitch(u32 width, int channelFormat); int GetImageDimension(int storageDimension, bool isArray, bool isMultisample);        // 0x1140010, 0x11400d0
int GetTextureFormat(int imageFormat); int GetAttributeFormat(int format); int GetTextureTarget(int dimension); int GetBlendEquation(int function); int GetBlendFactor(int factor); int GetLogicOperation(int operation); int GetFrontFace(int face); int GetPolygonMode(int mode); int GetCullFace(int mode);       // 0x1143f60, 0x1143fd0, 0x1144040, 0x1144080, 0x1144090, 0x11440a0, 0x11440b0, 0x11440c0, 0x1144140
} } }
