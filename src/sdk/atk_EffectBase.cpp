// nn::atk::EffectBase: what the effects of the sound library share.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Effect.h"
namespace nn { namespace atk {
// 0x11136b0 _ZN2nn3atk10EffectBaseC2Ev
EffectBase::EffectBase() : active(false), sampleRate(SampleRate_48000) {}

// 0x1113710 _ZN2nn3atk10EffectBase15SetEffectBufferEPvm
void EffectBase::SetEffectBuffer(void* memory, size_t size) { buffer = memory; bufferSize = size; }

// 0x1113720 _ZN2nn3atk10EffectBase23ConvertChannelModeToIntENS1_11ChannelModeE
int EffectBase::ConvertChannelModeToInt(ChannelMode mode) {
    switch (mode) { case ChannelMode_1Ch: return 1; case ChannelMode_2Ch: return 2; case ChannelMode_4Ch: return 4; case ChannelMode_6Ch: return 6; default: NN_UNEXPECTED_DEFAULT; }
}

// 0x1113780 _ZN2nn3atk10EffectBase13SetSampleRateENS1_10SampleRateE
bool EffectBase::SetSampleRate(SampleRate rate) { if (active) return false; sampleRate = rate; return true; }

} }
