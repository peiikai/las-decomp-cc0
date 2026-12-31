// nn::atk::detail::driver: the rest of the commands to the sound thread, those that no sound class sends in this game or that have no header of their own. The names are guesses.
#pragma once
#include "sdk/atk_AdvancedWaveSound.h"
#include "sdk/atk_BasicSoundCommand.h"
#include "sdk/atk_SequenceSound.h"
#include "sdk/atk_StreamSound.h"
#include "sdk/atk_WaveSound.h"
namespace nn { namespace atk { namespace detail { namespace driver {
enum DriverCommandIdRest {
    CommandId_Notify = 2, CommandId_SequenceSoundTempoRatio = 0x17, CommandId_SequenceSoundChannelPriority = 0x18, CommandId_SequenceSoundLocalVariable = 0x19, CommandId_SequenceSoundGlobalVariable = 0x1a, CommandId_SequenceSoundTrackVariable = 0x1b,
    CommandId_SequenceSoundTrackMute = 0x1c, CommandId_SequenceSoundTrackSilence = 0x1d, CommandId_SequenceSoundTrackVolume = 0x1e, CommandId_SequenceSoundTrackPitchValue = 0x1f, CommandId_SequenceSoundTrackLpf = 0x20, CommandId_SequenceSoundTrackBiquad = 0x21,
    CommandId_SequenceSoundTrackBank = 0x22, CommandId_SequenceSoundTrackTranspose = 0x23, CommandId_SequenceSoundTrackVelocityRange = 0x24, CommandId_SequenceSoundTrackOutputLine = 0x25, CommandId_SequenceSoundTrackOutputLineReset = 0x26, CommandId_SequenceSoundTrackOutputVolume = 0x27,
    CommandId_SequenceSoundTrackChannelMix = 0x28, CommandId_SequenceSoundTrackPan = 0x29, CommandId_SequenceSoundTrackSurroundPan = 0x2a, CommandId_SequenceSoundTrackMainSend = 0x2b, CommandId_SequenceSoundTrackFxSend = 0x2c,
    CommandId_WaveSoundChannelPriority = 0x2f, CommandId_StreamSoundTrackInitialVolume = 0x39, CommandId_StreamSoundTrackOutputLine = 0x3a, CommandId_StreamSoundTrackOutputLineReset = 0x3b, CommandId_StreamSoundTrackOutputVolume = 0x3c, CommandId_StreamSoundTrackChannelMix = 0x3d,
    CommandId_StreamSoundTrackPan = 0x3e, CommandId_StreamSoundTrackSurroundPan = 0x3f, CommandId_StreamSoundTrackMainSend = 0x40, CommandId_StreamSoundTrackFxSend = 0x41, CommandId_InvalidateData = 0x42, CommandId_EffectAuxAppend = 0x46, CommandId_EffectRemove = 0x47, CommandId_EffectAuxRemove = 0x48,
    CommandId_BusVolume = 0x4c, CommandId_VoiceState = 0x4e, CommandId_VoiceSetup = 0x4f, CommandId_VoiceAdpcm = 0x50
};
struct NotifyCommand : Command { bool* flag; };
struct SequenceSoundTempoCommand : Command { SequenceSoundPlayer* player; float ratio; };
struct SequenceSoundPriorityCommand : Command { SequenceSoundPlayer* player; u8 priority; };
struct SequenceSoundVariableCommand : Command { SequenceSoundPlayer* player; int trackNo, index, value; };
struct SequenceSoundTrackMuteCommand : Command { SequenceSoundPlayer* player; u32 trackFlags; SequenceMute mute; };
struct SequenceSoundTrackSilenceCommand : Command { SequenceSoundPlayer* player; u32 trackFlags; bool isSilent; int fadeTime; };
struct SequenceSoundTrackBiquadCommand : Command { SequenceSoundPlayer* player; u32 trackFlags; int type; float value; };
struct SequenceSoundTrackBankCommand : Command { SequenceSoundPlayer* player; u32 trackFlags; int index; };
struct SequenceSoundTrackByteCommand : Command { SequenceSoundPlayer* player; u32 trackFlags; u8 value; };
struct SequenceSoundTrackOutputLineCommand : Command { SequenceSoundPlayer* player; u32 trackFlags, outputLine; };
struct SequenceSoundTrackMixCommand : Command { SequenceSoundPlayer* player; int p20; u32 trackFlags, channel; MixParameter mix; };
struct SequenceSoundTrackFxSendCommand : Command { SequenceSoundPlayer* player; u32 trackFlags; float value; int bus; };
struct StreamSoundTrackInitialVolumeCommand : StreamSoundPlayerCommand { u32 trackFlags, volume; };
struct StreamSoundTrackOutputLineCommand : StreamSoundPlayerCommand { u32 trackFlags; float p24; u32 outputLine; };
struct StreamSoundTrackMixCommand : StreamSoundPlayerCommand { u32 trackFlags, channel; MixParameter mix; };
struct StreamSoundTrackFxSendCommand : StreamSoundPlayerCommand { u32 trackFlags; float value; int bus; };
struct InvalidateDataCommand : Command { const void* address; size_t size; };
struct EffectAuxCommand : Command { int bus; EffectAux* effect; void* buffer; size_t size; OutputMixer* mixer; };
struct BusVolumeCommand : Command { int bus, subMix; float volume; int time; };
struct VoiceStateCommand : Command { MultiVoice* voice; int state; };
struct VoiceSetupCommand : Command { MultiVoice* voice; SampleFormat format; int sampleRate; u32 interpolation; };
struct VoiceAdpcmCommand : Command { MultiVoice* voice; int channel; const AdpcmParameter* parameter; };
} } } }
