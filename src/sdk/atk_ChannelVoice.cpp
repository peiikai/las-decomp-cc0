// nn::atk::detail::driver::ChannelVoice: gives a voice of the renderer back.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_MultiVoice.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x1110040 _ZN2nn3atk6detail6driver12ChannelVoice4FreeEv
void ChannelVoice::Free() {
    state = VoiceState_Stop;
    if (voice != nullptr) { reinterpret_cast<LowLevelVoiceTable&>(HardwareManager::GetInstance().voices).Free(voice); voice = nullptr; }
}
} } } }
