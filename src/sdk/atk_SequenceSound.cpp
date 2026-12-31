// nn::atk::detail::SequenceSound: a sequence sound as the program sees it. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SequenceSound.h"
namespace nn { namespace atk { namespace detail {
// 0x10f3490 _ZN2nn3atk6detail13SequenceSoundC2ERNS1_20SoundInstanceManagerIS2_EE
SequenceSound::SequenceSound(SequenceSoundInstanceManager& m) : manager(m), isInitialized(false), isPrepareCalled(false) {}
// 0x10f34e0 _ZN2nn3atk6detail13SequenceSound10InitializeEPv
bool SequenceSound::Initialize(void* receiver) {
    if (!BasicSound::Initialize(receiver)) return false;
    temporaryHandle = nullptr; isPrepareCalled = false; isInitialized = true; return true;
}
// 0x10f3530 _ZN2nn3atk6detail13SequenceSound8FinalizeEv
void SequenceSound::Finalize() {
    if (!isInitialized) return;
    isInitialized = false; isPrepareCalled = false; BasicSound::Finalize(); manager.Free(this);
}
// 0x10f35d0 _ZN2nn3atk6detail13SequenceSound5SetupEPNS1_6driver22SequenceTrackAllocatorEjPNS3_14NoteOnCallbackEhbPFvtPNS1_30SequenceUserProcedureParameterEPvESA_
void SequenceSound::Setup(driver::SequenceTrackAllocator* trackAllocator, u32 trackFlags, driver::NoteOnCallback* callback, u8 channelPriority, bool isReleasePriorityFix, SequenceUserProcedure procedure, void* procedureArgument) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::SequenceSoundSetupCommand* command = commands.AllocateCommand<driver::SequenceSoundSetupCommand>();
    command->id = driver::CommandId_SequenceSoundSetup; command->player = &player; command->arg.trackAllocator = trackAllocator; command->arg.trackFlags = trackFlags; command->arg.callback = callback;
    command->channelPriority = channelPriority; command->isReleasePriorityFix = isReleasePriorityFix; command->userProcedure = procedure; command->userProcedureArgument = procedureArgument; commands.PushCommand(command);
}
inline void SequenceSound::Skip(driver::SequenceSoundPlayer::StartOffsetType type, int offset) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::SequenceSoundSkipCommand* command = commands.AllocateCommand<driver::SequenceSoundSkipCommand>();
    command->id = driver::CommandId_SequenceSoundSkip; command->player = &player; command->offsetType = type; command->offset = offset; commands.PushCommand(command);
}
// 0x10f3670 _ZN2nn3atk6detail13SequenceSound7PrepareERKNS1_6driver17SequenceSoundDataERKNS3_19SequenceSoundPlayer9StartInfoE
void SequenceSound::Prepare(const driver::SequenceSoundData& data, const driver::SequenceSoundPlayer::StartInfo& info) {
    {
        DriverCommand& commands = DriverCommand::GetInstance(); driver::SequenceSoundPrepareCommand* command = commands.AllocateCommand<driver::SequenceSoundPrepareCommand>();
        command->id = driver::CommandId_SequenceSoundPrepare; command->player = &player;
        driver::SequenceSoundPlayer::PrepareArg arg; arg.sequenceFile = data.sequenceFile; for (int i = 0; i < 4; i++) { arg.bankFiles[i] = data.bankFiles[i]; arg.waveArchiveFiles[i] = data.waveArchiveFiles[i]; arg.isWaveArchiveIndividual[i] = data.isWaveArchiveIndividual[i]; }
        arg.sequenceOffset = info.sequenceOffset; arg.delayTime = info.delayTime; arg.delayCount = info.delayCount; arg.updateType = info.updateType; command->arg = arg; commands.PushCommand(command);
    }
    if (info.offset > 0) { Skip(info.offsetType, info.offset); }
    isPrepareCalled = true;
}
// 0x10f37b0 _ZN2nn3atk6detail13SequenceSound22OnUpdatePlayerPriorityEv
void SequenceSound::OnUpdatePlayerPriority() { const int p = GetPlayerPriority(); manager.UpdatePriority(this, p); }
// 0x10f38a0 _ZN2nn3atk6detail13SequenceSound13SetTrackPitchEjf
void SequenceSound::SetTrackPitch(u32 trackFlags, float pitch) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::SequenceSoundTrackCommand* command = commands.AllocateCommand<driver::SequenceSoundTrackCommand>();
    command->id = driver::CommandId_SequenceSoundTrackPitch; command->player = &player; command->trackFlags = trackFlags; command->value = pitch; commands.PushCommand(command);
}
// 0x10f3910 _ZN2nn3atk6detail13SequenceSound25IsAttachedTemporaryHandleEv
bool SequenceSound::IsAttachedTemporaryHandle() { return temporaryHandle != nullptr; }
// 0x10f3930 _ZN2nn3atk6detail13SequenceSound7PrepareERKNS1_6driver19SequenceSoundLoader8LoadInfoERKNS3_19SequenceSoundPlayer9StartInfoE
void SequenceSound::Prepare(const driver::SequenceSoundLoader::LoadInfo& loadInfo, const driver::SequenceSoundPlayer::StartInfo& info) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::SequenceSoundLoadCommand* command = commands.AllocateCommand<driver::SequenceSoundLoadCommand>();
    command->id = driver::CommandId_SequenceSoundLoad; command->player = &player; command->info = info;
    command->arg.archive = loadInfo.archive; command->arg.manager = loadInfo.manager; command->arg.slots = loadInfo.slots; command->arg.sequence = *loadInfo.sequence;
    for (int i = 0; i < 4; i++) { command->arg.banks[i] = *loadInfo.banks[i]; } commands.PushCommand(command);
}
// 0x10f39f0 _ZNK2nn3atk6detail13SequenceSound18GetRuntimeTypeInfoEv
inline const RuntimeTypeInfo* SequenceSound::GetRuntimeTypeInfoStatic() { static const RuntimeTypeInfo info(BasicSound::GetRuntimeTypeInfoStatic()); return &info; }
const RuntimeTypeInfo* SequenceSound::GetRuntimeTypeInfo() const { return GetRuntimeTypeInfoStatic(); }
// 0x10f3af0 _ZNK2nn3atk6detail13SequenceSound10IsPreparedEv
bool SequenceSound::IsPrepared() const { if (isPrepareCalled) return true; return isPlayerAvailable ? player.IsPrepared() : false; }
// 0x10f3b20 _ZN2nn3atk6detail13SequenceSound9GetPlayerEv
driver::BasicSoundPlayer& SequenceSound::GetPlayer() { return player; }
} } }
