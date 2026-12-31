// nn::vfx: how an emitter is blended, tested against the depth and culled. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn { namespace gfx {
template <class T> inline void SetBit(T& flags, int mask, bool isOn) { if (isOn) { flags |= mask; } else { flags &= ~mask; } }
struct BlendTargetStateInfoData { u8 flags; u8 sourceColor, destinationColor, colorFunction, sourceAlpha, destinationAlpha, alphaFunction, channelMask; u64 rest[3]; };       // 0x20 bytes
struct BlendTargetStateInfo : BlendTargetStateInfoData { BlendTargetStateInfo() : BlendTargetStateInfoData() {} void SetDefault(); };        // 0x113e030
struct BlendStateInfoData { u8 targetCount, logicOperation; u16 isAlphaToCoverage : 1, isDualSource : 1, isIndependentBlend : 1, isLogicEnabled : 1, p2 : 12; float color[4]; const BlendTargetStateInfo* targets; u64 rest[2]; };        // 0x30 bytes
struct BlendStateInfo : BlendStateInfoData { BlendStateInfo() : BlendStateInfoData() {} void SetDefault(); };        // 0x113e060
struct DepthStencilStateInfoData { u8 depthFunction, readMask, writeMask, p3; u16 flags; u64 rest[7]; };       // 0x40 bytes
struct DepthStencilStateInfo : DepthStencilStateInfoData { DepthStencilStateInfo() : DepthStencilStateInfoData() {} void SetDefault(); };        // 0x113e0a0
struct RasterizerStateInfoData { u8 fillMode, frontFace, cullMode, p3; u16 isRasterEnabled : 1, isMultisampleEnabled : 1, isDepthClipEnabled : 1, isScissorEnabled : 1, p4 : 12; u64 rest[7]; };       // 0x40 bytes
struct RasterizerStateInfo : RasterizerStateInfoData { RasterizerStateInfo() : RasterizerStateInfoData() {} void SetDefault(); };        // 0x113dfe0
}
namespace vfx { namespace detail {
using gfx::SetBit;
struct ResRenderState { bool isBlendEnabled, isDepthTestEnabled; u8 depthFunction; bool isDepthWriteEnabled; u8 p4, p5, blendType, cullType; };
struct RenderState {
    void Initialize(gfx::detail::Device* device, const ResRenderState* r);
    const ResRenderState* data;
    struct Blend { static size_t GetRequiredMemorySize(const gfx::BlendStateInfo& info); void SetMemory(void* memory, size_t size); void Initialize(gfx::detail::Device* device, const gfx::BlendStateInfo& info); u64 d[5]; } blend;       // 0x1146440, 0x1146470, 0x1146490
    struct Depth { void Initialize(gfx::detail::Device* device, const gfx::DepthStencilStateInfo& info); u32 d[7]; } depthStencil;       // 0x11466d0
    struct Raster { void Initialize(gfx::detail::Device* device, const gfx::RasterizerStateInfo& info); u32 d[13]; } rasterizer; u64 blendMemory[1];       // 0x1146260
};
// 0x1199ae0 _ZN2nn3vfx6detail11RenderState10InitializeEPNS_3gfx6detail6DeviceEPKNS1_14ResRenderStateE
void RenderState::Initialize(gfx::detail::Device* device, const ResRenderState* r) {
    data = r;
    {
        gfx::BlendStateInfo info; info.SetDefault(); gfx::BlendTargetStateInfo target; target.SetDefault(); SetBit(target.flags, 1, data->isBlendEnabled);
        switch (data->blendType) {
        case 0: target.sourceColor = 6; target.destinationColor = 7; target.colorFunction = 0; target.sourceAlpha = 6; target.destinationAlpha = 7; target.alphaFunction = 0; break;
        case 1: target.sourceColor = 6; target.destinationColor = 1; target.colorFunction = 0; target.sourceAlpha = 6; target.destinationAlpha = 1; target.alphaFunction = 0; break;
        case 2: target.sourceColor = 6; target.destinationColor = 1; target.colorFunction = 2; target.sourceAlpha = 6; target.destinationAlpha = 1; target.alphaFunction = 2; break;
        case 3: target.sourceColor = 0; target.destinationColor = 2; target.colorFunction = 0; target.sourceAlpha = 0; target.destinationAlpha = 2; target.alphaFunction = 0; break;
        case 4: target.sourceColor = 5; target.destinationColor = 1; target.colorFunction = 0; target.sourceAlpha = 5; target.destinationAlpha = 1; target.alphaFunction = 0; break;
        case 5: target.sourceColor = 1; target.destinationColor = 7; target.colorFunction = 0; target.sourceAlpha = 1; target.destinationAlpha = 7; target.alphaFunction = 0; break;
        }
        info.isIndependentBlend = false; info.targets = &target; info.targetCount = 1; const size_t size = blend.GetRequiredMemorySize(info); blend.SetMemory(blendMemory, size); blend.Initialize(device, info);
    }
    {
        gfx::DepthStencilStateInfo info; info.SetDefault(); SetBit(info.flags, 1, r->isDepthTestEnabled); SetBit(info.flags, 2, r->isDepthWriteEnabled);
        switch (data->depthFunction) { case 0: info.depthFunction = 0; break; case 1: info.depthFunction = 1; break; case 2: info.depthFunction = 2; break; case 3: info.depthFunction = 3; break; case 4: info.depthFunction = 4; break; case 5: info.depthFunction = 5; break; case 6: info.depthFunction = 6; break; case 7: info.depthFunction = 7; break; }
        depthStencil.Initialize(device, info);
    }
    {
        gfx::RasterizerStateInfo info; info.SetDefault(); info.cullMode = 0; switch (data->cullType) { case 0: info.cullMode = 0; break; case 1: info.cullMode = 2; break; case 2: info.cullMode = 1; break; }
        info.isScissorEnabled = true; info.isDepthClipEnabled = false; rasterizer.Initialize(device, info);
    }
}
} } }
