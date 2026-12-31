// nn::atk::detail::SequenceSound (a sequence sound as the program sees it), its driver commands and its runtime. The names are guesses after older sound libraries.
#pragma once
#include "sdk/atk_SequenceSoundPlayer.h"
#include "sdk/atk_WaveSound.h"
namespace nn { namespace atk {
class SequenceSoundHandle;
namespace detail {
namespace driver {
enum SequenceSoundCommandId { CommandId_SequenceSoundSetup = 0x13, CommandId_SequenceSoundLoad = 0x14, CommandId_SequenceSoundPrepare = 0x15, CommandId_SequenceSoundSkip = 0x16, CommandId_SequenceSoundTrackPitch = 0x1e };
struct SequenceSoundSetupCommand : Command { SequenceSoundPlayer* player; SequenceSoundPlayer::SetupArg arg; u8 channelPriority; bool isReleasePriorityFix; SequenceUserProcedure userProcedure; void* userProcedureArgument; };   // 0x50 bytes
struct SequenceSoundLoadCommand : Command { SequenceSoundPlayer* player; SequenceSoundPlayer::StartInfo info; SequenceSoundLoadArg arg; };   // 0xa0 bytes
struct SequenceSoundPrepareCommand : Command { SequenceSoundPlayer* player; SequenceSoundPlayer::PrepareArg arg; };   // 0x80 bytes
struct SequenceSoundSkipCommand : Command { SequenceSoundPlayer* player; SequenceSoundPlayer::StartOffsetType offsetType; int offset; };   // 0x28 bytes
struct SequenceSoundTrackCommand : Command { SequenceSoundPlayer* player; u32 trackFlags; float value; s64 reserved; };   // 0x30 bytes
}
class SequenceSound;
typedef SoundInstanceManager<SequenceSound> SequenceSoundInstanceManager;
class SequenceSound : public BasicSound {                                  // table 0x1c536e8, 0x5a0 bytes
public:
    enum { WarningKind = 0 };
    static const RuntimeTypeInfo* GetRuntimeTypeInfoStatic();
    explicit SequenceSound(SequenceSoundInstanceManager& manager);         // 0x10f3490
    virtual const RuntimeTypeInfo* GetRuntimeTypeInfo() const; virtual ~SequenceSound() {} virtual bool Initialize(void* receiver); virtual void Finalize(); virtual bool IsPrepared() const;   // 0x10f39f0, 0x10f3a60, 0x10f34e0, 0x10f3530, 0x10f3af0
    virtual bool IsAttachedTemporaryHandle(); virtual void DetachTemporaryHandle(); virtual driver::BasicSoundPlayer& GetPlayer(); virtual void OnUpdatePlayerPriority();   // 0x10f3910, 0x10f3920, 0x10f3b20, 0x10f37b0
    void Setup(driver::SequenceTrackAllocator* trackAllocator, u32 trackFlags, driver::NoteOnCallback* callback, u8 channelPriority, bool isReleasePriorityFix, SequenceUserProcedure procedure, void* procedureArgument);   // 0x10f35d0
    void Prepare(const driver::SequenceSoundData& data, const driver::SequenceSoundPlayer::StartInfo& info); void Prepare(const driver::SequenceSoundLoader::LoadInfo& loadInfo, const driver::SequenceSoundPlayer::StartInfo& info); void SetTrackPitch(u32 trackFlags, float pitch);   // 0x10f3670, 0x10f3930, 0x10f38a0
    void Skip(driver::SequenceSoundPlayer::StartOffsetType type, int offset);
    util::IntrusiveListNode link; SequenceSoundHandle* temporaryHandle; SequenceSoundInstanceManager& manager; bool isInitialized, p231, isPrepareCalled; driver::SequenceSoundPlayer player;   // 0x210, 0x220, 0x228, 0x230, 0x238
};
} } }
