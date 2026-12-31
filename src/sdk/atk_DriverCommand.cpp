// nn::atk::detail::DriverCommand: what the sound thread does for each command of the program. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_DriverCommand.h"
namespace nn { namespace atk {
namespace detail {
using namespace driver;
// 0x1107290 _ZN2nn3atk6detail13DriverCommand18ProcessCommandListEPNS1_7CommandE
void DriverCommand::ProcessCommandList(Command* list) {
    for (Command* command = list; command != nullptr; command = command->next) {
        switch (command->id) {
        case CommandId_Notify: { const NotifyCommand* const c = static_cast<const NotifyCommand*>(command); *c->flag = true; break; }
        case CommandId_PlayerInitialize: { const PlayerInitializeCommand* const c = static_cast<const PlayerInitializeCommand*>(command); c->player->Initialize(c->receiver); *c->availableFlag = true; break; }
        case CommandId_PlayerPanMode: { const PlayerPanCommand* const c = static_cast<const PlayerPanCommand*>(command); c->player->SetPanMode(c->mode); break; }
        case CommandId_PlayerPanCurve: { const PlayerPanCommand* const c = static_cast<const PlayerPanCommand*>(command); c->player->SetPanCurve(c->curve); break; }
        case CommandId_PlayerFinalize: { const PlayerCommand* const c = static_cast<const PlayerCommand*>(command); c->player->Finalize(); break; }
        case CommandId_PlayerStart: { const PlayerCommand* const c = static_cast<const PlayerCommand*>(command); c->player->Start(); break; }
        case CommandId_PlayerStop: { const PlayerFlagCommand* const c = static_cast<const PlayerFlagCommand*>(command); if (c->flag) { c->player->SetVolume(0.0f); } c->player->Stop(); break; }
        case CommandId_PlayerPause: { const PlayerFlagCommand* const c = static_cast<const PlayerFlagCommand*>(command); c->player->Pause(c->flag); break; }
        case CommandId_PlayerParam: { const PlayerParamCommand* const c = static_cast<const PlayerParamCommand*>(command); c->player->SetVolume(c->volume); c->player->SetPitch(c->pitch); c->player->SetLpfFrequency(c->lpfFrequency); c->player->SetBiquadFilter(c->biquadType, c->biquadValue); c->player->SetOutputLine(c->outputLine); c->player->SetOutputParameter(c->output); break; }
        case CommandId_PlayerBusSend: { const PlayerBusSendCommand* const c = static_cast<const PlayerBusSendCommand*>(command); c->player->SetBusSend(c->bus, c->value); break; }
        case CommandId_PlayerBusMixUsed: { const PlayerFlagCommand* const c = static_cast<const PlayerFlagCommand*>(command); c->player->SetBusMixEnabled(c->flag); break; }
        case CommandId_PlayerBusMix: { const PlayerBusMixCommand* const c = static_cast<const PlayerBusMixCommand*>(command); c->player->SetBusMix(&c->volumes); break; }
        case CommandId_PlayerBusMixFlag: { const PlayerBusFlagCommand* const c = static_cast<const PlayerBusFlagCommand*>(command); c->player->SetBusMixUsed(c->bus, c->flag); break; }
        case CommandId_PlayerBusVolume: { const PlayerBusVolumeCommand* const c = static_cast<const PlayerBusVolumeCommand*>(command); c->player->SetBusMasterVolume(c->volume); break; }
        case CommandId_PlayerBusVolumeUsed: { const PlayerFlagCommand* const c = static_cast<const PlayerFlagCommand*>(command); c->player->SetBusVolumeUsed(c->flag); break; }
        case CommandId_PlayerBusVolumeFlag: { const PlayerBusVolumeFlagCommand* const c = static_cast<const PlayerBusVolumeFlagCommand*>(command); c->player->SetBusMute(c->bus, c->flag); break; }
        case CommandId_PlayerHeapFree: { const PlayerCommand* const c = static_cast<const PlayerCommand*>(command); c->player->p3c = false; break; }
        case CommandId_SequenceSoundSetup: { const SequenceSoundSetupCommand* const c = static_cast<const SequenceSoundSetupCommand*>(command); c->player->Setup(c->arg); c->player->SetChannelPriority(c->channelPriority); c->player->SetReleasePriorityFix(c->isReleasePriorityFix); c->player->SetUserProcedure(c->userProcedure, c->userProcedureArgument); break; }
        case CommandId_SequenceSoundLoad: { const SequenceSoundLoadCommand* const c = static_cast<const SequenceSoundLoadCommand*>(command); c->player->Prepare(c->info, c->arg); break; }
        case CommandId_SequenceSoundPrepare: { const SequenceSoundPrepareCommand* const c = static_cast<const SequenceSoundPrepareCommand*>(command); c->player->Prepare(c->arg); break; }
        case CommandId_SequenceSoundSkip: { const SequenceSoundSkipCommand* const c = static_cast<const SequenceSoundSkipCommand*>(command); c->player->Skip(c->offsetType, c->offset); break; }
        case CommandId_SequenceSoundTempoRatio: { const SequenceSoundTempoCommand* const c = static_cast<const SequenceSoundTempoCommand*>(command); c->player->SetTempoRatio(c->ratio); break; }
        case CommandId_SequenceSoundChannelPriority: { const SequenceSoundPriorityCommand* const c = static_cast<const SequenceSoundPriorityCommand*>(command); c->player->SetChannelPriority(c->priority); break; }
        case CommandId_SequenceSoundLocalVariable: { const SequenceSoundVariableCommand* const c = static_cast<const SequenceSoundVariableCommand*>(command); c->player->SetLocalVariable(c->index, c->value); break; }
        case CommandId_SequenceSoundGlobalVariable: { const SequenceSoundVariableCommand* const c = static_cast<const SequenceSoundVariableCommand*>(command); SequenceSoundPlayer::SetGlobalVariable(c->index, c->value); break; }
        case CommandId_SequenceSoundTrackVariable: { const SequenceSoundVariableCommand* const c = static_cast<const SequenceSoundVariableCommand*>(command); SequenceTrack* const track = c->player->GetPlayerTrack(c->trackNo); if (track != nullptr) { track->SetVariable(c->index, c->value); } break; }
        case CommandId_SequenceSoundTrackMute: { const SequenceSoundTrackMuteCommand* const c = static_cast<const SequenceSoundTrackMuteCommand*>(command); c->player->SetTrackMute(c->trackFlags, c->mute); break; }
        case CommandId_SequenceSoundTrackSilence: { const SequenceSoundTrackSilenceCommand* const c = static_cast<const SequenceSoundTrackSilenceCommand*>(command); c->player->SetTrackSilence(c->trackFlags, c->isSilent, c->fadeTime); break; }
        case CommandId_SequenceSoundTrackVolume: { const SequenceSoundTrackCommand* const c = static_cast<const SequenceSoundTrackCommand*>(command); c->player->SetTrackVolume(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackPitchValue: { const SequenceSoundTrackCommand* const c = static_cast<const SequenceSoundTrackCommand*>(command); c->player->SetTrackPitch(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackLpf: { const SequenceSoundTrackCommand* const c = static_cast<const SequenceSoundTrackCommand*>(command); c->player->SetTrackLpfFrequency(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackBiquad: { const SequenceSoundTrackBiquadCommand* const c = static_cast<const SequenceSoundTrackBiquadCommand*>(command); c->player->SetTrackBiquadFilter(c->trackFlags, c->type, c->value); break; }
        case CommandId_SequenceSoundTrackBank: { const SequenceSoundTrackBankCommand* const c = static_cast<const SequenceSoundTrackBankCommand*>(command); c->player->SetTrackBankIndex(c->trackFlags, c->index); break; }
        case CommandId_SequenceSoundTrackTranspose: { const SequenceSoundTrackByteCommand* const c = static_cast<const SequenceSoundTrackByteCommand*>(command); c->player->SetTrackTranspose(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackVelocityRange: { const SequenceSoundTrackByteCommand* const c = static_cast<const SequenceSoundTrackByteCommand*>(command); c->player->SetTrackVelocityRange(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackOutputLine: { const SequenceSoundTrackOutputLineCommand* const c = static_cast<const SequenceSoundTrackOutputLineCommand*>(command); c->player->SetTrackOutputLine(c->trackFlags, c->outputLine); break; }
        case CommandId_SequenceSoundTrackOutputLineReset: { const SequenceSoundTrackOutputLineCommand* const c = static_cast<const SequenceSoundTrackOutputLineCommand*>(command); c->player->ResetTrackOutputLine(c->trackFlags); break; }
        case CommandId_SequenceSoundTrackOutputVolume: { const SequenceSoundTrackCommand* const c = static_cast<const SequenceSoundTrackCommand*>(command); c->player->SetTrackOutputVolume(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackChannelMix: { const SequenceSoundTrackMixCommand* const c = static_cast<const SequenceSoundTrackMixCommand*>(command); c->player->SetTrackChannelMix(c->trackFlags, c->channel, c->mix); break; }
        case CommandId_SequenceSoundTrackPan: { const SequenceSoundTrackCommand* const c = static_cast<const SequenceSoundTrackCommand*>(command); c->player->SetTrackPan(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackSurroundPan: { const SequenceSoundTrackCommand* const c = static_cast<const SequenceSoundTrackCommand*>(command); c->player->SetTrackSurroundPan(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackMainSend: { const SequenceSoundTrackCommand* const c = static_cast<const SequenceSoundTrackCommand*>(command); c->player->SetTrackMainSend(c->trackFlags, c->value); break; }
        case CommandId_SequenceSoundTrackFxSend: { const SequenceSoundTrackFxSendCommand* const c = static_cast<const SequenceSoundTrackFxSendCommand*>(command); c->player->SetTrackFxSend(c->trackFlags, c->bus, c->value); break; }
        case CommandId_WaveSoundPrepare: { const WaveSoundPrepareCommand* const c = static_cast<const WaveSoundPrepareCommand*>(command); c->player->Prepare(c->info, c->arg); break; }
        case CommandId_WaveSoundLoad: { const WaveSoundLoadCommand* const c = static_cast<const WaveSoundLoadCommand*>(command); c->player->Prepare(c->info, c->arg); break; }
        case CommandId_WaveSoundChannelPriority: { const WaveSoundChannelParameterCommand* const c = static_cast<const WaveSoundChannelParameterCommand*>(command); c->player->SetChannelPriority(c->priority); break; }
        case CommandId_WaveSoundChannelParameter: { const WaveSoundChannelParameterCommand* const c = static_cast<const WaveSoundChannelParameterCommand*>(command); c->player->SetChannelPriority(c->priority); c->player->SetReleasePriorityFixed(c->isPriorityFixed); break; }
        case CommandId_AdvancedWaveSoundPrepare: { const AdvancedWaveSoundPrepareCommand* const c = static_cast<const AdvancedWaveSoundPrepareCommand*>(command); c->player->Prepare(c->parameter); break; }
        case CommandId_StreamSoundSetup: { const StreamSoundSetupCommand* const c = static_cast<const StreamSoundSetupCommand*>(command); c->player->Setup(c->arg); break; }
        case CommandId_StreamSoundPrepare: { const StreamSoundPrepareCommand* const c = static_cast<const StreamSoundPrepareCommand*>(command); c->player->Prepare(c->arg); break; }
        case CommandId_StreamSoundPreparePrefetch: { const StreamSoundPreparePrefetchCommand* const c = static_cast<const StreamSoundPreparePrefetchCommand*>(command); c->player->PreparePrefetch(c->arg); break; }
        case CommandId_StreamSoundLoadHeader: { StreamSoundLoadHeaderCommand* const c = static_cast<StreamSoundLoadHeaderCommand*>(command); c->player->LoadHeader(c->isSuccess, c->parameters, c->assignNumber); break; }
        case CommandId_StreamSoundLoadData: { const StreamSoundLoadDataCommand* const c = static_cast<const StreamSoundLoadDataCommand*>(command); c->player->LoadStreamData(c->isSuccess, c->info, c->assignNumber); break; }
        case CommandId_StreamSoundForceFinish: { const StreamSoundPlayerCommand* const c = static_cast<const StreamSoundPlayerCommand*>(command); c->player->isFinished = true; break; }
        case CommandId_StreamSoundTrackVolume: { const StreamSoundTrackCommand* const c = static_cast<const StreamSoundTrackCommand*>(command); c->player->SetTrackVolume(c->trackFlags, c->value); break; }
        case CommandId_StreamSoundTrackInitialVolume: { const StreamSoundTrackInitialVolumeCommand* const c = static_cast<const StreamSoundTrackInitialVolumeCommand*>(command); c->player->SetTrackInitialVolume(c->trackFlags, c->volume); break; }
        case CommandId_StreamSoundTrackOutputLine: { const StreamSoundTrackOutputLineCommand* const c = static_cast<const StreamSoundTrackOutputLineCommand*>(command); c->player->SetTrackOutputLine(c->trackFlags, c->outputLine); break; }
        case CommandId_StreamSoundTrackOutputLineReset: { const StreamSoundTrackOutputLineCommand* const c = static_cast<const StreamSoundTrackOutputLineCommand*>(command); c->player->ResetTrackOutputLine(c->trackFlags); break; }
        case CommandId_StreamSoundTrackOutputVolume: { const StreamSoundTrackCommand* const c = static_cast<const StreamSoundTrackCommand*>(command); c->player->SetTrackOutputVolume(c->trackFlags, c->value); break; }
        case CommandId_StreamSoundTrackChannelMix: { const StreamSoundTrackMixCommand* const c = static_cast<const StreamSoundTrackMixCommand*>(command); c->player->SetTrackMix(c->trackFlags, c->channel, c->mix); break; }
        case CommandId_StreamSoundTrackPan: { const StreamSoundTrackCommand* const c = static_cast<const StreamSoundTrackCommand*>(command); c->player->SetTrackPan(c->trackFlags, c->value); break; }
        case CommandId_StreamSoundTrackSurroundPan: { const StreamSoundTrackCommand* const c = static_cast<const StreamSoundTrackCommand*>(command); c->player->SetTrackSurroundPan(c->trackFlags, c->value); break; }
        case CommandId_StreamSoundTrackMainSend: { const StreamSoundTrackCommand* const c = static_cast<const StreamSoundTrackCommand*>(command); c->player->SetTrackMainSend(c->trackFlags, c->value); break; }
        case CommandId_StreamSoundTrackFxSend: { const StreamSoundTrackFxSendCommand* const c = static_cast<const StreamSoundTrackFxSendCommand*>(command); c->player->SetTrackFxSend(c->trackFlags, c->bus, c->value); break; }
        case CommandId_InvalidateData: { const InvalidateDataCommand* const c = static_cast<const InvalidateDataCommand*>(command); DisposeCallbackManager::GetInstance().Dispose(c->address, c->size); break; }
        case DriverCommandId_RegisterDisposeCallback: { const DriverCommandDisposeCallback* const c = static_cast<const DriverCommandDisposeCallback*>(command); DisposeCallbackManager::GetInstance().Register(static_cast<DisposeCallback*>(c->callback)); break; }
        case DriverCommandId_UnregisterDisposeCallback: { const DriverCommandDisposeCallback* const c = static_cast<const DriverCommandDisposeCallback*>(command); DisposeCallbackManager::GetInstance().Unregister(static_cast<DisposeCallback*>(c->callback)); break; }
        case DriverCommandId_EffectAppend: { const DriverCommandEffect* const c = static_cast<const DriverCommandEffect*>(command); c->mixer->AddEffectImpl(c->effect, c->bus, c->buffer, c->size); break; }
        case CommandId_EffectAuxAppend: { const EffectAuxCommand* const c = static_cast<const EffectAuxCommand*>(command); c->mixer->AddEffectImpl(c->effect, c->bus, c->buffer, c->size); break; }
        case CommandId_EffectRemove: { const DriverCommandEffect* const c = static_cast<const DriverCommandEffect*>(command); c->mixer->RemoveEffectImpl(c->effect, c->bus); break; }
        case CommandId_EffectAuxRemove: { const EffectAuxCommand* const c = static_cast<const EffectAuxCommand*>(command); c->mixer->RemoveEffectImpl(c->effect, c->bus); break; }
        case DriverCommandId_EffectClear: { const DriverCommandEffect* const c = static_cast<const DriverCommandEffect*>(command); c->mixer->ClearEffectImpl(c->bus); break; }
        case DriverCommandId_SubMixUpdateDestination: { const DriverCommandSubMixUpdateDestination* const c = static_cast<const DriverCommandSubMixUpdateDestination*>(command); switch (c->mix->GetType()) { case OutputMixer::Type_SubMix: { SubMix* const mix = static_cast<SubMix*>(c->mix); mix->SetDestinationImpl(); mix->AddReferenceCount(-1); break; } default: NN_UNEXPECTED_DEFAULT; } break; }
        case DriverCommandId_SubMixUpdateMixVolume: { const DriverCommandSubMixUpdateMixVolume* const c = static_cast<const DriverCommandSubMixUpdateMixVolume*>(command); switch (c->mix->GetType()) { case OutputMixer::Type_SubMix: { SubMix* const mix = static_cast<SubMix*>(c->mix); mix->UpdateMixVolume(c->bus, c->channel, c->destinationBus, c->destinationChannel); mix->AddReferenceCount(-1); break; } default: NN_UNEXPECTED_DEFAULT; } break; }
        case CommandId_BusVolume: { const BusVolumeCommand* const c = static_cast<const BusVolumeCommand*>(command); HardwareManager::GetInstance().SetBusVolume(c->volume, c->bus, c->time, c->subMix); break; }
        case DriverCommandId_AllVoicesUpdate: { const DriverCommandVoiceFlag* const c = static_cast<const DriverCommandVoiceFlag*>(command); MultiVoiceTable::GetInstance().SetFlags(c->flags); break; }
        case CommandId_VoiceState: { const VoiceStateCommand* const c = static_cast<const VoiceStateCommand*>(command); switch (c->state) { case 0: c->voice->Start(); break; case 1: c->voice->Stop(); c->voice->Free(); break; case 2: c->voice->SetPause(true); break; case 3: c->voice->SetPause(false); break; default: break; } break; }
        case CommandId_VoiceSetup: { const VoiceSetupCommand* const c = static_cast<const VoiceSetupCommand*>(command); MultiVoice* const voice = c->voice; voice->SetSampleFormat(c->format); voice->SetSampleRate(c->sampleRate); voice->SetInterpolation(c->interpolation); break; }
        case CommandId_VoiceAdpcm: { const VoiceAdpcmCommand* const c = static_cast<const VoiceAdpcmCommand*>(command); c->voice->SetAdpcmParameter(c->channel, *c->parameter); break; }
        default: break;
        }
    }
}
// 0x1107d60 _ZN2nn3atk6detail13DriverCommand11GetInstanceEv
DriverCommand& DriverCommand::GetInstance() { static DriverCommand instance; return instance; }
// 0x1107de0 _ZN2nn3atk6detail13DriverCommand24GetInstanceForTaskThreadEv
DriverCommand& DriverCommand::GetInstanceForTaskThread() { static DriverCommand instance; return instance; }
// 0x1107e60 _ZNK2nn3atk6detail13DriverCommand21GetRequiredMemorySizeEmi
size_t DriverCommand::GetRequiredMemorySize(size_t commandBufferSize, int queueCount) const { return CommandManager::GetRequiredMemorySize(commandBufferSize, queueCount); }
// 0x1107e70 _ZN2nn3atk6detail13DriverCommand10InitializeEPvmmi
void DriverCommand::Initialize(void* buffer, size_t size, size_t commandBufferSize, int queueCount) { CommandManager::Initialize(buffer, size, commandBufferSize, queueCount, ProcessCommandList); requestFunction = RequestProcessCommand; }
// 0x1107eb0 _ZN2nn3atk6detail13DriverCommand21RequestProcessCommandEv
void DriverCommand::RequestProcessCommand() { SoundThread::GetInstance().ForceWakeup(); }
} } }
