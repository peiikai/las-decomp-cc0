// nn::gfx: the description structures and their default values, and what the device wants for alignments. Names after nn::gfx as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
struct NVNcommandBuffer;
namespace nn { namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); } }
extern void (*nvnDeviceGetInteger)(const void* device, int what, int* value);
namespace nn { namespace gfx {
struct MultisampleStateInfo { void SetDefault(); u8 sampleCount, p1; u16 isAlphaToCoverageEnabled : 1, rest : 15; int sampleMask; };        // 8 bytes
struct RasterizerStateInfo { void SetDefault(); u8 fillMode, frontFace, cullMode, primitiveTopologyType; u16 isRasterEnabled : 1, isMultisampleEnabled : 1, isDepthClipEnabled : 1, isScissorEnabled : 1, rest : 12; u8 conservative, p7; float slopeScaledDepthBias; int depthBias; float depthBiasClamp, p14; MultisampleStateInfo multisample; };       // 0x20 bytes
struct BlendStateInfo { void SetDefault(); u8 p0, logicOperation; u16 isAlphaToCoverageEnabled : 1, isDualSource : 1, isIndependent : 1, isLogicOperationEnabled : 1, rest : 12; float constant[4]; u32 p14; const void* targets; };      // 0x20 bytes, names of the bits are guesses
namespace detail {
// 0x113df90 _ZN2nn3gfx6detail11SamplerInfo10SetDefaultEv
void SamplerInfo::SetDefault() { addressU = 2; addressV = 2; addressW = 2; p3 = 0; borderColor = 0; maxAnisotropy = 1; filter = 0x2a; minLod = -1000.0f; maxLod = 1000.0f; lodBias = 0.0f; }
}  // namespace detail
// 0x113dfc0 _ZN2nn3gfx20MultisampleStateInfo10SetDefaultEv
void MultisampleStateInfo::SetDefault() { isAlphaToCoverageEnabled = false; sampleCount = 1; sampleMask = -1; }
// 0x113dfe0 _ZN2nn3gfx19RasterizerStateInfo10SetDefaultEv
void RasterizerStateInfo::SetDefault() {
    fillMode = 2; frontFace = 0; cullMode = 2; primitiveTopologyType = 3; isRasterEnabled = false; isMultisampleEnabled = false; isDepthClipEnabled = false; isScissorEnabled = false; depthBias = 0; depthBiasClamp = 0.0f; slopeScaledDepthBias = 0.0f; conservative = 0; multisample.SetDefault();
}
// 0x113e060 _ZN2nn3gfx14BlendStateInfo10SetDefaultEv
void BlendStateInfo::SetDefault() { isAlphaToCoverageEnabled = false; isDualSource = false; isIndependent = false; isLogicOperationEnabled = false; constant[0] = 0.0f; constant[1] = 0.0f; constant[2] = 0.0f; constant[3] = 1.0f; p0 = 0; logicOperation = 5; targets = nullptr; }
namespace detail {
struct DeviceData { void* nvnDevice; };
inline void GetInteger(const void* device, int what, int* value) { nvnDeviceGetInteger(device, what, value); }
// 0x113e2c0 _ZN2nn3gfx6detail18GetBufferAlignmentEPKNS1_10DeviceDataEi
size_t GetBufferAlignment(const DeviceData* device, int access) {
    int alignment = 8;
    if (access & 0x10) { int value; GetInteger(device->nvnDevice, 4, &value); alignment = alignment < value ? value : alignment; }
    if (access & 0x200) { int value; GetInteger(device->nvnDevice, 0xd, &value); alignment = alignment < value ? value : alignment; GetInteger(device->nvnDevice, 0x35, &value); alignment = alignment < value ? value : alignment; }
    if (access & 0x800) { int value; GetInteger(device->nvnDevice, 0xa, &value); alignment = alignment < value ? value : alignment; }
    if (access & 0x40) { alignment = alignment < 0x20 ? 0x20 : alignment; }
    if (access & 0x1a0) { alignment = alignment < 0x200 ? 0x200 : alignment; }
    return alignment;
}
// 0x113e610 _ZN2nn3gfx6detail16GetShaderPadSizeEPKNS1_10DeviceDataE
size_t GetShaderPadSize(const DeviceData* device) { int value; GetInteger(device->nvnDevice, 0x13, &value); return value; }
// 0x113e650 _ZN2nn3gfx6detail18GetTexturePoolSizeEPKNS1_10DeviceDataE
size_t GetTexturePoolSize(const DeviceData* device) { int value; GetInteger(device->nvnDevice, 0x14, &value); return value; }
// The driver calls this when a command buffer has used up its memory.
struct OutOfMemoryEventArg { size_t minRequiredSize; };
struct CommandMemoryHandlers { UNKNOWN(0, 0xd0); void (*outOfCommandMemory)(CommandMemoryHandlers* commandBuffer, const OutOfMemoryEventArg& arg); void (*outOfControlMemory)(CommandMemoryHandlers* commandBuffer, const OutOfMemoryEventArg& arg); };
// 0x113e790 _ZN2nn3gfx6detail21CommandMemoryCallbackEP16NVNcommandBufferimPv
void CommandMemoryCallback(NVNcommandBuffer*, int event, size_t minSize, void* data) {
    CommandMemoryHandlers* commandBuffer = static_cast<CommandMemoryHandlers*>(data);
    OutOfMemoryEventArg arg; arg.minRequiredSize = minSize;
    switch (event) {
    case 0: commandBuffer->outOfCommandMemory(commandBuffer, arg); break;
    case 1: commandBuffer->outOfControlMemory(commandBuffer, arg); break;
    default: ::nn::detail::UnexpectedDefaultImpl("", "", 0);
    }
}
}  // namespace detail
} }  // namespace nn::gfx
