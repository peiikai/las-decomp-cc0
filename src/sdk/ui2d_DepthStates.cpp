// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the depth and stencil states that masks need. Names are guesses.
#include "sdk/gfx.h"
namespace nn { namespace gfx {
struct StencilStateInfoData { u8 failOperation, depthFailOperation, passOperation, function, reference; u8 p5[3]; u64 rest; };         // 0x10 bytes
struct StencilStateInfo : StencilStateInfoData { StencilStateInfo() : StencilStateInfoData() {} void SetDefault(); };       // 0x113e090
struct DepthStencilStateInfoData { u8 depthFunction, isStencilEnabled, p2, p3; u16 kind : 3, p4 : 13; StencilStateInfo front, back; u64 rest[3]; };       // 0x40 bytes: 0, 8, 0x18
struct DepthStencilStateInfo : DepthStencilStateInfoData { DepthStencilStateInfo() : DepthStencilStateInfoData() {} void SetDefault(); };        // 0x113e0a0
} }
namespace nn { namespace ui2d {
struct DepthState { void Initialize(gfx::detail::Device* device, const gfx::DepthStencilStateInfo& info); u32 d[7]; };       // 0x11466d0
struct GraphicsDepthStates { void Initialize(gfx::detail::Device* device); UNKNOWN(0, 0x360); DepthState none, write, test; };
// 0x1153180 _ZN2nn4ui2d19GraphicsDepthStates10InitializeEPNS_3gfx6detail6DeviceE
void GraphicsDepthStates::Initialize(gfx::detail::Device* device) {
    gfx::DepthStencilStateInfo info;
    info.SetDefault(); info.kind = 4; info.front.SetDefault(); info.front.function = 0; info.front.failOperation = 6; info.back.SetDefault(); info.back.function = 0; info.back.failOperation = 6; none.Initialize(device, info);
    info.SetDefault(); info.kind = 4; info.isStencilEnabled = 1; info.front.SetDefault(); info.front.function = 2; info.front.reference = 1; info.back.SetDefault(); info.back.function = 2; info.back.reference = 1; write.Initialize(device, info);
    info.SetDefault(); info.kind = 4; info.front.SetDefault(); info.front.passOperation = 3; info.front.function = 2; info.front.reference = 0; info.back.SetDefault(); info.back.passOperation = 3; info.back.function = 2; info.back.reference = 0; test.Initialize(device, info);
}
} }  // namespace nn::ui2d
