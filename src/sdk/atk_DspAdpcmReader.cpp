// nn::atk::detail::DspAdpcmReader: reads one ADPCM channel with the header of the public tools. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSoundPlayer.h"
namespace nn { namespace atk { namespace detail {
// 0x10f0b00 _ZN2nn3atk6detail14DspAdpcmReaderC2Ev
DspAdpcmReader::DspAdpcmReader() : header(nullptr) {}
// 0x10f0b10 _ZNK2nn3atk6detail14DspAdpcmReader12ReadWaveInfoEPNS1_8WaveInfoE
bool DspAdpcmReader::ReadWaveInfo(WaveInfo* info) const {
    const DspAdpcmFile* file = header; info->format = static_cast<SampleFormat>(2); info->isLoop = false; info->channelCount = 1; info->sampleRate = file->sampleRate; info->loopStart = 0; info->loopEnd = file->sampleCount;
    info->channel[0].address = header->data; info->channel[0].parameter = file->parameter; info->channel[0].context = file->context; return true;
}
} } }
