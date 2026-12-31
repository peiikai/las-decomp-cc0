// nn::atk::detail::driver: the commands of BasicSound to the player in the sound thread. The names are guesses after older sound libraries.
#pragma once
#include "sdk/atk_BasicSound.h"
#include "sdk/atk_MultiVoice.h"
namespace nn { namespace atk { namespace detail { namespace driver {
enum BasicSoundCommandId {
    CommandId_PlayerInitialize = 3, CommandId_PlayerPanMode = 4, CommandId_PlayerPanCurve = 5, CommandId_PlayerFinalize = 6, CommandId_PlayerStart = 7, CommandId_PlayerStop = 8, CommandId_PlayerPause = 9, CommandId_PlayerParam = 0xa,
    CommandId_PlayerBusSend = 0xb, CommandId_PlayerBusMixUsed = 0xc, CommandId_PlayerBusMix = 0xd, CommandId_PlayerBusMixFlag = 0xe, CommandId_PlayerBusVolume = 0xf, CommandId_PlayerBusVolumeUsed = 0x10, CommandId_PlayerBusVolumeFlag = 0x11, CommandId_PlayerHeapFree = 0x12
};
struct PlayerCommand : Command { BasicSoundPlayer* player; };              // 0x20 bytes
struct PlayerInitializeCommand : PlayerCommand { void* receiver; bool* availableFlag; };   // 0x30 bytes
struct PlayerPanCommand : PlayerCommand { u8 mode, curve; };               // 0x28 bytes
struct PlayerStartCommand : PlayerCommand { u64 p20; };                    // 0x28 bytes
struct PlayerFlagCommand : PlayerCommand { bool flag; };                   // 0x28 bytes: finalize, stop, pause, ...
struct PlayerParamCommand : PlayerCommand { float volume, pitch, lpfFrequency; int biquadType; float biquadValue; u32 outputLine; ChannelOutputParameter output; };   // 0x88 bytes
struct PlayerBusSendCommand : PlayerCommand { int bus; float value; };     // 0x28 bytes
struct PlayerBusVolumeCommand : PlayerCommand { float volume; };           // 0x28 bytes
struct BusMixVolumes { float volumes[2][24]; };
struct PlayerBusMixCommand : PlayerCommand { BusMixVolumes volumes; };     // 0xe0 bytes
struct PlayerBusFlagCommand : PlayerCommand { int bus; bool flag; };       // 0x28 bytes
struct PlayerBusVolumeFlagCommand : PlayerCommand { int bus; u8 flag; };   // 0x28 bytes
} } } }
