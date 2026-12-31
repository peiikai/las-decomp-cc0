// nn::atk::detail::AdvancedWaveSound: a sound made of clips on up to four tracks ("BAWSD" file), and its player. The class names follow the public library, most member names are guesses.
#pragma once
#include "sdk/atk_SoundArchivePlayer.h"
#include "sdk/atk_WaveArchiveFile.h"
namespace nn { namespace atk { namespace detail {
struct AdvancedWaveSoundFile;
struct AdvancedWaveSoundInfo {                                             // 0x3d4 bytes
    enum { TrackCount = 4, ClipCount = 10 };
    struct Clip { u32 waveIndex; u32 position; int duration; u32 startOffset; float pitch; u8 volume, pan; };   // times in milliseconds
    struct Track { int clipCount; Clip clip[ClipCount]; };
    int trackCount; Track track[TrackCount];
};
class AdvancedWaveSoundFileReader { public: explicit AdvancedWaveSoundFileReader(const void* file); bool ReadWaveSoundInfo(AdvancedWaveSoundInfo* info) const; const AdvancedWaveSoundFile* body; };   // 0x10e9200, 0x10e92e0
namespace driver {
enum { CommandId_AdvancedWaveSoundPrepare = 0x31 };
class AdvancedWaveSoundPlayer : public BasicSoundPlayer, public SoundThread::PlayerCallback {   // tables 0x1c53158, 0x1c531c0; 0x778 bytes
public:
    struct PrepareParameter { u32 waveArchiveId; int updateType; const void* file; const void* waveArchive; };
    AdvancedWaveSoundPlayer(); virtual ~AdvancedWaveSoundPlayer(); virtual void Initialize(void* receiver); virtual void Finalize(); virtual void Start(); virtual void Stop(); virtual void Pause(bool isPaused);   // 0x10e8740, 0x10e87a0, 0x10e8910, 0x10e8960, 0x10e8a60, 0x10e8a70, 0x10e8ac0
    virtual void OnUpdateFrameSoundThread(u32 frames); virtual void OnUpdateFrameSoundThreadWithAudioFrequency(u32 frames); virtual void OnShutdownSoundThread();   // 0x10e9000, 0x10e9070, 0x10e90f0
    void Prepare(const PrepareParameter& parameter); bool IsPrepared() const { return isPrepared; }   // 0x10e8ad0
private:
    struct ClipState { bool isStarted; Channel* channel; }; struct TrackState { bool isFinished; ClipState clip[AdvancedWaveSoundInfo::ClipCount]; };
    void Finish() { isFinished = true; if (isRegistered) { SoundThread::GetInstance().UnregisterPlayerCallback(this); isRegistered = false; } if (isStarted) { isStarted = false; } }
    bool UpdateTracks(); bool StartClip(ClipState* state, const AdvancedWaveSoundInfo::Clip& clip);   // 0x10e8cb0, 0x10e8ee0
    u32 waveArchiveId; AdvancedWaveSoundInfo info; bool isTrackStarted; TrackState track[AdvancedWaveSoundInfo::TrackCount];   // 0xd8, 0xdc, 0x4b0, 0x4b8
    const void* file; const void* waveArchive; int updateType, time; bool isPrepared, isInitialized, isRegistered;   // 0x758, 0x760, 0x768, 0x76c (microseconds), 0x770
};
struct AdvancedWaveSoundPrepareCommand : Command { AdvancedWaveSoundPlayer* player; AdvancedWaveSoundPlayer::PrepareParameter parameter; };   // 0x38 bytes
}
class AdvancedWaveSound : public BasicSound {                              // table 0x1c530c8, 0x9b0 bytes
public:
    enum { WarningKind = 2 };
    static const RuntimeTypeInfo* GetRuntimeTypeInfoStatic(); explicit AdvancedWaveSound(SoundInstanceManager<AdvancedWaveSound>& manager);   // 0x10e83b0
    virtual ~AdvancedWaveSound() {} virtual bool Initialize(void* receiver); virtual void Finalize(); virtual bool IsPrepared() const;   // 0x10e86f0, 0x10e8400, 0x10e8490, 0x10e84d0, 0x10e8700
    virtual bool IsAttachedTemporaryHandle(); virtual void DetachTemporaryHandle(); virtual driver::BasicSoundPlayer& GetPlayer(); virtual void OnUpdatePlayerPriority();   // 0x10e86d0, 0x10e86e0, 0x10e8720, 0x10e85e0
    void Prepare(const driver::AdvancedWaveSoundPlayer::PrepareParameter& parameter);   // 0x10e8570
    util::IntrusiveListNode link; void* temporaryHandle; SoundInstanceManager<AdvancedWaveSound>& manager; driver::AdvancedWaveSoundPlayer player; bool isInitialized;   // 0x210, 0x220, 0x228, 0x230, 0x9a8
};
} } }
