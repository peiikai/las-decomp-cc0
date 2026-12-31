// nn::gfx: pipeline states, built from their descriptions with the driver's state objects. Names after nn::gfx as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx_State.h"
namespace nn {
namespace util { class BitArray { public: BitArray(void* memory, size_t, int length) : words(static_cast<u64*>(memory)), length(length) {} void reset(); bool Test(int i) const { return (words[static_cast<u32>(i) >> 6] & (1ul << (i & 63))) != 0; } void Set(int i) { words[static_cast<u32>(i) >> 6] |= 1ul << (i & 63); } u64* words; int length; }; }       // reset: 0x1433660
namespace gfx { namespace detail {
enum { RasterizerFlag_RasterDisabled = 1, RasterizerFlag_Multisample = 2, RasterizerFlag_DepthClipDisabled = 4, BlendFlag_Independent = 4, BlendFlag_LogicOperation = 8 };
template <class T> inline bool Is(T flags, int mask) { return (flags & mask) != 0; }
inline void SetBit(u8& flags, int mask, bool isOn) { if (isOn) { flags |= mask; } else { flags &= ~mask; } }
struct RasterizerStateInfo { u8 fillMode, frontFace, cullMode, p3; u16 flags; u8 conservativeMode, p7; float slopeScaledDepthBias; int depthBias; float depthBiasClamp; u32 p14; u8 sampleCount, p19; u8 alphaToCoverageFlag; u32 sampleMask; };       // 0, 1, 2, 4, 6, 8, 0xc, 0x10, 0x18, 0x1a, 0x1c
struct BlendTargetStateInfo { u8 blendFlag; u8 sourceColor, destinationColor, colorFunction, sourceAlpha, destinationAlpha, alphaFunction; u8 channelMask; u8 p8[0x18]; };       // 0x20 bytes
struct BlendStateInfo { u8 targetCount, logicOperation; u16 flags; float blendColor[4]; const BlendTargetStateInfo* targets; };       // 0, 1, 2, 4, 0x18
struct VertexAttributeStateInfo { u8 semanticIndex; s16 slot; u16 bufferIndex; u32 offset; int format; const char* name; u64 p18[2]; };       // 0, 2, 4, 8, 0xc, 0x10
struct VertexBufferStateInfo { int stride, divisor; u64 p8; };              // 0x10 bytes
struct VertexStateInfo { u16 attributeCount, bufferCount; const VertexAttributeStateInfo* attributes; const VertexBufferStateInfo* buffers; };       // 0, 2, 8, 0x10
struct ViewportScissorStateInfo { u8 scissorFlag; u16 viewportCount; const ViewportStateInfo* viewports; const ScissorStateInfo* scissors; };        // 0, 2, 8, 0x10
class ShaderData; int GetInterfaceSlot(const ShaderData* shader, int stage, int type, const char* name);       // 0x1145cc0
// 0x1146260 _ZN2nn3gfx6detail25InitializeRasterizerStateEPNS1_19RasterizerStateDataEPNS1_10DeviceDataERKNS1_19RasterizerStateInfoE
void InitializeRasterizerState(RasterizerStateData* self, DeviceData*, const RasterizerStateInfo& info) {
    void* multisample = self->multisampleState; nvnPolygonStateSetDefaults(&self->polygonState); nvnPolygonStateSetCullFace(&self->polygonState, GetCullFace(info.cullMode)); nvnPolygonStateSetFrontFace(&self->polygonState, GetFrontFace(info.frontFace)); nvnPolygonStateSetPolygonMode(&self->polygonState, GetPolygonMode(info.fillMode));
    const int depthBias = info.depthBias; self->offsetUnits = static_cast<float>(depthBias); const float clamp = info.depthBiasClamp; self->offsetClamp = clamp; const float factor = info.slopeScaledDepthBias; self->offsetFactor = factor; nvnPolygonStateSetPolygonOffsetEnables(&self->polygonState, ((factor != 0.0f) | (clamp != 0.0f) | (depthBias != 0)) ? 7 : 0);
    self->sampleMask = info.sampleMask;
    nvnMultisampleStateSetDefaults(multisample); nvnMultisampleStateSetMultisampleEnable(multisample, Is(info.flags, RasterizerFlag_Multisample)); nvnMultisampleStateSetSamples(multisample, info.sampleCount > 1 ? info.sampleCount : 0); nvnMultisampleStateSetAlphaToCoverageEnable(multisample, Is(info.alphaToCoverageFlag, 1));
    SetBit(self->flags, 1, Is(info.flags, RasterizerFlag_Multisample)); SetBit(self->flags, 2, !Is(info.flags, RasterizerFlag_DepthClipDisabled)); SetBit(self->flags, 4, !Is(info.flags, RasterizerFlag_RasterDisabled)); SetBit(self->flags, 8, info.conservativeMode == 1);
    self->state = 1;
}
// OPEN 0x1146490 _ZN2nn3gfx6detail20InitializeBlendStateEPNS1_14BlendStateDataEPNS1_10DeviceDataERKNS1_14BlendStateInfoE: two registers are changed over and self is reloaded late
void InitializeBlendState(BlendStateData* self, DeviceData*, const BlendStateInfo& info) {
    const BlendTargetStateInfo* targets = info.targets;
    for (int i = 0; i < 4; ++i) { self->blendColor[i] = info.blendColor[i]; }
    u32* color = &self->colorState; u32* channelMask = &self->channelMask; NVNblendState* blends = self->targets; nvnColorStateSetDefaults(color); nvnChannelMaskStateSetDefaults(channelMask); self->targetCount = info.targetCount;
    for (size_t i = 0; i < info.targetCount; ++i, ++blends) {
        const BlendTargetStateInfo& target = targets[Is(info.flags, BlendFlag_Independent) ? i : 0]; nvnColorStateSetBlendEnable(color, i, Is(target.blendFlag, 1)); nvnBlendStateSetDefaults(blends); nvnBlendStateSetBlendTarget(blends, i);
        nvnBlendStateSetBlendFunc(blends, GetBlendFactor(target.sourceColor), GetBlendFactor(target.destinationColor), GetBlendFactor(target.sourceAlpha), GetBlendFactor(target.destinationAlpha)); nvnBlendStateSetBlendEquation(blends, GetBlendEquation(target.colorFunction), GetBlendEquation(target.alphaFunction));
        nvnChannelMaskStateSetChannelMask(channelMask, i, Is(target.channelMask, 1), Is(target.channelMask, 2), Is(target.channelMask, 4), Is(target.channelMask, 8));
    }
    if (Is(info.flags, BlendFlag_LogicOperation)) { nvnColorStateSetLogicOp(color, GetLogicOperation(info.logicOperation)); }
    self->state = 1;
}
// 0x1146890 _ZN2nn3gfx6detail24GetVertexStateMemorySizeERKNS1_15VertexStateInfoE
size_t GetVertexStateMemorySize(const VertexStateInfo& info) {
    int last = -1;
    for (int i = 0, count = info.attributeCount; i < count; ++i) { const VertexAttributeStateInfo& attribute = info.attributes[i]; if (attribute.slot < 0 || attribute.name != nullptr) { last = 15; } else { last = last < attribute.slot ? attribute.slot : last; } }
    return sizeof(NVNvertexStreamState) * info.bufferCount + sizeof(NVNvertexAttribState) * (last + 1);
}
// 0x1146940 _ZN2nn3gfx6detail21InitializeVertexStateEPNS1_15VertexStateDataEPNS1_10DeviceDataERKNS1_15VertexStateInfoEPKNS1_10ShaderDataE
void InitializeVertexState(VertexStateData* self, DeviceData*, const VertexStateInfo& info, const ShaderData* shader) {
    self->bufferCount = info.bufferCount; self->attributes = reinterpret_cast<NVNvertexAttribState*>(self->buffers + info.bufferCount);
    for (int i = 0; i < info.bufferCount; ++i) { NVNvertexStreamState* buffer = &self->buffers[i]; const VertexBufferStateInfo& bufferInfo = info.buffers[i]; nvnVertexStreamStateSetDefaults(buffer); nvnVertexStreamStateSetStride(buffer, bufferInfo.stride); nvnVertexStreamStateSetDivisor(buffer, bufferInfo.divisor); }
    u64 memory[4] = {}; util::BitArray used(memory, sizeof(memory), 256); used.reset(); int last = -1;
    for (int i = 0; i < info.attributeCount; ++i) {
        const VertexAttributeStateInfo& attributeInfo = info.attributes[i]; const int slot = shader != nullptr && attributeInfo.name != nullptr ? GetInterfaceSlot(shader, 0, 0, attributeInfo.name) : attributeInfo.slot; if (slot < 0) { continue; }
        NVNvertexAttribState* attribute = &self->attributes[slot]; nvnVertexAttribStateSetDefaults(attribute); nvnVertexAttribStateSetFormat(attribute, GetAttributeFormat(attributeInfo.format), attributeInfo.offset); nvnVertexAttribStateSetStreamIndex(attribute, attributeInfo.bufferIndex);
        used.Set(slot); last = last < slot ? slot : last;
    }
    self->attributeCount = info.attributeCount != 0 ? last + 1 : 0;
    if (last >= info.attributeCount) { for (int i = 0; i <= last; ++i) { if (!used.Test(i)) { nvnVertexAttribStateSetDefaults(&self->attributes[i]); } } }
    self->state = 1;
}
// 0x1146cc0 _ZN2nn3gfx6detail30InitializeViewportScissorStateEPNS1_24ViewportScissorStateDataEPNS1_10DeviceDataERKNS1_24ViewportScissorStateInfoE
void InitializeViewportScissorState(ViewportScissorStateData* self, DeviceData*, const ViewportScissorStateInfo& info) {
    self->scissorFlag = info.scissorFlag; self->count = info.viewportCount; const ViewportStateInfo* viewports = info.viewports; const ScissorStateInfo* scissors = info.scissors;
    self->viewport[0] = viewports->x; self->viewport[1] = viewports->y; self->viewport[2] = viewports->width; self->viewport[3] = viewports->height; self->nearZ = viewports->minDepth; self->farZ = viewports->maxDepth;
    if (Is(info.scissorFlag, 1)) { self->scissor[0] = scissors->x; self->scissor[1] = scissors->y; self->scissor[2] = scissors->width; self->scissor[3] = scissors->height; } else { self->scissor[0] = 0; self->scissor[1] = 0; self->scissor[2] = 0x7fffffff; self->scissor[3] = 0x7fffffff; }
    const size_t count = info.viewportCount - 1; float* viewport = self->arrays; float* range = viewport + count * 4; int* scissor = reinterpret_cast<int*>(range + count * 2); for (int i = 1; i < self->count; ++i) { float* toRange = &range[(i - 1) * 2]; float* to = &viewport[(i - 1) * 4]; const ViewportStateInfo& from = viewports[i]; to[0] = from.x; to[1] = from.y; to[2] = from.width; to[3] = from.height; toRange[0] = from.minDepth; toRange[1] = from.maxDepth; }
    for (int i = 1; i < self->count; ++i) { const u32 index = i - 1; const ScissorStateInfo& from = scissors[i]; if (Is(info.scissorFlag, 1)) { scissor[static_cast<int>(index * 4)] = from.x; scissor[static_cast<int>(index * 4) + 1] = from.y; scissor[static_cast<int>(index * 4) + 2] = from.width; scissor[static_cast<int>(index * 4) + 3] = from.height; } else { scissor[static_cast<int>(index * 4)] = 0; scissor[static_cast<int>(index * 4) + 1] = 0; scissor[static_cast<int>(index * 4) + 2] = 0x7fffffff; scissor[static_cast<int>(index * 4) + 3] = 0x7fffffff; } }
    self->state = 1;
}
} } }
