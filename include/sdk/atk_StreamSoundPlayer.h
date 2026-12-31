// nn::atk::detail::driver::StreamSoundPlayer: plays a stream sound from a ring of buffers that the loader fills. The names are guesses, after older sound libraries.
#pragma once
#include "sdk/atk_StreamSoundLoader.h"
#include "sdk/atk_Command.h"
namespace nn { namespace atk {
struct StreamDataInfo { bool isLoop; int sampleRate; s64 loopStart, loopEnd, originalLoopStart, originalLoopEnd; int channelCount; };   // 0x30 bytes
namespace detail { namespace driver {
class StreamBufferPool {                                                   // 0x28 bytes
public:
    void Initialize(void* buffer, size_t size, int count); void Finalize(); void* Alloc(); void Free(void* p);   // 0x1104b90, 0x1104bf0, 0x1104c00, 0x1104d00
    size_t GetBlockSize() const { return blockSize; } enum { BlockMax = 32 };
    void* buffer; size_t size, blockSize; int count, allocCount; u8 flags[BlockMax / 8];   // 0, 8, 0x10, 0x18, 0x20
};
class StreamSoundPrefetchFileReader : public IRegionInfoReadable {         // table 0x1c53e18, 0x28 bytes
public:
    struct PrefetchData { u32 startFrame, size; const void* address; };
    StreamSoundPrefetchFileReader(); virtual ~StreamSoundPrefetchFileReader(); void Initialize(const void* file); void Finalize() { header = nullptr; infoBlockBody = nullptr; dataBlockBody = nullptr; regionDataOffset = 0; regionInfoBytes = 0; } virtual bool ReadRegionInfo(StreamSoundFile::RegionInfo* info, u32 index) const;   // 0x1104d40, 0x1104d60, 0x1104d90, 0x1105000
    bool IsRegionInfoAvailable() const; bool IsRevisionCheckAvailable() const; bool IsRegionIndexCheckAvailable() const; bool ReadStreamSoundInfo(StreamSoundFile::StreamSoundInfo* info) const;   // 0x1104e80, 0x1104ea0, 0x1104ec0, 0x1104ee0
    bool ReadDspAdpcmChannelInfo(WaveFile::AdpcmStart* param, AdpcmContext* loopParam, int index) const; bool ReadPrefetchData(PrefetchData* data, u32 index) const;   // 0x1104f30, 0x1104fb0
    u32 GetChannelCount() const { return infoBlockBody->GetChannelInfoTable()->table.count; }
    const struct StreamSoundPrefetchFileHeader* header; const StreamSoundFile::InfoBlockBody* infoBlockBody; const void* dataBlockBody; u32 regionDataOffset; u16 regionInfoBytes;   // 8 .. 0x24
};
class StreamSoundPlayer : public BasicSoundPlayer, public SoundThread::PlayerCallback {   // tables 0x1c53c78, 0x1c53ce0, 0x11a28 bytes
public:
    enum StartOffsetType { StartOffsetType_Sample, StartOffsetType_Millisecond };
    struct SetupArg {                                                      // 0xa8 bytes
        StreamBufferPool* bufferPool; int allocChannelCount; u16 allocTrackFlag; u8 fileType; bool isLoop, isLoopOverridden; TrackDataInfos tracks; s64 loopStart, loopEnd; float pitch; u8 mainSend, fxSend[3]; int decodeMode; bool isLoopSkipped;   // 0, 8, 0xc .. 0x11, 0x88, 0x90, 0x98, 0x9c, 0xa0, 0xa4
    };
    struct PrepareBaseArg {                                                // 0x2d0 bytes
        PrepareBaseArg() : startOffsetType(StartOffsetType_Sample), startOffset(0), delayTime(0), delayCount(0), updateType(0), regionCallback(nullptr), regionCallbackArgument(nullptr), filePath(), externalData(), hook(nullptr), hookArgument(nullptr) {}
        StartOffsetType startOffsetType; s64 startOffset; u32 delayTime; int delayCount; int updateType; StreamRegionCallback regionCallback; void* regionCallbackArgument; char filePath[StreamFilePathMax]; ExternalData externalData; IFileStreamHook* hook; void* hookArgument;   // 0, 8, 0x10, 0x14, 0x18, 0x20, 0x28, 0x30, 0x2b0, 0x2c0
    };
    struct PrepareArg { PrepareArg() : cacheBuffer(nullptr) {} PrepareBaseArg base; void* cacheBuffer; size_t cacheSize; }; struct PreparePrefetchArg { PreparePrefetchArg() : prefetchFile(nullptr) {} PrepareBaseArg base; const void* prefetchFile; };   // 0x2e0, 0x2d8 bytes
    struct PlayPosition { void Set(s64 a, s64 b) { play = a; original = b; } s64 play, original; };   // 0x10 bytes
    struct ItemData { s64 position, sampleCount; int loopCount; };   // 0x18 bytes
    struct Channel { void* bufferAddress; MultiVoice* voice; WaveBuffer waveBuffers[StreamBlockCount]; AlignedAdpcmContext contexts[StreamBlockCount]; int updateType; void AppendWaveBuffer(WaveBuffer* buffer, bool isLast); };   // 0x1080 bytes: 0, 8, 0x10, 0x840, 0x1040; 0x11069c0
    struct Track {                                                         // 0x80 bytes
        bool isActive; Channel* channels[2]; u8 channelCount, volume, pan, surroundPan, mainSend, fxSend[3], lpfFrequency, biquadType, biquadValue, flags; float userVolume; u32 outputLine; ChannelOutputParameter output;   // 0, 8, 0x18 .. 0x23, 0x24, 0x28, 0x2c
    };
    struct BlockInfo {                                                     // 0x98 bytes: what the loader reports of one block
        BlockInfo() : index(0), sampleCount(0), position(0), startOffset(0), size(0), isContextUsed(false), loopCount(0), isLast(false), isShort(false) {}
        u32 index; size_t sampleCount; s64 position; size_t startOffset, size; bool isContextUsed; AdpcmContext contexts[StreamChannelCount]; int loopCount; bool isLast, isShort;   // 0, 8, 0x10, 0x18, 0x20, 0x28, 0x2a, 0x8c, 0x90, 0x91
    };
    struct PrefetchBlockInfo : BlockInfo { PrefetchBlockInfo() : blockIndex(0), blockSize(0) {} u32 blockIndex; size_t blockSize; };   // 0x94, 0x98
    StreamSoundPlayer(); virtual ~StreamSoundPlayer() { StreamSoundPlayer::Finalize(); os::FinalizeMutex(&mutex); } virtual void Initialize(void* receiver); virtual void Finalize(); virtual void Start(); virtual void Stop(); virtual void Pause(bool isPaused); virtual void SetActive(bool b);   // 0x10fd030, 0x10fdc50, 0x10fde10, 0x10fee90, 0x10ffbc0, 0x10ffd40, 0x10ffdd0, 0x1101c90
    virtual void OnUpdateFrameSoundThread(u32 frames); virtual void OnUpdateFrameSoundThreadWithAudioFrequency(u32 frames); virtual void OnShutdownSoundThread();   // 0x1102040, 0x1102050, 0x1102070
    void Setup(const SetupArg& arg); void Prepare(const PrepareArg& arg); void PreparePrefetch(const PreparePrefetchArg& arg); bool ReadPrefetchFile(StreamSoundPrefetchFileReader& reader); bool LoadPrefetchBlocks(StreamSoundPrefetchFileReader& reader);   // 0x10ff050, 0x10ff2f0, 0x10ff4c0, 0x10ff860, 0x10ff940
    bool IsPrepared() const { return isPrepared || isPrefetchPrepared; } bool ReadStreamDataInfo(StreamDataInfo* info) const; s64 GetPlaySamplePosition(bool isOriginal) const;   // 0x10ffe80, 0x10fff30
    bool LoadHeader(bool isSuccess, AdpcmParameter** parameters, u16 assignNumber); bool LoadStreamData(bool isSuccess, const BlockInfo& info, u16 assignNumber); bool LoadStreamData(bool isSuccess, const BlockInfo& info, u16 assignNumber, bool isPrefetch, u32 blockIndex, size_t blockSize);   // 0x10fff60, 0x11004c0, 0x11004e0
    void SetTrackVolume(u32 trackFlags, float value); void SetTrackInitialVolume(u32 trackFlags, u8 value); void SetTrackOutputLine(u32 trackFlags, u32 value); void ResetTrackOutputLine(u32 trackFlags); void SetTrackOutputVolume(u32 trackFlags, float value);   // 0x1101ce0, 0x1101d30, 0x1101d80, 0x1101dd0, 0x1101e20
    void SetTrackMix(u32 trackFlags, u32 channel, const MixParameter& mix); void SetTrackPan(u32 trackFlags, float value); void SetTrackSurroundPan(u32 trackFlags, float value); void SetTrackMainSend(u32 trackFlags, float value); void SetTrackFxSend(u32 trackFlags, int bus, float value);   // 0x1101e70, 0x1101ef0, 0x1101f40, 0x1101f90, 0x1101fe0
    void SetLoaderManager(StreamSoundLoaderManager* p) { loaderManager = p; }
private:
    void Update(); void UpdateBuffer(); void UpdateVoiceParams(Track* track); void SetOutputParameters(const ChannelOutputParameter& output, const OutputBusMix* busMix, MultiVoice* voice, int channel, int mixMode); void MoveRightToLeft(ChannelOutputParameter* p) { for (int i = 0; i < 6; i++) { p->mix[0].front[i] = p->mix[1].front[i]; p->mix[1].front[i] = 0.0f; } } void SetupTracks(const StreamDataInfoDetail& info); void StartPlayer();   // 0x1100910, 0x1100b80, 0x1101230, 0x1101640, 0x1101920, 0x10ffbe0
    bool SetPrefetchAdpcm(StreamSoundPrefetchFileReader& reader, const StreamDataInfoDetail& info, AdpcmParameter* parameters, AdpcmContext* contexts); bool SetPrefetchAdpcmLoop(StreamSoundPrefetchFileReader& reader, const StreamDataInfoDetail& info, AdpcmParameter* parameters, AdpcmContext* contexts);   // 0x1101b80, 0x1101a70
    static void VoiceCallback(MultiVoice* voice, MultiVoice::CallbackStatus status, void* argument);   // 0x11008d0
    void ResetPosition() { PlayPosition& p = position; if (isActive) { if (tracks[0].isActive) { if (!isPrepared) { p.play = 0; p.original = 0; } } else { p.play = -1; p.original = -1; } } else { p.play = -1; p.original = -1; } }
    bool TryAllocLoader() { if (loader == nullptr) { if (loaderManager == nullptr) { return false; } StreamSoundLoader* p = loaderManager->Alloc(); if (p == nullptr) { return false; } loader = p; } return true; }
    void FreeLoader() { if (loader != nullptr && loaderManager != nullptr) { loaderManager->Free(loader); loader = nullptr; } }
    void SetVoicePause(bool b) { if (b != isVoicePaused) { for (int i = 0; i < channelCount; i++) { if (channels[i].voice != nullptr) { channels[i].voice->SetPause(b); } } isVoicePaused = b; } }
    void UpdatePause() { const bool b = isPaused | isLoadWaiting; SetVoicePause(b); }
    void Finish() {
        if (loader != nullptr) { loader->Cancel(); } for (int i = 0; i < channelCount; i++) { if (channels[i].voice != nullptr) { channels[i].voice->Stop(); } }
        if (isRegistered) { SoundThread::GetInstance().UnregisterPlayerCallback(this); isRegistered = false; } if (isStarted) { isStarted = false; }
    }
    void SetBaseArg(const PrepareBaseArg& arg) {
        const int count = arg.delayCount != 0 ? arg.delayCount : static_cast<int>(arg.delayTime / 5); delayCount = count; isDelayed = count > 0; startOffsetType = arg.startOffsetType; startOffset = arg.startOffset; updateType = arg.updateType;
        loader->region.SetCallback(arg.regionCallback, arg.regionCallbackArgument); loader->SetPlayer(this); loader->SetDataInfo(&dataInfo); loader->SetFileType(static_cast<StreamSoundLoader::FileType>(fileType)); loader->SetDecodeMode(decodeMode); loader->SetLoopSkipped(isLoopSkipped); SetActive(true);
    }
    void SetTrackActive(int index, bool b) { tracks[index].isActive = b; if (index == 0) { ResetPosition(); } } void SetPrepared() { isPrepared = true; ResetPosition(); }
    void FinishByError() { isFinished = true; Stop(); }
    bool CalculateBlockCount() { if (dataInfo.blockSize > 0x2000) { return false; } blockCount = static_cast<int>(bufferPool->GetBlockSize() / (dataInfo.blockSize + DataBlockMargin)); if (blockCount < 2) { return false; } if (blockCount > StreamBlockCount) { blockCount = StreamBlockCount; } loadingIndex = 0; playingIndex = 0; lastFinishedIndex = 0; return true; }
    bool AllocVoices() {
        for (int i = 0; i < channelCount; i++) {
            MultiVoice* voice = MultiVoiceTable::GetInstance().Alloc(1, 255, VoiceCallback, &channels[i]);
            if (voice == nullptr) { for (int n = 0; n < i; n++) { if (channels[n].voice != nullptr) { channels[n].voice->Free(); channels[n].voice = nullptr; } } return false; }
            channels[i].voice = voice;
        }
        return true;
    }
    bool AllocBuffers() {
        for (int i = 0; i < channelCount; i++) {
            void* p = bufferPool->Alloc(); if (p == nullptr) { for (int n = 0; n < i; n++) { bufferPool->Free(channels[n].bufferAddress); channels[n].bufferAddress = nullptr; } return false; }
            channels[i].bufferAddress = p; channels[i].updateType = updateType;
        }
        return true;
    }
    void RequestBlock() {
        void* p[StreamChannelCount]; for (int i = 0; i < channelCount; i++) { p[i] = static_cast<u8*>(channels[i].bufferAddress) + (dataInfo.blockSize + DataBlockMargin) * loadingIndex; }
        const s64 start = CalculateStartOffset(); const s64 offset = prefetchPosition; startOffset = 0; prefetchPosition = 0; loader->RequestLoadData(p, loadingIndex, start, offset, isStarted ? TaskManager::Priority_High : TaskManager::Priority_Middle);
    }
    void MoveLoadingIndex() { loadingIndex++; if (loadingIndex >= static_cast<u32>(blockCount)) { loadingIndex = 0; } }
    bool IsBlockUsed() const { for (int i = 0; i < blockCount; i++) { const WaveBuffer::Status s = channels[0].waveBuffers[i].status; if (s == WaveBuffer::Status_Append || s == WaveBuffer::Status_Play) { return true; } } return false; }
    bool IsStalled() const { if (!isPrepared) { return false; } if (!loader->IsBusy()) { return false; } return !IsBlockUsed(); }
    bool IsLoadWaitNeeded() { if (loader->IsBusy()) { return true; } if (isLoadWaitTest) { return true; } return false; }
    void WaitForLoad() { isLoadWaiting = true; SetVoicePause(true); } void ForceWaitForLoad() { isLoadWaitStarted = true; isLoadWaitForced = true; WaitForLoad(); }
    bool IsBlockFinished() const { for (int i = 0; i < channelCount; i++) { if (channels[i].waveBuffers[playingIndex].status != WaveBuffer::Status_Done) { return false; } } return true; }
    void SetPosition(s64 play, s64 original) { if (isActive && tracks[0].isActive) { if (isPrepared) { position.original = original; position.play = play; } else { position.original = 0; position.play = 0; } } else { position.original = -1; position.play = -1; } }
    static u16 nextAssignNumber; static bool isOpenFailureHalt; static bool isLoadWaitTest;   // 0x1c94318, 0x1c94320, 0x1c94330
    void FreeBuffers() { for (int i = 0; i < channelCount; i++) { if (channels[i].bufferAddress != nullptr) { bufferPool->Free(channels[i].bufferAddress); channels[i].bufferAddress = nullptr; } } }
    void FreeVoices() { for (int i = 0; i < channelCount; i++) { if (channels[i].voice != nullptr) { channels[i].voice->Free(); channels[i].voice = nullptr; } } }
    s64 GetStartOffset() const { switch (startOffsetType) { case StartOffsetType_Sample: return startOffset; case StartOffsetType_Millisecond: { const u64 n = static_cast<u64>(startOffset * dataInfo.sampleRate) / 1000; return n < 0xffffffff ? n : 0xffffffff; } default: return 0; } }
    s64 CalculateStartOffset() const { if (startOffsetType == StartOffsetType_Millisecond) { const u64 n = static_cast<u64>(startOffset * dataInfo.sampleRate) / 1000; return n < 0xffffffff ? n : 0xffffffff; } if (startOffsetType == StartOffsetType_Sample) { return startOffset; } return 0; }
    bool isInitialized, isPrepared, isFinalizing, isPrefetchPrepared; u8 isVoicePaused; bool isLoadWaiting, isLoadFinished, isLoadWaitStarted, isLoadWaitForced, isRegistered, isDelayed; int loopCount, lastLoopCount, loadWaitCount;   // 0xd8 .. 0xe2, 0xe4, 0xe8, 0xec
    StreamSoundLoaderManager* loaderManager; StreamSoundLoader* loader; StreamBufferPool* bufferPool; int blockCount; u32 loadingIndex; u32 playingIndex, lastFinishedIndex; StartOffsetType startOffsetType; s64 startOffset; int delayCount; u16 assignNumber; u8 fileType; bool isLoopSkipped; int decodeMode; bool isLoop, isLoopOverridden;   // 0xf0 .. 0x100, 0x108 .. 0x114, 0x118, 0x120, 0x128, 0x12c, 0x12e, 0x130, 0x134
    StreamDataInfoDetail dataInfo; s64 loopStart, loopEnd; float pitch, mainSend, fxSend[3]; const void* prefetchFile; AdpcmParameter prefetchParameters[StreamChannelCount]; StreamSoundPrefetchFileReader::PrefetchData prefetchData; s64 prefetchPosition; bool isRevisionCheckEnabled; u32 revisionValue;   // 0x138, 0x218, 0x228, 0x240, 0x248, 0x448, 0x458, 0x460
    int channelCount, trackCount; Channel channels[StreamChannelCount]; Track tracks[StreamTrackCount]; int updateType; ItemData items[StreamBlockCount]; PrepareArg prepareArg; bool isPrepareHandled; PreparePrefetchArg prefetchArg; bool isPrefetchStored; SetupArg setupArg; PlayPosition position; mutable os::MutexType mutex;   // 0x468, 0x480, 0x10c80, 0x11080, 0x11088, 0x11388, 0x11668, 0x11670, 0x11948, 0x11950, 0x119f8, 0x11a08
    friend class StreamSoundLoader;
};
struct StreamSoundLoadHeaderCommand : StreamSoundPlayerCommand { AdpcmParameter* parameters[StreamChannelCount]; bool isSuccess; u16 assignNumber; };   // 0xa8 bytes
struct StreamSoundLoadDataCommand : StreamSoundPlayerCommand { StreamSoundPlayer::BlockInfo info; bool isSuccess; u16 assignNumber; };   // 0xc0 bytes
} } } }
