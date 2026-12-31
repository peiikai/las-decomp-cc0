// nn::atk::detail::driver::StreamSoundPlayer::Channel: a source of its own, because the player calls it as a function. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundPlayer.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x11069c0 _ZN2nn3atk6detail6driver17StreamSoundPlayer7Channel16AppendWaveBufferEPNS2_10WaveBufferEb
void StreamSoundPlayer::Channel::AppendWaveBuffer(WaveBuffer* buffer, bool isLast) { if (voice != nullptr) { voice->AppendWaveBuffer(0, buffer, isLast); } }
} } } }
