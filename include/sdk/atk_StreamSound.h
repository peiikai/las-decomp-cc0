// nn::atk::detail::StreamSound: a stream sound as the program sees it, and its driver commands. The names are guesses, after older sound libraries.
#pragma once
#include "sdk/atk_StreamSoundPlayer.h"
#include "sdk/atk_WaveSound.h"
namespace nn { namespace atk {
class StreamSoundHandle;
namespace detail {
namespace driver {
enum StreamSoundCommandId { CommandId_StreamSoundSetup = 0x32, CommandId_StreamSoundPrepare = 0x33, CommandId_StreamSoundPreparePrefetch = 0x34, CommandId_StreamSoundLoadHeader = 0x35, CommandId_StreamSoundLoadData = 0x36, CommandId_StreamSoundForceFinish = 0x37, CommandId_StreamSoundTrackVolume = 0x38 };
struct StreamSoundSetupCommand : StreamSoundPlayerCommand { StreamSoundPlayer::SetupArg arg; };   // 0xc8 bytes
struct StreamSoundPrepareCommand : StreamSoundPlayerCommand { StreamSoundPlayer::PrepareArg arg; };   // 0x300 bytes
struct StreamSoundPreparePrefetchCommand : StreamSoundPlayerCommand { StreamSoundPlayer::PreparePrefetchArg arg; };   // 0x2f8 bytes
struct StreamSoundTrackCommand : StreamSoundPlayerCommand { u32 trackFlags; float value; s64 reserved; };   // 0x30 bytes
}
class StreamSound;
typedef SoundInstanceManager<StreamSound> StreamSoundInstanceManager;
class StreamSound : public BasicSound {                                    // table 0x1c53ba0
public:
    enum { WarningKind = 1 };
    static const RuntimeTypeInfo* GetRuntimeTypeInfoStatic();
    explicit StreamSound(StreamSoundInstanceManager& manager);             // 0x10fb8a0
    virtual const RuntimeTypeInfo* GetRuntimeTypeInfo() const; virtual ~StreamSound() {} virtual bool Initialize(void* receiver); virtual void Finalize(); virtual bool IsPrepared() const;   // 0x10fc550, 0x10fc5c0, 0x10fb940, 0x10fba10, 0x10fc520
    virtual bool IsAttachedTemporaryHandle(); virtual void DetachTemporaryHandle(); virtual driver::BasicSoundPlayer& GetPlayer(); virtual void OnUpdatePlayerPriority(); virtual void UpdateMoveValue(); virtual void OnUpdateParam();   // 0x10fc4c0, 0x10fc4d0, 0x10fc650, 0x10fc3d0, 0x10fbf50, 0x10fc060
    void Setup(const driver::StreamSoundPlayer::SetupArg& arg); void Prepare(const driver::StreamSoundPlayer::PrepareBaseArg& arg); void PreparePrefetch(const void* file, const driver::StreamSoundPlayer::PrepareBaseArg& arg);   // 0x10fbab0, 0x10fbe50, 0x10fbed0
    void SetTrackVolume(u32 trackFlags, float volume, int frames); bool ReadStreamDataInfo(StreamDataInfo* info) const; s64 GetPlaySamplePosition(bool isOriginal) const;   // 0x10fc130, 0x10fc4e0, 0x10fc500
    util::IntrusiveListNode link; StreamSoundHandle* temporaryHandle; StreamSoundInstanceManager& manager; MoveValue<float, int> trackVolumes[StreamTrackCount]; u16 trackFlags; bool isInitialized; u32 channelFlags[2]; void* cacheBuffer; size_t cacheSize; driver::StreamSoundPlayer player;   // 0x210, 0x220, 0x228, 0x230, 0x2b0, 0x2b2, 0x2b4, 0x2c0, 0x2c8, 0x300
};
} } }
