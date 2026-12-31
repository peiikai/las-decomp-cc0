// nn::atk::SoundStartable: starts sounds by number or name. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundActor.h"
namespace nn { namespace atk {
// 0x10e6470 _ZN2nn3atk14SoundStartable10StartSoundEPNS0_11SoundHandleEPKcPKNS1_9StartInfoE
SoundStartable::StartResult SoundStartable::StartSound(SoundHandle* handle, const char* name, const StartInfo* info) {
    const u32 id = GetItemId(name, nullptr); if (id == 0xffffffff) { return StartResult(StartResult::ErrorInvalidLabelString); }
    return StartSound(handle, id, info);
}
// 0x10e6510 _ZN2nn3atk14SoundStartable9HoldSoundEPNS0_11SoundHandleEPKcPKNS1_9StartInfoE
SoundStartable::StartResult SoundStartable::HoldSound(SoundHandle* handle, const char* name, const StartInfo* info) {
    const u32 id = GetItemId(name, nullptr); if (id == 0xffffffff) { return StartResult(StartResult::ErrorInvalidLabelString); }
    return SetupSound(handle, id, false, nullptr, info);
}
} }
