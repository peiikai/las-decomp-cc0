// nn::atk::detail::driver: what a stream sound reads from its file and how: the regions, the decoder, the loader with its three tasks. The names are guesses, after older sound libraries and the public interface of the decoder.
#pragma once
#include "sdk/atk_StreamSoundFile.h"
#include "sdk/atk_MultiVoice.h"
#include "sdk/atk_Util.h"
#include "sdk/atk_Command.h"
#include "sdk/atk_SoundThread.h"
#include "sdk/atk_Sound3DAlignment.h"
namespace nn { namespace atk { namespace detail {
SampleFormat ConvertWaveFormat(u8 value);                                  // 0x10f0670
enum { StreamTrackCount = 8, StreamChannelCount = 16, StreamBlockCount = 32, StreamFilePathMax = 639, DataBlockMargin = 0x900 };
class IStreamDataDecoder {                                                 // the interface is public
public:
    struct DataInfo { int channelCount, sampleRate, blockSampleCount; s64 blockSize; int startOffset; };   // 0x20 bytes
    enum DecodeType { DecodeType_Normal, DecodeType_Last, DecodeType_Skip };
    virtual ~IStreamDataDecoder() {} virtual bool ReadDataInfo(DataInfo* info, fnd::Stream* stream) = 0; virtual void Skip(fnd::Stream* stream) = 0; virtual bool Decode(s16* const buffers[], fnd::Stream* stream, int channelCount, DecodeType type) = 0; virtual void Reset() = 0;   // 0x10 .. 0x28
    virtual void ResetProfile() = 0; virtual DecodeProfile GetProfile() const = 0;   // 0x30, 0x38
};
class IStreamDataDecoderManager {
public:
    virtual ~IStreamDataDecoderManager() {} virtual IStreamDataDecoder* AllocDecoder() = 0; virtual void FreeDecoder(IStreamDataDecoder* decoder) = 0; virtual int GetStreamFileType() const = 0; virtual int GetDecodeMode() const = 0;   // 0x10 .. 0x28
    util::IntrusiveListNode link;                                          // 8
};
namespace driver {
struct TrackDataInfo { u8 volume, pan, surroundPan, flags, mainSend, fxSend[3], lpfFrequency, biquadType, biquadValue, channelCount, globalChannelIndex[2]; };   // 14 bytes
struct TrackDataInfos { TrackDataInfo track[StreamTrackCount]; };          // 0x70 bytes
struct StreamDataInfoDetail { s64 GetBlockSize() const { return blockSize; }                                              // 0xe0 bytes
    void SetStreamSoundInfo(const StreamSoundFile::StreamSoundInfo& info, bool isRevisionCheckEnabled);   // 0x11025c0
    SampleFormat format; int sampleRate; bool isLoop; s64 loopStart, sampleCount, originalLoopStart, originalLoopEnd; bool isRevisionCheckEnabled, isRegionIndexCheckEnabled; u32 revisionValue;   // 0, 4, 8, 0x10 .. 0x28, 0x30, 0x34
    size_t blockSampleCount, blockSize, lastBlockSize, lastBlockSampleCount; s64 startOffset; int channelCount, p64; TrackDataInfos tracks; int regionCount;   // 0x38 .. 0x58, 0x60, 0x68, 0xd8
};
struct ExternalData { const void* address; size_t size; };
class IFileStreamHook {                                                    // public: lets the program open the files itself
public:
    IFileStreamHook() : isEnabled(false) {} virtual ~IFileStreamHook() {} virtual void v10() = 0; virtual void v18() = 0; virtual void v20() = 0;
    virtual fnd::FileStream* OpenFile(void* buffer, size_t bufferSize, void* cacheBuffer, size_t cacheSize, void* argument, const char* label) = 0; bool isEnabled;   // 0x28, 8
};
struct StreamRegionCallbackParam { int regionNo; char regionName[64]; bool isRegionNameEnabled; int regionCount; const IRegionInfoReadable* reader; }; typedef int (*StreamRegionCallback)(StreamRegionCallbackParam* param, void* argument);
class StreamSoundRegion {                                                  // 0x4c0 bytes
public:
    StreamSoundRegion() : position(0), begin(0), end(0) {} void Initialize();   // 0x11020c0
    bool TryStart(const IRegionInfoReadable& reader, const StreamDataInfoDetail& info); bool ChangeRegion(int current, const IRegionInfoReadable& reader, const StreamDataInfoDetail& info); bool TryMoveNextRegion(const IRegionInfoReadable& reader, const StreamDataInfoDetail& info);   // 0x11020e0, 0x11021b0, 0x11024f0
    void SetPosition(s64 value); void AddPosition(s64 value); bool IsFirstRegion() const;   // 0x1102590, 0x11025a0, 0x11025b0
   
    void SetCallback(StreamRegionCallback p, void* a) { callback = p; argument = a; }
    bool isCallbackUsed, isRegionIndexCheckEnabled, isStarted, isNameEnabled; StreamRegionCallback callback; void* argument; int regionNo; const char* name; s64 position, begin, end; bool isEnabled; s64 contextPosition;   // 8, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x40, 0x48
    AlignedAdpcmContext contexts[StreamChannelCount]; char nameBuffer[64];   // 0x80, 0x480
};
class StreamSoundPlayer; class StreamSoundLoader;
struct StreamSoundPlayerCommand : Command { StreamSoundPlayer* player; };
struct LoadDataParam { size_t blockSize, sampleCount, startOffsetSamples, alignedStartOffsetSamples, startOffsetBytes, readSize; };   // 0x30 bytes
class StreamHeaderLoadTask : public Task { public: virtual void Execute(TaskProfileLogger& logger); StreamSoundLoader* loader; };   // table 0x1c53d60, 0x1104990
class StreamCloseTask : public Task { public: virtual void Execute(TaskProfileLogger& logger); StreamSoundLoader* loader; };   // table 0x1c53da0, 0x1104ae0
class StreamDataLoadTask : public Task {                                   // table 0x1c53de0, 0xf8 bytes
public:
    virtual void Execute(TaskProfileLogger& logger);   // 0x1104b70
    void* address[StreamChannelCount]; u32 index; s64 startOffset, prefetchOffset; StreamSoundLoader* loader; util::IntrusiveListNode link;   // 0x48, 0xc8, 0xd0, 0xd8, 0xe0, 0xe8
};
class StreamSoundLoader {                                                  // 0x3640 bytes
public:
    enum FileType { FileType_Bfstm, FileType_Opus }; typedef util::IntrusiveList<StreamDataLoadTask, 0xe8> TaskList; struct AdpcmInfo { alignas(64) AdpcmParameter parameter; AlignedAdpcmContext context, loopContext; };   // 0xc0 bytes
    typedef util::IntrusiveList<IStreamDataDecoderManager, 8> DecoderManagerList; 
    StreamSoundLoader(); ~StreamSoundLoader(); void Initialize(); void Finalize(); void Cancel(); void RequestLoadHeader(); void RequestLoadData(void* buffers[], u32 index, size_t startOffset, s64 prefetchOffset, int priority);   // 0x1102660, 0x1102730, 0x1102820, 0x1102880, 0x11028d0, 0x1102900, 0x1102930
    void Update(); bool IsBusy() const; bool IsInUse(); fnd::FndResult Open(); void Close() { FreeDecoder(); if (openedStream != nullptr) { openedStream->Close(); openedStream = nullptr; fileLoader.Finalize(); } } void LoadHeader(); bool LoadHeaderForBfstm(struct StreamSoundLoadHeaderCommand* command); bool LoadHeaderForOpus(struct StreamSoundLoadHeaderCommand* command, int fileType, int decodeMode);   // 0x1102a60, 0x1102b10, 0x1102b40, 0x1102c20, 0x1102d50, 0x1102e00, 0x1103060
    bool ReadTrackInfo(const StreamSoundFileReader& reader); bool ReadAdpcmInfo(const StreamSoundFileReader& reader, int channelCount, AdpcmParameter** parameters);   // 0x1103360, 0x11034f0
    void LoadData(void* buffers[], u32 index, size_t startOffset, s64 prefetchOffset, TaskProfileLogger& logger); bool LoadDataForBfstm(struct StreamSoundLoadDataCommand* command, void* buffers[], u32 index, size_t startOffset, s64 prefetchOffset, TaskProfileLogger& logger); bool LoadDataForOpus(struct StreamSoundLoadDataCommand* command, void* buffers[], u32 index, size_t startOffset, s64 prefetchOffset, TaskProfileLogger& logger);   // 0x11035f0, 0x1103700, 0x1103ee0
    bool LoadStreamDirect(void* const buffers[], const LoadDataParam& param, size_t offset, bool isFirst, bool isAdpcm); bool LoadStreamViaBuffer(void* const buffers[], const LoadDataParam& param, size_t offset, bool isFirst, bool isAdpcm); void SkipStream(void* const buffers[]);   // 0x1104450, 0x1104610, 0x1104850
    void FreeFinishedTasks() {
TaskList::iterator it = tasks.begin(); while (it != tasks.end()) { TaskList::iterator current = it++; StreamDataLoadTask* task = &*current; if (task->status != Task::Status_Done && task->status != Task::Status_Cancel) { break; } task->event.Wait(); tasks.erase(tasks.iterator_to(*task)); taskPool.Free(task); }
    }
    bool DecodeBlock(void* const buffers[], IStreamDataDecoder::DecodeType type) { if (decoderManager == nullptr) { return false; } s16* out[StreamChannelCount]; const int count = channelCount; for (int i = 0; i < count; i++) { out[i] = static_cast<s16*>(buffers[i]); } return decoder->Decode(out, openedStream, count, type); }
    void SendFinishCommand() { if (isOpenFailureHalt) { diag::detail::AbortImpl("", "", "", 0); } DriverCommand& commands = DriverCommand::GetInstanceForTaskThread(); StreamSoundPlayerCommand* command = commands.AllocateCommand<StreamSoundPlayerCommand>(false); command->id = 0x37; command->player = player; commands.PushCommand(command); commands.Flush(true, false); }
    // MoveToOffset, SeekToPosition, GetBlockOffset and FreeFinishedTasks: these names are ours, the game has the code inline.
    bool MoveToOffset(s64 offset, int* count) { while (region.position + offset >= region.end) { offset -= region.end - region.position; if (!region.TryMoveNextRegion(fileLoader, *dataInfo)) { return false; } (*count)++; } region.AddPosition(offset); return true; }
    s64 GetBlockOffset(u32 i) const { return dataStart + dataInfo->GetBlockSize() * (i * static_cast<s64>(channelCount)); }
    void SeekToPosition(s64 position) { loadingBlockIndex = static_cast<u32>(position / dataInfo->blockSampleCount); const s64 blockOffset = GetBlockOffset(loadingBlockIndex); openedStream->Seek(blockOffset, fnd::Stream::SeekOrigin_Begin); }
    void FreeDecoder() { if (decoderManager != nullptr) { if (decoder != nullptr) { decoderManager->FreeDecoder(decoder); decoder = nullptr; } decoderManager = nullptr; } }
    u32 GetLoopStartReadBlockIndex() const { return loopStartBlockIndex != 0 && isLoopSkipped ? loopStartBlockIndex - 1 : loopStartBlockIndex; } bool IsCacheUsed() const { return cacheBuffer != nullptr && cacheSize != 0; }
    void ReadCacheProfile(CacheProfile* profile) const {
        if (IsCacheUsed()) { profile->begin = openedStream != nullptr && openedStream->IsCacheEnabled() ? openedStream->GetCachePosition() : 0; profile->length = openedStream != nullptr && openedStream->IsCacheEnabled() ? openedStream->GetCachedLength() : 0; profile->position = openedStream != nullptr && openedStream->IsCacheEnabled() ? openedStream->GetCurrentPosition() : 0; profile->player = player; }
    }
    void SetPlayer(StreamSoundPlayer* p) { player = p; } void SetDataInfo(StreamDataInfoDetail* p) { dataInfo = p; } void SetFileType(FileType value) { fileType = value; } void SetDecodeMode(int value) { decodeMode = value; } void SetLoopSkipped(bool b) { isLoopSkipped = b; }
    void SetLoopInfo(bool isLoopEnabled, bool isOverridden, s64 start, s64 end) { isLoop = isLoopEnabled; isLoopOverridden = isOverridden; loopStart = start; loopEnd = end; } void SetFileStreamHook(IFileStreamHook* p, void* argument) { hook = p; hookArgument = argument; } void SetExternalData(ExternalData data) { externalData = data; }
    void SetCacheBuffer(void* p, size_t size) { cacheBuffer = p; cacheSize = size; } void SetOpenedStream(fnd::FileStream* p, bool isHalt) { openedStream = p; isOpenFailureHalt = isHalt; }
    void SetOpenedStream(fnd::FileStream* p) { openedStream = p; } void SetOpenFailureHalt(bool b) { isOpenFailureHalt = b; }
    StreamSoundFileLoader fileLoader; StreamSoundPlayer* player; fnd::FileStream* openedStream; StreamDataInfoDetail* dataInfo; FileType fileType; int decodeMode; IFileStreamHook* hook; void* hookArgument; int channelCount; u16 assignNumber; bool isLoop, isLoopOverridden, isOpenFailureHalt, isLoopSkipped;   // 0x20 .. 0x50, 0x54, 0x56 .. 0x59
    s64 loopStart, loopEnd; char filePath[StreamFilePathMax]; ExternalData externalData; void* cacheBuffer; size_t cacheSize; u32 loadingBlockIndex, lastBlockIndex, loopStartBlockIndex; s64 dataStart, loopStartFilePosition; s64 loopStartOffset; bool isLoopJumped, isFinished;   // 0x60, 0x68, 0x70, 0x2f0, 0x300, 0x308, 0x310 .. 0x318, 0x320 .. 0x330, 0x338
    StreamSoundRegion region; StreamHeaderLoadTask headerTask; StreamCloseTask closeTask; TaskList tasks; Pool<StreamDataLoadTask> taskPool; u8 taskBuffer[sizeof(StreamDataLoadTask) * StreamBlockCount]; SampleFormat format;   // 0x340, 0x800, 0x850, 0x8a0, 0x8b0, 0x8c8, 0x27c8
    AdpcmInfo adpcmInfo[StreamChannelCount]; u8 streamBuffer[0x200]; IStreamDataDecoder* decoder; IStreamDataDecoderManager* decoderManager; util::IntrusiveListNode link;   // 0x2800, 0x3400, 0x3600, 0x3608, 0x3610
};
class StreamSoundLoaderManager : public SoundThread::SoundFrameCallback {   // table 0x1c53e60
public:
    StreamSoundLoaderManager() : buffer(nullptr), size(0) {}
    void Create(void* p, size_t n) { StreamSoundLoader* loader = static_cast<StreamSoundLoader*>(p); const int count = static_cast<int>(n / sizeof(StreamSoundLoader)); for (int i = 0; i < count; ++i) { freeList.push_back(*new (loader) StreamSoundLoader()); ++loader; } buffer = static_cast<StreamSoundLoader*>(p); size = n; }
    void Destroy() {
        while (!busyList.empty()) { os::SleepThread(TimeSpan::FromMilliSeconds(5)); }
        const int count = static_cast<int>(size / sizeof(StreamSoundLoader)); StreamSoundLoader* p = buffer; for (int i = 0; i < count; ++i) { p->~StreamSoundLoader(); ++p; } while (!freeList.empty()) { freeList.pop_front(); }
    }
    virtual void OnBeginSoundFrame();                                      // 0x1106750
    StreamSoundLoader* Alloc() { if (freeList.empty()) { return nullptr; } StreamSoundLoader& loader = *freeList.begin(); freeList.erase(freeList.iterator_to(loader)); return &loader; }
    void Free(StreamSoundLoader* loader) { if (loader->IsInUse()) { busyList.push_back(*loader); } else { freeList.push_back(*loader); } }
    typedef util::IntrusiveList<StreamSoundLoader, 0x3610> LoaderList; StreamSoundLoader* buffer; size_t size; LoaderList freeList, busyList;   // 0x18, 0x20, 0x28, 0x38
};
} } } }
