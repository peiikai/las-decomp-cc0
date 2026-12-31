// nn::atk::detail::StreamSound: a stream sound as the program sees it. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSound.h"
namespace nn { namespace atk { namespace detail {
// 0x10fb8a0 _ZN2nn3atk6detail11StreamSoundC2ERNS1_20SoundInstanceManagerIS2_EE
StreamSound::StreamSound(StreamSoundInstanceManager& m) : manager(m), isInitialized(false), cacheBuffer(nullptr), cacheSize(0) {}
// 0x10fb940 _ZN2nn3atk6detail11StreamSound10InitializeEPv
bool StreamSound::Initialize(void* receiver) {
    if (!BasicSound::Initialize(receiver)) { return false; }
    temporaryHandle = nullptr; for (int i = 0; i < StreamTrackCount; i++) { trackVolumes[i].InitValue(0.0f); trackVolumes[i].SetTarget(1.0f, 1); } for (int i = 0; i < 2; i++) { channelFlags[i] = 0; } isInitialized = true; return true;
}
// 0x10fba10 _ZN2nn3atk6detail11StreamSound8FinalizeEv
void StreamSound::Finalize() { if (!isInitialized) { return; } isInitialized = false; BasicSound::Finalize(); manager.Free(this); }
// 0x10fbab0 _ZN2nn3atk6detail11StreamSound5SetupERKNS1_6driver17StreamSoundPlayer8SetupArgE
void StreamSound::Setup(const driver::StreamSoundPlayer::SetupArg& arg) {
    trackFlags = arg.allocTrackFlag;
    DriverCommand& commands = DriverCommand::GetInstance(); driver::StreamSoundSetupCommand* command = commands.AllocateCommand<driver::StreamSoundSetupCommand>(); command->id = driver::CommandId_StreamSoundSetup; command->player = &player; command->arg = arg; commands.PushCommand(command);
    for (int i = 0; i < StreamTrackCount; i++) { const int count = arg.tracks.track[i].channelCount; for (int n = 0; n < count; n++) { channelFlags[n] += 1 << i; } }
}
// 0x10fbe50 _ZN2nn3atk6detail11StreamSound7PrepareERKNS1_6driver17StreamSoundPlayer14PrepareBaseArgE
void StreamSound::Prepare(const driver::StreamSoundPlayer::PrepareBaseArg& arg) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::StreamSoundPrepareCommand* command = commands.AllocateCommand<driver::StreamSoundPrepareCommand>();
    command->id = driver::CommandId_StreamSoundPrepare; command->player = &player; command->arg.base = arg; command->arg.cacheBuffer = cacheBuffer; command->arg.cacheSize = cacheSize; commands.PushCommand(command);
}
// 0x10fbed0 _ZN2nn3atk6detail11StreamSound15PreparePrefetchEPKvRKNS1_6driver17StreamSoundPlayer14PrepareBaseArgE
void StreamSound::PreparePrefetch(const void* file, const driver::StreamSoundPlayer::PrepareBaseArg& arg) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::StreamSoundPreparePrefetchCommand* command = commands.AllocateCommand<driver::StreamSoundPreparePrefetchCommand>();
    command->id = driver::CommandId_StreamSoundPreparePrefetch; command->player = &player; command->arg.prefetchFile = file; command->arg.base = arg; commands.PushCommand(command);
}
// 0x10fbf50 _ZN2nn3atk6detail11StreamSound15UpdateMoveValueEv
void StreamSound::UpdateMoveValue() { BasicSound::UpdateMoveValue(); u16 flags = trackFlags; for (int i = 0; i < StreamTrackCount; i++, flags >>= 1) { if (flags & 1) { trackVolumes[i].Update(); } } }
// 0x10fc060 _ZN2nn3atk6detail11StreamSound13OnUpdateParamEv
void StreamSound::OnUpdateParam() {
    DriverCommand& commands = DriverCommand::GetInstance(); u16 flags = trackFlags;
    for (int i = 0; i < StreamTrackCount; i++, flags >>= 1) {
        if (!(flags & 1)) { continue; }
        driver::StreamSoundTrackCommand* command = commands.AllocateCommand<driver::StreamSoundTrackCommand>(); command->id = driver::CommandId_StreamSoundTrackVolume; command->player = &player; command->trackFlags = 1 << i; command->value = trackVolumes[i].GetValue(); commands.PushCommand(command);
    }
}
// 0x10fc130 _ZN2nn3atk6detail11StreamSound14SetTrackVolumeEjfi
void StreamSound::SetTrackVolume(u32 flags, float volume, int frames) {
    if (flags == 0) { return; } if (volume < 0.0f) { volume = 0.0f; }
    u32 mask = trackFlags & flags; for (int i = 0; i < StreamTrackCount; i++, mask >>= 1) { if (mask & 1) { trackVolumes[i].SetTarget(volume, frames); } }
}
// 0x10fc3d0 _ZN2nn3atk6detail11StreamSound22OnUpdatePlayerPriorityEv
void StreamSound::OnUpdatePlayerPriority() { const int p = GetPlayerPriority(); manager.UpdatePriority(this, p); }
// 0x10fc4c0 _ZN2nn3atk6detail11StreamSound25IsAttachedTemporaryHandleEv
bool StreamSound::IsAttachedTemporaryHandle() { return temporaryHandle != nullptr; }
// 0x10fc4e0 _ZNK2nn3atk6detail11StreamSound18ReadStreamDataInfoEPNS0_14StreamDataInfoE
bool StreamSound::ReadStreamDataInfo(StreamDataInfo* info) const { if (!isPlayerAvailable) { return false; } return player.ReadStreamDataInfo(info); }
// 0x10fc500 _ZNK2nn3atk6detail11StreamSound21GetPlaySamplePositionEb
s64 StreamSound::GetPlaySamplePosition(bool isOriginal) const { if (!isPlayerAvailable) { return 0; } return player.GetPlaySamplePosition(isOriginal); }
// 0x10fc520 _ZNK2nn3atk6detail11StreamSound10IsPreparedEv
bool StreamSound::IsPrepared() const { if (!isPlayerAvailable) { return false; } return player.IsPrepared(); }
// 0x10fc550 _ZNK2nn3atk6detail11StreamSound18GetRuntimeTypeInfoEv
inline const RuntimeTypeInfo* StreamSound::GetRuntimeTypeInfoStatic() { static const RuntimeTypeInfo info(BasicSound::GetRuntimeTypeInfoStatic()); return &info; }
const RuntimeTypeInfo* StreamSound::GetRuntimeTypeInfo() const { return GetRuntimeTypeInfoStatic(); }
// 0x10fc650 _ZN2nn3atk6detail11StreamSound9GetPlayerEv
driver::BasicSoundPlayer& StreamSound::GetPlayer() { return player; }
} } }
