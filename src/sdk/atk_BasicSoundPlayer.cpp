// nn::atk::detail::driver::BasicSoundPlayer: what all players in the sound thread have in common. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_BasicSoundCommand.h"
namespace nn { namespace atk { namespace detail { namespace driver {
inline void ClearSends(float* p) { for (int i = 0; i < 4; i++) { p[i] = 0.0f; } }
// 0x10ead00 _ZN2nn3atk6detail6driver16BasicSoundPlayer10InitializeEPv
void BasicSoundPlayer::Initialize(void* receiver) {
    isPaused = false; param.output.volume = 1.0f; param.volume = 1.0f; p3c = false; isActive = false; param.pitch = 1.0f; param.lpfFrequency = 0.0f; param.biquadValue = 0.0f; isFinished = false; param.biquadType = -1; outputReceiver = receiver; param.panMode = 0; isStarted = false; param.output.surroundPan = 0.0f; param.panCurve = 0; param.outputLine = 1; param.output.mixMode = 0; param.output.pan = 0.0f; ClearSends(param.output.sends); param.p78 = nullptr;
}
// OPEN 0x10eadb0 _ZN2nn3atk6detail6driver16BasicSoundPlayerD0Ev: like 0x10eac50, another word for the stop
} } } }
