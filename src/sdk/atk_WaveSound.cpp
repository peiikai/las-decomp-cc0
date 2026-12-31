// nn::atk::detail::WaveSound: a sound of one wave as the program sees it. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSound.h"
namespace nn { namespace atk { namespace detail {
// 0x1112d90 _ZN2nn3atk6detail9WaveSoundC2ERNS1_20SoundInstanceManagerIS2_EE
WaveSound::WaveSound(WaveSoundInstanceManager& m) : manager(m), isInitialized(false), isPrepareCalled(false), channelCount(0) {}
// 0x1112df0 _ZN2nn3atk6detail9WaveSound10InitializeEPv
bool WaveSound::Initialize(void* receiver) {
    if (!BasicSound::Initialize(receiver)) return false;
    temporaryHandle = nullptr; waveFile = nullptr; waveType = 0xff; isInitialized = true; isPrepareCalled = false; channelCount = 0; return true;
}
// 0x1112e40 _ZN2nn3atk6detail9WaveSound8FinalizeEv
void WaveSound::Finalize() {
    if (!isInitialized) return;
    isInitialized = false; isPrepareCalled = false; channelCount = 0; BasicSound::Finalize(); manager.Free(this);
}
// 0x1112ee0 _ZN2nn3atk6detail9WaveSound7PrepareEPKvS4_RKNS1_6driver15WaveSoundPlayer9StartInfoEh
void WaveSound::Prepare(const void* soundFile, const void* wave, const driver::WaveSoundPlayer::StartInfo& info, u8 type) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::WaveSoundPrepareCommand* command = commands.AllocateCommand<driver::WaveSoundPrepareCommand>();
    command->id = driver::CommandId_WaveSoundPrepare; command->player = &player; command->info = info; command->arg.waveSoundFile = soundFile; command->arg.waveFile = wave; command->arg.waveType = type; commands.PushCommand(command);
    waveType = type; waveFile = wave; isPrepareCalled = true;
    const WaveFileReader reader(waveFile, waveType); WaveInfo waveInfo; if (reader.ReadWaveInfo(&waveInfo, nullptr)) channelCount = waveInfo.channelCount < 2 ? waveInfo.channelCount : 2;
}
// 0x1112fe0 _ZN2nn3atk6detail9WaveSound7PrepareERKNS2_8LoadInfoERKNS1_6driver15WaveSoundPlayer9StartInfoE
void WaveSound::Prepare(const LoadInfo& loadInfo, const driver::WaveSoundPlayer::StartInfo& info) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::WaveSoundLoadCommand* command = commands.AllocateCommand<driver::WaveSoundLoadCommand>();
    command->id = driver::CommandId_WaveSoundLoad; command->player = &player; command->info = info;
    command->arg.manager = loadInfo.manager; command->arg.archive = loadInfo.archive; command->arg.slots = loadInfo.slots; command->arg.item = *loadInfo.item; command->arg.index = info.index; commands.PushCommand(command);
}
// 0x1113090 _ZN2nn3atk6detail9WaveSound19SetChannelParameterEib
void WaveSound::SetChannelParameter(int channelPriority, bool isPriorityFixed) {
    DriverCommand& commands = DriverCommand::GetInstance(); driver::WaveSoundChannelParameterCommand* command = commands.AllocateCommand<driver::WaveSoundChannelParameterCommand>();
    command->id = driver::CommandId_WaveSoundChannelParameter; command->player = &player; command->priority = channelPriority; command->isPriorityFixed = isPriorityFixed; commands.PushCommand(command);
}
// 0x11130f0 _ZN2nn3atk6detail9WaveSound22OnUpdatePlayerPriorityEv
void WaveSound::OnUpdatePlayerPriority() { const int p = GetPlayerPriority(); manager.UpdatePriority(this, p); }
// 0x11131e0 _ZN2nn3atk6detail9WaveSound25IsAttachedTemporaryHandleEv
bool WaveSound::IsAttachedTemporaryHandle() { return temporaryHandle != nullptr; }
// 0x11131f0 _ZN2nn3atk6detail9WaveSound21DetachTemporaryHandleEv
void WaveSound::DetachTemporaryHandle() {}
// 0x1113200 _ZNK2nn3atk6detail9WaveSound18GetRuntimeTypeInfoEv
inline const RuntimeTypeInfo* WaveSound::GetRuntimeTypeInfoStatic() { static const RuntimeTypeInfo info(BasicSound::GetRuntimeTypeInfoStatic()); return &info; }
const RuntimeTypeInfo* WaveSound::GetRuntimeTypeInfo() const { return GetRuntimeTypeInfoStatic(); }
// 0x1113300 _ZNK2nn3atk6detail9WaveSound10IsPreparedEv
bool WaveSound::IsPrepared() const { if (isPrepareCalled) return true; return isPlayerAvailable ? player.IsPrepared() : false; }
// 0x1113330 _ZN2nn3atk6detail9WaveSound9GetPlayerEv
driver::BasicSoundPlayer& WaveSound::GetPlayer() { return player; }
} } }
