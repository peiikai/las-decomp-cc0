// nn::atk::detail::driver::SequenceSoundPlayer: plays a compiled sequence with up to 16 tracks, and the loader for its files. The names follow
// older sound libraries of the same family, most members are guesses.
#pragma once
#include "sdk/atk_SequenceTrack.h"
#include "sdk/atk_SequenceSoundFile.h"
#include "sdk/atk_WaveSoundPlayer.h"
namespace nn { namespace atk { namespace detail {
enum WaveArchiveResult { WaveArchiveResult_InvalidFile = -2, WaveArchiveResult_NotLoaded = -1, WaveArchiveResult_Success = 0, WaveArchiveResult_Empty = 1, WaveArchiveResult_PartlyLoaded = 2 };
struct LoadItem { LoadItem() : itemId(0xffffffff), address(nullptr) {} u32 itemId; const void* address; };   // 0x10 bytes
WaveArchiveResult ReadWaveArchiveFromBank(LoadItem* waveArchive, bool* isIndividual, const void* bankFile, const SoundArchive& archive, const FileManager& files);   // 0x110af90
struct SequenceUserProcedureParameter { volatile s16* localVariables; volatile s16* globalVariables; volatile s16* trackVariables; bool compareFlag; };   // 0x20 bytes
typedef void (*SequenceUserProcedure)(u16 procedureId, SequenceUserProcedureParameter* parameter, void* argument);
namespace driver {
struct SequenceSoundLoadArg {                                              // 0x68 bytes
    SequenceSoundLoadArg() : archive(nullptr), manager(nullptr), slots(nullptr) {}
    const SoundArchive* archive; const SoundDataManager* manager; SlotManager* slots; LoadItem sequence, banks[4];   // 0, 8, 0x10, 0x18, 0x28
};
struct SequenceSoundData {                                                 // 0x50 bytes: the files of a sequence sound
    SequenceSoundData() { Reset(); } void Reset() { sequenceFile = nullptr; for (int i = 0; i < 4; i++) { bankFiles[i] = nullptr; waveArchiveFiles[i] = nullptr; isWaveArchiveIndividual[i] = false; } }
    const void* sequenceFile; const void* bankFiles[4]; const void* waveArchiveFiles[4]; bool isWaveArchiveIndividual[4];
};
class SequenceSoundLoader {                                                // 0x4b0 bytes
public:
    struct LoadInfo {                                                      // 0x40 bytes
        LoadInfo(const SoundArchive* archive, const SoundDataManager* manager, LoadItem* sequence, LoadItem* banks, SlotManager* slots);   // 0x10f5f10
        const SoundArchive* archive; const SoundDataManager* manager; LoadItem* sequence; LoadItem* banks[4]; SlotManager* slots;
    };
    SequenceSoundLoader() {} ~SequenceSoundLoader(); void Initialize(const SequenceSoundLoadArg& arg); void Finalize(); bool TryLoad(); bool IsInUse();   // 0x10f5f30, 0x10f5f80
    class LoadTask : public Task {                                         // table 0x1c538a8, 0x118 bytes
    public:
        LoadTask() {} virtual void Execute(TaskProfileLogger& logger);     // 0x10f5fd0
        SequenceSoundLoadArg arg; SequenceSoundData data; Slot* slot; SoundArchiveLoader* loader; bool isSuccess;   // 0x48, 0xb0, 0x100, 0x108, 0x110
    };
    class FreeTask : public Task { public: FreeTask() {} virtual void Execute(TaskProfileLogger& logger); SequenceSoundLoadArg arg; Slot* slot; SoundArchiveLoader* loader; };   // table 0x1c538e8, 0xc0 bytes, 0x10f6450
    LoadTask loadTask; FreeTask freeTask; SoundArchiveLoader loader; util::IntrusiveListNode link;   // 0, 0x118, 0x1d8, 0x4a0
};
class SequenceSoundLoaderManager : public SoundThread::SoundFrameCallback {   // table 0x1c53a18
public:
    SequenceSoundLoaderManager() : buffer(nullptr), size(0) {}
    SequenceSoundLoader* Alloc() { if (freeList.empty()) return nullptr; SequenceSoundLoader& loader = *freeList.begin(); freeList.erase(freeList.iterator_to(loader)); return &loader; }
    void Free(SequenceSoundLoader* loader) { if (loader->IsInUse()) busyList.push_back(*loader); else freeList.push_back(*loader); }
    void Create(void* p, size_t n, int count) { SequenceSoundLoader* loader = static_cast<SequenceSoundLoader*>(p); for (int i = 0; i < count; ++i) { freeList.push_back(*new (loader) SequenceSoundLoader()); ++loader; } buffer = static_cast<SequenceSoundLoader*>(p); size = n; }
    void Destroy() {
        while (!busyList.empty()) os::SleepThread(TimeSpan::FromMilliSeconds(5));
        const int count = static_cast<int>(size / sizeof(SequenceSoundLoader)); SequenceSoundLoader* p = buffer; for (int i = 0; i < count; ++i) { p->~SequenceSoundLoader(); ++p; } while (!freeList.empty()) freeList.pop_front();
    }
    virtual void OnBeginSoundFrame();                                      // 0x10f90e0
    typedef util::IntrusiveList<SequenceSoundLoader, 0x4a0> LoaderList; SequenceSoundLoader* buffer; size_t size; LoaderList freeList, busyList;   // 0x18, 0x20, 0x28, 0x38
};
class SequenceSoundPlayer : public BasicSoundPlayer, public DisposeCallback, public SoundThread::PlayerCallback {   // tables 0x1c53780, 0x1c537f8, 0x1c53820, 0x368 bytes
public:
    enum { TrackCount = 16, VariableCount = 16, BankCount = 4, DefaultTempo = 120, DefaultTimebase = 48, DefaultPriority = 64 }; enum StartOffsetType { StartOffsetType_Tick, StartOffsetType_Millisecond }; enum State : u8 { State_None, State_Requested, State_Loading, State_Ready }; enum UpdateType { UpdateType_AudioFrame, UpdateType_GameFrame };
    struct SetupArg { SequenceTrackAllocator* trackAllocator; u32 trackFlags; NoteOnCallback* callback; };                                                       // 0x18 bytes
    struct StartInfo { int sequenceOffset; StartOffsetType offsetType; int offset, delayTime, delayCount, updateType; };                                         // 0x18 bytes
    struct PrepareArg {                                                    // 0x60 bytes
        PrepareArg() { for (int i = 0; i < BankCount; i++) { bankFiles[i] = nullptr; waveArchiveFiles[i] = nullptr; } }
        const void* sequenceFile; const void* bankFiles[BankCount]; const void* waveArchiveFiles[BankCount]; bool isWaveArchiveIndividual[BankCount]; int sequenceOffset, delayTime, delayCount, updateType;   // 0, 8, 0x28, 0x48, 0x4c
    };
    struct ParserPlayerParam { u8 priority, timebase; u16 tempo; MoveValue<u8, s16> volume; NoteOnCallback* callback; ParserPlayerParam() : priority(DefaultPriority), timebase(DefaultTimebase), tempo(DefaultTempo), callback(nullptr) { volume.Initialize(127); } };   // 0x18 bytes
    static void InitializeGlobalVariables(); SequenceSoundPlayer(); virtual ~SequenceSoundPlayer(); virtual void Initialize(void* receiver); virtual void Finalize(); virtual void Start(); virtual void Stop(); virtual void Pause(bool isPaused);   // 0x10f3b40, 0x10f3b90, 0x10f3d00, 0x10f3f60, 0x10f4050, 0x10f4500, 0x10f4510, 0x10f4520
    virtual void InvalidateData(const void* begin, const void* end); virtual void ChannelCallback(Channel* channel); virtual void OnUpdateFrameSoundThread(u32 frames); virtual void OnUpdateFrameSoundThreadWithAudioFrequency(u32 frames); virtual void OnShutdownSoundThread();   // 0x10f4ee0, 0x10f6490, 0x10f64a0, 0x10f64b0, 0x10f64c0
    void Setup(const SetupArg& arg); void Prepare(const PrepareArg& arg); void Prepare(const StartInfo& info, const SequenceSoundLoadArg& arg); SequenceTrack* GetPlayerTrack(int trackNo); void Skip(StartOffsetType type, int offset);   // 0x10f4400, 0x10f5cf0, 0x10f5e60, 0x10f44e0, 0x10f4650
    void SetTempoRatio(float value); void SetChannelPriority(int value); void SetReleasePriorityFix(bool value); void SetUserProcedure(SequenceUserProcedure procedure, void* argument); void CallUserProcedure(u16 id, SequenceTrack* track);   // 0x10f4690, 0x10f46a0, 0x10f46b0, 0x10f46c0, 0x10f46d0
    volatile s16* GetVariable(int index); void SetLocalVariable(int index, s16 value); static void SetGlobalVariable(int index, s16 value);   // 0x10f4750, 0x10f4790, 0x10f47a0
    void SetTrackMute(u32 trackFlags, SequenceMute mute); void SetTrackSilence(unsigned long trackFlags, bool isSilent, int fadeTime); void SetTrackVolume(u32 trackFlags, float value); void SetTrackPitch(u32 trackFlags, float value); void SetTrackLpfFrequency(u32 trackFlags, float value); void SetTrackBiquadFilter(u32 trackFlags, int type, float value);   // 0x10f47b0 .. 0x10f4940
    bool SetTrackBankIndex(u32 trackFlags, int index); void SetTrackTranspose(u32 trackFlags, s8 value); void SetTrackVelocityRange(u32 trackFlags, u8 value); void SetTrackOutputLine(u32 trackFlags, u32 value); void ResetTrackOutputLine(u32 trackFlags); void SetTrackOutputVolume(u32 trackFlags, float value);   // 0x10f49b0 .. 0x10f4bd0
    void SetTrackChannelMix(u32 trackFlags, u32 channel, const MixParameter& mix); void SetTrackPan(u32 trackFlags, float value); void SetTrackSurroundPan(u32 trackFlags, float value); void SetTrackMainSend(u32 trackFlags, float value); void SetTrackFxSend(u32 trackFlags, int bus, float value);   // 0x10f4c10 .. 0x10f4ea0
    Channel* NoteOn(u8 bankIndex, const NoteOnInfo& info);                 // 0x10f5cd0
    ParserPlayerParam& GetParserParameter() { return parserParam; } bool IsPrepared() const { return state > State_Loading; } void SetLoaderManager(SequenceSoundLoaderManager* p) { loaderManager = p; } bool IsReleasePriorityFix() const { return isReleasePriorityFix; } float GetPanRange() const { return panRange; } int GetUpdateType() const { return updateType; }
    const BankFileReader& GetBank(int index) const { return banks[index]; } const WaveArchiveFileReader& GetWaveArchive(int index) const { return waveArchives[index]; }
private:
    void FinishPlayer(); void UpdateChannelParameter(); void Update(u32 frames); void PrepareForPlayer(const PrepareArg& arg); void SkipTick(); void UpdateTick(int frames);   // 0x10f4180, 0x10f5170, 0x10f5260, 0x10f5670, 0x10f57d0, 0x10f5b40
    SequenceTrack* GetTrack(int i) const { return tracks[i]; } void CloseTrack(int i) { if (tracks[i] == nullptr) return; tracks[i]->Close(); trackAllocator->FreeTrack(tracks[i]); tracks[i] = nullptr; } void SetPlayerTrack(int trackNo, SequenceTrack* track) { if (trackNo > TrackCount - 1) return; tracks[trackNo] = track; track->SetPlayerTrackNo(trackNo); }
    float CalculateTickPerMillisecond() const { return (parserParam.timebase * parserParam.tempo) * tempoRatio / 60000.0f; }
    int ParseNextTick(bool isNoteOnEnabled) {
        parserParam.volume.Update(); bool isActiveTrack = false;
        for (int i = 0; i < TrackCount; i++) { SequenceTrack* track = tracks[i]; if (track == nullptr) continue; track->UpdateChannelLength(); if (track->ParseNextTick(isNoteOnEnabled) < 0) CloseTrack(i); if (track->IsOpened()) isActiveTrack = true; }
        return isActiveTrack ? 0 : 1;
    }
    template <class F> void ForEachTrack(u32 trackFlags, F f) { for (int i = 0; i < TrackCount && trackFlags != 0; i++, trackFlags >>= 1) { if (trackFlags & 1) { SequenceTrack* track = tracks[i]; if (track != nullptr) f(track); } } }
    void SetTrackChannelMixValue(u32 trackFlags, u32 channel, int index, float value) { ForEachTrack(trackFlags, [=](SequenceTrack* track) { track->SetChannelMix(channel, index, value); }); }
    static volatile s16 globalVariables[VariableCount]; static int maxSkipTickCount;
    bool isReleasePriorityFix; float panRange, tempoRatio, tickFraction; u32 skipTickCounter; float skipTimeCounter; int delayCount; ParserPlayerParam parserParam;   // 0xf0, 0xf4, 0xf8, 0xfc, 0x100, 0x104, 0x108, 0x110
    SequenceTrackAllocator* trackAllocator; SequenceUserProcedure userProcedure; void* userProcedureArgument; SequenceTrack* tracks[TrackCount]; volatile s16 localVariables[VariableCount]; u32 tickCounter;   // 0x128, 0x130, 0x138, 0x140, 0x1c0, 0x1e0
    WaveArchiveFileReader waveArchives[BankCount]; BankFileReader banks[BankCount]; State state; bool isInitialized, isRegistered; StartInfo startInfo; SequenceSoundLoaderManager* loaderManager; SequenceSoundLoader* loader; SequenceSoundLoadArg loadArg; int updateType;   // 0x1e8, 0x268, 0x2c8, 0x2cc, 0x2e8, 0x2f0, 0x2f8, 0x360
};
} } } }
