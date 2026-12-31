// nn::atk::SoundSystem: start and end of the sound library. Class and parameter names follow the public library where the use shows them, others are ours.
#pragma once
#include "sdk/atk_Command.h"
#include "sdk/atk_Task.h"
#include "sdk/atk_MultiVoice.h"
#include "sdk/atk_WaveSoundPlayer.h"
#include "sdk/atk_SoundArchivePlayer.h"
#include "sdk/atk_SequenceSoundPlayer.h"
namespace nn { namespace atk {
namespace detail { namespace driver { void InitializeDecoder(); } }   // 0x1109a20, guess
typedef SoundSystem::SoundSystemParam SoundSystemParam;
struct SoundSystem::SoundSystemParam {                                                  // 0x98 bytes
    SoundSystemParam();                                                    // 0x10e65a0
    int soundThreadPriority; size_t soundThreadStackSize, soundThreadCommandBufferSize; int soundThreadCommandQueueCount; UNKNOWN(1c, 0x28);   // 0, 8, 0x10, 0x18
    int taskThreadPriority; size_t taskThreadStackSize, taskThreadCommandBufferSize; int taskThreadCommandQueueCount, taskThreadPriorityKind; UNKNOWN(48, 0x50);   // 0x28, 0x30, 0x38, 0x40, 0x44
    int rendererSampleRate, effectCount, voiceCount, p5c;                   // 0x50
    bool isProfilerEnabled, isDetailedProfilerEnabled, isRecordingEnabled, isBufferSinkEnabled; int recordingSampleCount, soundThreadCore, taskThreadCore;   // 0x60, 0x64, 0x68, 0x6c
    bool isStereoSubMixUsed, isAdditionalSubMixUsed, isTaskThreadCreated, isSoundThreadCreated, isVoiceMemoryInWorkBuffer, isBufferSinkInWorkBuffer, isEffectEnabled, isSubMixUsed;   // 0x70, 0x73, 0x74, 0x75, 0x76
    bool isStereo, isVoiceDropEnabled, isDownMixEnabled, isLowPassTableUnused, isUserMuteEnabled, isEffectMuteUpdated, isFrontBypass, isManualExecution, isUserSubMixUsed;   // 0x78..0x80
    int subMixCount, subMixBusCount, mixBufferCount, busCount; bool isRendererErrorChecked, isBusMixUsed, isBusVolumeUsed;   // 0x84, 0x88, 0x8c, 0x90, 0x94
    int GetBusCount() const { const int count = busCount > 1 ? busCount : 1; return count < 24 ? count : 24; }
    int GetMixBufferCount() const { return mixBufferCount != -1 ? mixBufferCount : subMixBusCount; }
};
} }
