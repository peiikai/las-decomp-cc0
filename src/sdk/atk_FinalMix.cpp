// nn::atk::FinalMix: the last mixer, whose output goes to the devices.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Command.h"
namespace nn { namespace atk {
// 0x11177d0 _ZN2nn3atk8FinalMix10InitializeEPNS_5audio19AudioRendererConfigEibPvm
bool FinalMix::Initialize(audio::AudioRendererConfig* config, int channels, bool isEnabled, void* buffer, size_t size) {
    BufferAllocator allocator(buffer, size);
    void* p = allocator.Allocate(OutputMixer::GetRequiredMemorySize(1, isEnabled), 8);
    OutputMixer::Initialize(1, isEnabled, p, OutputMixer::GetRequiredMemorySize(1, isEnabled));
    channelCount = channels; referenceCount = 0; return audio::AcquireFinalMix(config, &mix, GetBusCount() * GetChannelCount());
}
} }
