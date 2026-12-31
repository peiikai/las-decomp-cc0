// nn::vfx: the table of the 32 samplers that every effect can use. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
struct TextureSamplerSetting { const void* p0; u8 addressU, addressV, filter, p3; float maxLod, lodBias, pc, p10; u8 p14; };        // 8, 9, 0xa
struct TextureSampler {                                                    // 0xa8 bytes
    TextureSampler() {}
    void Initialize(gfx::detail::Device* device, const TextureSamplerSetting& s) {
        isInitialized = false; setting = s; gfx::detail::SamplerInfo info; info.SetDefault(); info.filter = setting.filter == 0 ? 0x2a : 0x15;
        switch (setting.addressU) { case 0: info.addressU = 1; break; case 1: info.addressU = 0; break; case 2: info.addressU = 2; break; case 3: info.addressU = 4; break; }
        switch (setting.addressV) { case 0: info.addressV = 1; break; case 1: info.addressV = 0; break; case 2: info.addressV = 2; break; case 3: info.addressV = 4; break; }
        info.addressW = 1; sampler.Initialize(device, info); isInitialized = true;
    }
    void Finalize(gfx::detail::Device* device) { sampler.Finalize(device); }
    bool isInitialized; TextureSamplerSetting setting; gfx::detail::DescriptorSlot slot; gfx::detail::Sampler sampler;        // 8, 0x28, 0x30
};
extern TextureSampler* s_Samplers; extern int s_SamplerCount;              // data_1c95d58, data_1c95d60
// OPEN 0x11af4b0 _ZN2nn3vfx6detail18InitializeSamplersEPNS_3gfx6detail6DeviceEPNS1_4HeapE: 13 places: the end of the inner table is calculated before the loop there, after it here
void InitializeSamplers(gfx::detail::Device* device, Heap* heap) {
    if (s_Samplers != nullptr) { Warning("Texture Sampler Table Already Created.\n"); return; }
    s_SamplerCount = 32; s_Samplers = static_cast<TextureSampler*>(heap->Allocate(sizeof(TextureSampler) * 32, 128)); TextureSampler* table = s_Samplers; int n = 0;
    for (int filter = 0; filter < 2; ++filter) { for (int u = 0; u < 4; ++u) { for (int v = 0; v < 4; ++v) {
        TextureSamplerSetting s = {}; s.addressU = static_cast<u8>(u); s.addressV = static_cast<u8>(v); s.filter = static_cast<u8>(filter); TextureSampler* t = new (table) TextureSampler(); t->Initialize(device, s); ++table;
    } } }
}
// 0x11af8a0 _ZN2nn3vfx6detail16FinalizeSamplersEPNS_3gfx6detail6DeviceEPNS1_4HeapE
void FinalizeSamplers(gfx::detail::Device* device, Heap* heap) {
    for (int i = 0; i < s_SamplerCount; ++i) { s_Samplers[i].Finalize(device); }
    heap->Free(s_Samplers); s_SamplerCount = 0; s_Samplers = nullptr;
}
} } }
