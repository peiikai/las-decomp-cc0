// nn::atk::detail::AdvancedWaveSound: a sound made of clips as the program sees it, see the header.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_AdvancedWaveSound.h"
namespace nn { namespace atk { namespace detail {
// 0x10e83b0 _ZN2nn3atk6detail17AdvancedWaveSoundC2ERNS1_20SoundInstanceManagerIS2_EE
AdvancedWaveSound::AdvancedWaveSound(SoundInstanceManager<AdvancedWaveSound>& m) : manager(m), isInitialized(false) {}
// 0x10e8490 _ZN2nn3atk6detail17AdvancedWaveSound10InitializeEPv
bool AdvancedWaveSound::Initialize(void* receiver) { if (!BasicSound::Initialize(receiver)) { return false; } temporaryHandle = nullptr; isInitialized = true; return true; }
// 0x10e84d0 _ZN2nn3atk6detail17AdvancedWaveSound8FinalizeEv
void AdvancedWaveSound::Finalize() { if (!isInitialized) { return; } isInitialized = false; temporaryHandle = nullptr; BasicSound::Finalize(); manager.Free(this); }
// 0x10e8570 _ZN2nn3atk6detail17AdvancedWaveSound7PrepareERKNS1_6driver23AdvancedWaveSoundPlayer16PrepareParameterE
void AdvancedWaveSound::Prepare(const driver::AdvancedWaveSoundPlayer::PrepareParameter& parameter) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::AdvancedWaveSoundPrepareCommand* command = commands.AllocateCommand<driver::AdvancedWaveSoundPrepareCommand>();
    command->id = driver::CommandId_AdvancedWaveSoundPrepare; command->player = &player; command->parameter = parameter; commands.PushCommand(command);
}
// 0x10e85e0 _ZN2nn3atk6detail17AdvancedWaveSound22OnUpdatePlayerPriorityEv
void AdvancedWaveSound::OnUpdatePlayerPriority() { const int p = GetPlayerPriority(); manager.UpdatePriority(this, p); }
// 0x10e86d0 _ZN2nn3atk6detail17AdvancedWaveSound25IsAttachedTemporaryHandleEv
bool AdvancedWaveSound::IsAttachedTemporaryHandle() { return temporaryHandle != nullptr; }
// 0x10e86e0 _ZN2nn3atk6detail17AdvancedWaveSound21DetachTemporaryHandleEv
void AdvancedWaveSound::DetachTemporaryHandle() {}
// 0x10e86f0 _ZNK2nn3atk6detail10BasicSound18GetRuntimeTypeInfoEv
// 0x10e8700 _ZNK2nn3atk6detail17AdvancedWaveSound10IsPreparedEv
bool AdvancedWaveSound::IsPrepared() const { return isPlayerAvailable ? player.IsPrepared() : false; }
// 0x10e8720 _ZN2nn3atk6detail17AdvancedWaveSound9GetPlayerEv
driver::BasicSoundPlayer& AdvancedWaveSound::GetPlayer() { return player; }
} } }
