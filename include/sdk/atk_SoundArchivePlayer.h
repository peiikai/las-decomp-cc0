// nn::atk::SoundArchivePlayer: plays the sounds of a sound archive, and the runtimes it owns. The names follow older sound libraries of the same family, most members are guesses.
#pragma once
#include "sdk/atk_SoundArchiveManager.h"
#include "sdk/atk_SoundActor.h"
#include "sdk/atk_WaveSound.h"
#include "sdk/atk_SequenceSound.h"
#include "sdk/atk_StreamSound.h"
namespace nn { namespace atk {
struct SoundStartable::StartInfo {                                         // 0x168 bytes
    enum EnableFlagBit { EnableFlagBit_StartOffset = 1 << 0, EnableFlagBit_PlayerId = 1 << 1, EnableFlagBit_PlayerPriority = 1 << 2, EnableFlagBit_ActorPlayerId = 1 << 3, EnableFlagBit_SequenceSoundInfo = 1 << 4, EnableFlagBit_StreamSoundInfo = 1 << 5, EnableFlagBit_WaveSoundInfo = 1 << 6,
        EnableFlagBit_SoundStopCallback = 1 << 9, EnableFlagBit_StreamSoundMetaInfo = 1 << 10, EnableFlagBit_StreamSoundMetaInfo2 = 1 << 11, EnableFlagBit_DelayTime = 1 << 12, EnableFlagBit_DelayCount = 1 << 13, EnableFlagBit_UpdateType = 1 << 14, EnableFlagBit_SubMixIndex = 1 << 15,
        EnableFlagBit_OutputReceiver = 1 << 16, EnableFlagBit_LoopInfo = 1 << 17, EnableFlagBit_IsStereo = 1 << 18 };
    u32 enableFlag; int startOffsetType, startOffset; u32 playerId; int playerPriority, actorPlayerId;   // 0 .. 0x14
    struct SequenceSoundInfo { const void* sequenceFile; const char* label; u32 bankIds[4]; } sequenceSoundInfo; struct StreamSoundInfo { const char* filePath; const void* externalData; size_t externalDataSize; detail::driver::StreamRegionCallback regionCallback; void* regionCallbackArgument; const void* prefetchFile; u64 p30; detail::driver::StreamBufferPool* bufferPool; } streamSoundInfo; struct StreamSoundMetaInfo { SoundArchive::StreamSoundInfo info; } streamSoundMetaInfo; struct StreamSoundMetaInfo2 { SoundArchive::StreamSoundInfo2 info; } streamSoundMetaInfo2;   // 0x18, 0x38, 0x78, 0x108
    struct WaveSoundInfo { u64 data[3]; } waveSoundInfo; struct LoopInfo { u32 enableFlag; bool isLoop; u64 p8; } loopInfo; void (*soundStopCallback)(); int delayTime, delayCount, updateType, subMixIndex; OutputReceiver* outputReceiver; bool isFlag;   // 0x118, 0x130, 0x140, 0x148 .. 0x160
};
namespace detail {
struct StartInfoReader {                                                   // 0x68 bytes: what a sound starts with, the info of the archive with the program's own values over it
    explicit StartInfoReader(const SoundArchive::SoundInfo& info); void Read(const SoundStartable::StartInfo* info);   // 0x10eff20, 0x10eff60
    int startOffsetType, startOffset, delayTime, delayCount, updateType, playerPriority; u32 playerId; int actorPlayerId;   // 0 .. 0x1c
    const SoundStartable::StartInfo::SequenceSoundInfo* sequenceSoundInfo; const SoundStartable::StartInfo::StreamSoundInfo* streamSoundInfo; const SoundStartable::StartInfo::StreamSoundMetaInfo* streamSoundMetaInfo;   // 0x20, 0x28, 0x30
    const SoundStartable::StartInfo::StreamSoundMetaInfo2* streamSoundMetaInfo2; const SoundStartable::StartInfo::WaveSoundInfo* waveSoundInfo; const SoundStartable::StartInfo::LoopInfo* loopInfo; int subMixIndex; OutputReceiver* outputReceiver; bool isFlag;   // 0x38, 0x40, 0x48, 0x50, 0x58, 0x60
};
class SequenceSound; class AdvancedWaveSound; class SoundArchivePlayerHook;
class SoundArchivePlayerHook {                                             // a tool answers in place of the archive
public:
    SoundArchivePlayerHook() : isEnabled(false) {} virtual ~SoundArchivePlayerHook() {} bool IsEnabled() const { return isEnabled; } void SetEnabled(bool value) { isEnabled = value; }
    bool IsTargetSound(const char* label) { return isEnabled ? IsTargetSoundImpl(label) : false; } void Lock() { if (isEnabled) { LockImpl(); } } void Unlock() { if (isEnabled) { UnlockImpl(); } } const void* GetReplacement(const char* label, const char* a, const char* b, int index) { return isEnabled ? GetReplacementImpl(label, a, b, index) : nullptr; } bool HasReplacement(const char* label, const char* a, const char* b) { return isEnabled ? GetReplacementImpl(label, a, b, 0) != nullptr : false; }
protected:
    virtual bool IsTargetSoundImpl(const char* label) = 0; virtual void LockImpl() = 0; virtual void UnlockImpl() = 0; virtual void Unknown28() = 0; virtual const void* GetReplacementImpl(const char* label, const char* a, const char* b, int c) = 0;   // 0x10 .. 0x30
    bool isEnabled;                                                        // 8
};
class SequenceSoundRuntime {                                               // 0xe8 bytes
public:
    SequenceSoundRuntime(); ~SequenceSoundRuntime(); bool Initialize(int soundCount, void** buffer, const void* end); void CreateLoaders(char* next, size_t loaderSize); bool SetupTrack(int trackCount, void** buffer, const void* end); void SetupUserParam(void** buffer, size_t size); void Finalize(); void Update();   // 0x10f71a0, 0x10f7230, 0x10f7240, 0x10f7780, 0x10f7800, 0x10f75e0, 0x10f78d0
    static size_t GetRequiredMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, int alignment); static size_t GetRequiredTrackMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, int alignment);   // 0x10f7830, 0x10f78b0
    SequenceSound* AllocSound(u32 id, int priority, int ambientPriority, const BasicSound::AmbientInfo* ambientInfo, OutputReceiver* receiver);   // 0x10f7f80
    SoundStartable::StartResult SetupSound(const SoundArchiveSnapshot& archives, u32 id, SequenceSound* sound, const SoundArchive::SoundInfo* info, const StartInfoReader& reader);   // 0x10f7fe0
    void SetUserProcedure(SequenceUserProcedure procedure, void* argument) { userProcedure = procedure; userProcedureArgument = argument; }
    struct LoadData {                                                      // 0xa8 bytes (name ours): the files of a sound that starts
        LoadData() { sequenceFile = nullptr; isPlayerHeapUsed = false; isLoadNeeded = false; for (int i = 0; i < 4; i++) { isWaveArchiveIndividual[i] = false; } }
        const void* sequenceFile; u32 startOffset, allocateTrackFlags; LoadItem sequence, banks[4], waveArchives[4]; bool isWaveArchiveIndividual[4], isPlayerHeapUsed, isLoadNeeded;   // 0, 8, 0xc, 0x10, 0x20, 0x60, 0xa0, 0xa4, 0xa5
    };
    class NoteOnCallback : public driver::NoteOnCallback { public: explicit NoteOnCallback(const SequenceSoundRuntime* p) : runtime(p) {} virtual ~NoteOnCallback() {} virtual driver::Channel* NoteOn(driver::SequenceSoundPlayer* player, u8 bankIndex, const driver::NoteOnInfo& info); const SequenceSoundRuntime* runtime; };   // table 0x1c539d8, 0x10f8c60
private:
    SoundStartable::StartResult SetupSequence(LoadData* data, SequenceSound* sound, const SoundArchive* archive, const SoundDataManager* manager, const SoundArchive::SoundInfo* info, const SoundStartable::StartInfo::SequenceSoundInfo* startInfo);   // 0x10f8280
    SoundStartable::StartResult SetupBanks(LoadData* data, SequenceSound* sound, const SoundArchive::SequenceSoundInfo* info, const SoundArchiveSnapshot* archives, const SoundStartable::StartInfo::SequenceSoundInfo* startInfo);   // 0x10f83e0
    void ReplaceBanks(LoadData* data, SequenceSound* sound, const SoundArchive* archive);   // 0x10f8cf0
public:
    SequenceSoundInstanceManager sounds; driver::SequenceSoundLoaderManager loaders; driver::SequenceTrackAllocator* trackAllocator; driver::MmlSequenceTrackAllocator mmlTrackAllocator; driver::MmlParser mmlParser; NoteOnCallback noteOnCallback;   // 0, 0x38, 0x80, 0x88, 0xb0, 0xb8
    SequenceUserProcedure userProcedure; void* userProcedureArgument; const SoundArchiveManager* archiveManager; SoundArchivePlayerHook* hook;   // 0xc8, 0xd0, 0xd8, 0xe0
};
class AdvancedWaveSoundRuntime {                                           // 0x38 bytes
public:
    AdvancedWaveSoundRuntime(); ~AdvancedWaveSoundRuntime(); bool Initialize(int soundCount, void** buffer, const void* end); void SetupUserParam(void** buffer, size_t size); void Finalize(); void Update();   // 0x10e7660, 0x10e7680, 0x10e7690, 0x10e79f0, 0x10e78a0, 0x10e7a20
    static size_t GetRequiredMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, size_t alignment);   // 0x10e7990
    AdvancedWaveSound* AllocSound(u32 id, int priority, int ambientPriority, const BasicSound::AmbientInfo* ambientInfo, OutputReceiver* receiver);   // 0x10e80d0
    SoundStartable::StartResult SetupSound(const SoundArchive* archive, const SoundDataManager* manager, u32 id, AdvancedWaveSound* sound, const SoundArchive::SoundInfo* info, const StartInfoReader& reader);   // 0x10e8130
    SoundInstanceManager<AdvancedWaveSound> sounds;
};
class StreamSoundRuntime {                                                 // 0xb8 bytes
public:
    StreamSoundRuntime(); ~StreamSoundRuntime(); bool Initialize(int soundCount, void** buffer, const void* end, void* poolBuffer, size_t poolSize); void CreateLoaders(char* p, size_t loaderSize); void SetupUserParam(void** buffer, size_t size); void Finalize(); void Update();   // 0x11051e0, 0x1105230, 0x1105240, 0x11059b0, 0x1105730, 0x11059e0
    static size_t GetRequiredPoolSize(int soundCount); static size_t GetRequiredMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, int alignment);   // 0x11053d0, 0x11058f0
    bool SetupStreamBuffer(const SoundArchive* archive, void* buffer, size_t size); bool SetupCacheBuffer(const SoundArchive* archive, void* buffer, size_t size);   // 0x11055a0, 0x11056b0
    StreamSound* AllocSound(u32 id, int priority, int ambientPriority, const BasicSound::AmbientInfo* ambientInfo, OutputReceiver* receiver);   // 0x1106090
    SoundStartable::StartResult SetupSound(const SoundArchive* archive, const SoundDataManager* manager, u32 id, StreamSound* sound, const SoundArchive::SoundInfo* info, const StartInfoReader& reader);   // 0x11060f0
    size_t GetRequiredStreamBufferSize(const SoundArchive* archive) const; static size_t GetRequiredCacheSize(const SoundArchive* archive, size_t size);   // 0x1105660, 0x1105970
    StreamSoundInstanceManager sounds; driver::StreamSoundLoaderManager loaders; driver::StreamBufferPool pool; SoundArchivePlayerHook* hook; int streamBufferTimes;   // 0, 0x38, 0x80, 0xa8, 0xb0
};
extern const char WaveSoundDataTypeName[], WaveSoundFileTypeName[], SequenceSoundDataTypeName[], SequenceSoundFileTypeName[], SequenceSoundBankTypeName[], SequenceSoundWaveArchiveTypeName[];   // names are ours
struct MemoryPool { u64 data; };                                           // memory that the sound hardware can read
}
class SoundSystem {                                                        // its functions are in atk_SoundSystem.cpp
public:
    struct SoundSystemParam;                                               // atk_SoundSystem.h
    struct Buffers { void* workBuffer; size_t workBufferSize; void* voiceBuffer; size_t voiceBufferSize; void* sinkBuffer; size_t sinkBufferSize; };   // name is ours
    static size_t GetRequiredMemSize(const SoundSystemParam& param); static bool Initialize(const SoundSystemParam& param, void* buffer, size_t size); static void Finalize();   // 0x10e6630, 0x10e6fb0, 0x10e71c0
    static void SetupHardwareManagerParam(detail::driver::HardwareManager::Parameter* p, const SoundSystemParam& param); static bool InitializeImpl(Result* result, const SoundSystemParam& param, const Buffers& buffers);   // 0x10e6840, 0x10e6920
    static void SetupCommandManagers(const SoundSystemParam& param, void* buffer); static void SplitBuffers(Buffers* out, const SoundSystemParam& param, const Buffers& in);   // 0x10e6ec0, 0x10e7030
    static bool s_IsInitialized, s_IsCommandInitialized; static int s_VoiceCount; static size_t s_CommandBufferSize, s_TaskCommandBufferSize; static void* s_PerformanceBuffer; static size_t s_PerformanceBufferSize;   // 0x1c94080 .. 0x1c940b0, places in the table of addresses
    static int s_SampleRate, s_EffectCount, s_SubMixCount, s_MixBufferCount; static bool s_IsProfilerEnabled, s_IsStereoSubMixUsed, s_IsDetailedProfilerEnabled, s_IsAdditionalSubMixUsed, s_IsEffectEnabled, s_IsRecordingEnabled, s_IsBufferSinkEnabled, s_IsSubMixUsedParam, s_IsSubMixUsed, s_IsStereo, s_IsBusVolumeUsed, s_IsSoundThreadCreated;   // .. 0x130
    static bool s_IsVoiceDropEnabled, s_IsLowPassTableUnused, s_IsManualExecution, s_IsUserMuteEnabled, s_IsUserSubMixUsed, s_IsRendererErrorChecked, s_IsBusMixUsed; static int s_BusCount; static void* s_SoundThreadStack; static size_t s_SoundThreadStackSize; static void* s_TaskThreadStack; static size_t s_TaskThreadStackSize;   // .. 0x190
    static int s_TaskThreadPriorityKind; static bool s_IsTaskThreadCreated; static int s_CommandQueueCount, s_TaskCommandQueueCount; static detail::MemoryPool s_MemoryPool; static bool s_IsVoiceMemoryInWorkBuffer, s_IsSuspended;   // .. 0x1c8
    static bool IsInitialized(); static void AttachMemoryPool(detail::MemoryPool* pool, void* buffer, size_t size); static void DetachMemoryPool(detail::MemoryPool* pool);   // 0x10e7340, 0x10e7350, 0x10e7390
};
class SoundArchivePlayer : public SoundStartable {                         // table 0x1c52f00, 0x308 bytes
public:
    struct InitializeParam {                                               // 0x68 bytes
        const SoundArchive* archive; const SoundDataManager* dataManager; void* setupBuffer; size_t setupBufferSize; void* streamBuffer; size_t streamBufferSize; void* streamCacheBuffer; size_t streamCacheSize;   // 0 .. 0x38
        bool isPoolInSetupBuffer; void* poolBuffer; size_t poolSize; size_t userParamSizePerSound; int addonArchiveCount;   // 0x40, 0x48, 0x50, 0x58, 0x60
    };
    SoundArchivePlayer(); virtual ~SoundArchivePlayer();                   // 0x10e3130, 0x10e31b0
    bool Initialize(const InitializeParam& param); void Finalize(); static size_t GetRequiredMemorySize(const SoundArchive* archive); static size_t GetRequiredMemorySize(const SoundArchive* archive, size_t userParamSizePerSound, int addonArchiveCount); void Update();   // 0x10e3270, 0x10e33b0, 0x10e34c0, 0x10e34d0, 0x10e3c20
    virtual StartResult SetupSound(SoundHandle* handle, u32 id, bool isHold, const char* archiveName, const StartInfo* info); virtual u32 GetItemId(const char* name); virtual u32 GetItemId(const char* name, const char* archiveName);   // 0x10e3d60, 0x10e4910, 0x10e4920
    const SoundArchive& GetSoundArchive() const; const SoundArchive& GetSoundArchive(const char* name) const;   // 0x10e3d40, 0x10e3d50
    SoundPlayer& GetSoundPlayer(u32 id) { const u32 index = id & 0xffffff; return *(players + index); }
    StartResult SetupSoundImpl(SoundHandle* handle, u32 id, const detail::BasicSound::AmbientInfo* ambientInfo, SoundActor* actor, bool isHold, const char* archiveName, const StartInfo* info);   // 0x10e3d90
private:
    bool SetupMemory(const SoundArchive* archive, void* buffer, size_t size, size_t userParamSizePerSound, int addonArchiveCount, void* poolBuffer, size_t poolSize); bool SetupSoundPlayer(const SoundArchive* archive, void** buffer, const void* end);   // 0x10e3680, 0x10e38c0
    StartResult CheckSinglePlay(const SoundArchive::SoundInfo& info, u32 id, SoundPlayer& soundPlayer);   // 0x10e4750
    static detail::PlayerHeap* CreatePlayerHeap(void** buffer, const void* end, size_t heapSize); bool SetupAddonArchives(int count, void** buffer, const void* end); bool SetupUserParam(void** buffer, const void* end, size_t size, const SoundArchive::SoundArchivePlayerInfo& info);
    detail::SoundArchiveManager archiveManager; u32 playerCount; SoundPlayer* players; detail::SequenceSoundRuntime sequenceSounds; detail::WaveSoundRuntime waveSounds; detail::AdvancedWaveSoundRuntime advancedWaveSounds; detail::StreamSoundRuntime streamSounds;   // 8, 0x40, 0x48, 0x50, 0x138, 0x1c0, 0x1f8
    size_t userParamSize; int addonArchiveCount; detail::AddonSoundArchiveContainer* addonArchives; const void* p2c8; detail::MemoryPool streamPool; bool isStreamPoolAttached; detail::MemoryPool heapPool; bool isHeapPoolAttached;   // 0x2b0, 0x2b8, 0x2c0, 0x2c8, 0x2d0, 0x2d8, 0x2e0, 0x2e8
    detail::SoundArchivePlayerHook* hook; bool isWarningLogEnabled, isInitialized, isAdvancedWaveSoundEnabled; OutputReceiver* defaultOutputReceiver;   // 0x2f0, 0x2f8, 0x2f9, 0x2fa, 0x300
};
} }
