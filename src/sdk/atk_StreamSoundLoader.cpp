// nn::atk::detail::driver::StreamSoundLoader: what a stream sound reads from its file, on the thread for tasks. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundPlayer.h"
#include "sdk/atk_FileManager.h"
#include "sdk/atk_Sound3DAlignment.h"
namespace nn { namespace os { Tick GetSystemTick(); }
namespace atk { namespace detail { [[noreturn]] void UnexpectedDefault(const char*, const char*, int); namespace driver {
extern u8 loadBuffer[0x5200]; extern const char streamHookLabel[];          // 0x1c94360, 0x1c94358
namespace {
enum { MinimumSampleCount = 0x480 }; StreamSoundLoader::DecoderManagerList decoderManagers;   // 0x1c53d48

inline void SetParameter(AdpcmParameter* p, const AdpcmParameter& q) { for (int i = 0; i < 8; i++) { p->coefficients[i] = q.coefficients[i]; } } inline void SetContext(AdpcmContext* p, const AdpcmContext& q) { p->scale = q.scale; p->history[0] = q.history[0]; p->history[1] = q.history[1]; }
}
// 0x11025c0 _ZN2nn3atk6detail6driver20StreamDataInfoDetail18SetStreamSoundInfoERKNS1_15StreamSoundFile15StreamSoundInfoEb
void StreamDataInfoDetail::SetStreamSoundInfo(const StreamSoundFile::StreamSoundInfo& info, bool isRevisionCheck) {
    format = ConvertWaveFormat(info.encodeMethod); sampleRate = info.sampleRate; isLoop = info.isLoop; loopStart = info.loopStart; sampleCount = info.frameCount; originalLoopStart = info.originalLoopStart; originalLoopEnd = info.originalLoopEnd; blockSampleCount = info.oneBlockSamples; blockSize = info.oneBlockBytes;
    lastBlockSampleCount = info.lastBlockSamples; lastBlockSize = info.lastBlockPaddedBytes; revisionValue = info.secretParameter; isRevisionCheckEnabled = isRevisionCheck; regionCount = info.regionCount; startOffset = 0;
}
// OPEN 0x1102660 _ZN2nn3atk6detail6driver17StreamSoundLoaderC2Ev: 5 of 50 words, order of the stores of the region
StreamSoundLoader::StreamSoundLoader() : openedStream(nullptr), hook(nullptr), hookArgument(nullptr), decoder(nullptr), decoderManager(nullptr) { taskPool.Create(taskBuffer, sizeof(taskBuffer)); memset(filePath, 0, sizeof(filePath)); }
// 0x1102730 _ZN2nn3atk6detail6driver17StreamSoundLoaderD2Ev
StreamSoundLoader::~StreamSoundLoader() {
    headerTask.event.Wait(); closeTask.event.Wait();
    for (TaskList::iterator it = tasks.begin(); it != tasks.end();) { TaskList::iterator current = it++; StreamDataLoadTask* task = &*current; task->event.Wait(); tasks.erase(tasks.iterator_to(*task)); taskPool.Free(task); }
    FreeDecoder(); taskPool.Destroy();
}
// 0x1102820 _ZN2nn3atk6detail6driver17StreamSoundLoader10InitializeEv
void StreamSoundLoader::Initialize() {
    loadingBlockIndex = 0; lastBlockIndex = 0xffffffff; loopStartBlockIndex = 0; isLoopJumped = false; isFinished = false; loopStartOffset = 0; loopStartFilePosition = 0; isLoopSkipped = true; region.Initialize(); format = SampleFormat_DspAdpcm; decodeMode = -1; decoderManager = nullptr; decoder = nullptr;
}
// 0x1102880 _ZN2nn3atk6detail6driver17StreamSoundLoader8FinalizeEv
void StreamSoundLoader::Finalize() { TaskManager::GetInstance().CancelTask(static_cast<u32>(reinterpret_cast<uintptr_t>(this))); closeTask.event.Wait(); closeTask.loader = this; TaskManager::GetInstance().AppendTask(&closeTask, TaskManager::Priority_Middle); }
// 0x11028d0 _ZN2nn3atk6detail6driver17StreamSoundLoader6CancelEv
void StreamSoundLoader::Cancel() { TaskManager::GetInstance().CancelTask(static_cast<u32>(reinterpret_cast<uintptr_t>(this))); }
// 0x1102900 _ZN2nn3atk6detail6driver17StreamSoundLoader17RequestLoadHeaderEv
void StreamSoundLoader::RequestLoadHeader() { headerTask.loader = this; headerTask.SetId(static_cast<u32>(reinterpret_cast<uintptr_t>(this))); TaskManager::GetInstance().AppendTask(&headerTask, TaskManager::Priority_Middle); }
// 0x1102930 _ZN2nn3atk6detail6driver17StreamSoundLoader15RequestLoadDataEPPvjmli
void StreamSoundLoader::RequestLoadData(void* buffers[], u32 index, size_t startOffset, s64 prefetchOffset, int priority) {
    StreamDataLoadTask* task = taskPool.Alloc(); task->loader = this; task->index = index; task->startOffset = startOffset; task->prefetchOffset = prefetchOffset; task->SetId(static_cast<u32>(reinterpret_cast<uintptr_t>(this)));
    for (int i = 0; i < channelCount; i++) { task->address[i] = buffers[i]; } tasks.push_back(*task); TaskManager::GetInstance().AppendTask(task, static_cast<TaskManager::Priority>(priority));
}
// 0x1102a60 _ZN2nn3atk6detail6driver17StreamSoundLoader6UpdateEv
void StreamSoundLoader::Update() { FreeFinishedTasks(); }
// 0x1102b10 _ZNK2nn3atk6detail6driver17StreamSoundLoader6IsBusyEv
bool StreamSoundLoader::IsBusy() const { if (isFinished) { return false; } return !tasks.empty(); }
// 0x1102b40 _ZN2nn3atk6detail6driver17StreamSoundLoader7IsInUseEv
bool StreamSoundLoader::IsInUse() { FreeFinishedTasks(); if (!headerTask.event.TryWait()) { return true; } if (!closeTask.event.TryWait()) { return true; } return !tasks.empty(); }
// 0x1102c20 _ZN2nn3atk6detail6driver17StreamSoundLoader4OpenEv
fnd::FndResult StreamSoundLoader::Open() {
    if (externalData.address != nullptr) { openedStream = new (streamBuffer) fnd::MemoryStream(externalData.address, externalData.size); }
    else {
        if (hook != nullptr) { fnd::FileStream* s = nullptr; if (hook->isEnabled) { void* const arg = hookArgument; const size_t size = cacheSize; void* const cache = cacheBuffer; s = hook->OpenFile(streamBuffer, sizeof(streamBuffer), cache, size, arg, streamHookLabel); } openedStream = s; }
        if (openedStream == nullptr) {
            fnd::FileStreamImpl* file = new (streamBuffer) fnd::FileStreamImpl(); const fnd::FndResult result = file->Open(filePath, fnd::FileStream::OpenMode_Read); if (result.IsFailed()) { return result; }
            if (file->IsOpened() && cacheBuffer != nullptr && cacheSize != 0) { file->EnableCache(cacheBuffer, cacheSize); } openedStream = file;
        }
    }
    fileLoader.Initialize(openedStream); return fnd::FndResult{fnd::FndResult::Ok};
}
// 0x1102d50 _ZN2nn3atk6detail6driver17StreamSoundLoader10LoadHeaderEv
void StreamSoundLoader::LoadHeader() {
    DriverCommand& commands = DriverCommand::GetInstanceForTaskThread(); StreamSoundLoadHeaderCommand* command = commands.AllocateCommand<StreamSoundLoadHeaderCommand>(false); command->id = 0x35; command->player = player; command->assignNumber = assignNumber;
    bool isSuccess = false; switch (fileType) { case FileType_Bfstm: isSuccess = LoadHeaderForBfstm(command); break; case FileType_Opus: isSuccess = LoadHeaderForOpus(command, FileType_Opus, decodeMode); break; default: break; }
    command->isSuccess = isSuccess; commands.PushCommand(command); commands.Flush(true, false);
}
// 0x1102e00 _ZN2nn3atk6detail6driver17StreamSoundLoader18LoadHeaderForBfstmEPNS2_28StreamSoundLoadHeaderCommandE
bool StreamSoundLoader::LoadHeaderForBfstm(StreamSoundLoadHeaderCommand* command) {
    StreamSoundFileReader reader; if (!fileLoader.LoadFileHeader(&reader, loadBuffer, sizeof(loadBuffer))) { return false; } StreamSoundFile::StreamSoundInfo info; if (!reader.ReadStreamSoundInfo(&info)) { return false; } if (isLoopOverridden) { info.isLoop = isLoop; }
    const u32 count = reader.GetChannelCount(); channelCount = count; dataInfo->channelCount = count; dataInfo->SetStreamSoundInfo(info, reader.IsOriginalLoopAvailable()); if (reader.IsTrackInfoAvailable()) { if (!ReadTrackInfo(reader)) { return false; } }
    format = dataInfo->format; if (format == SampleFormat_DspAdpcm) { if (!ReadAdpcmInfo(reader, count, command->parameters)) { return false; } } else { for (u32 i = 0; i < count; i++) { command->parameters[i] = nullptr; } }
    dataStart = reader.IsAvailable() ? reader.GetSampleDataOffset() : 0; lastBlockIndex = static_cast<u32>((dataInfo->sampleCount - 1) / dataInfo->blockSampleCount); loopStartBlockIndex = static_cast<u32>(dataInfo->loopStart / dataInfo->blockSampleCount);
    loopStartFilePosition = GetBlockOffset(loopStartBlockIndex); loopStartOffset = 0; dataInfo->isRegionIndexCheckEnabled = reader.IsRegionIndexCheckAvailable(); if (!region.TryStart(fileLoader, *dataInfo)) { return false; } SeekToPosition(region.position); return true;
}
// 0x1103060 _ZN2nn3atk6detail6driver17StreamSoundLoader17LoadHeaderForOpusEPNS2_28StreamSoundLoadHeaderCommandEii
bool StreamSoundLoader::LoadHeaderForOpus(StreamSoundLoadHeaderCommand* command, int type, int mode) {
    if (mode == 0) { mode = 1; } IStreamDataDecoderManager* manager = nullptr;
    for (StreamSoundLoader::DecoderManagerList::iterator it = decoderManagers.begin(); it != decoderManagers.end(); ++it) { if (it->GetStreamFileType() == type && it->GetDecodeMode() == mode) { manager = &*it; break; } }
    if (manager == nullptr) { char text[32]; switch (mode) { case 1: util::SNPrintf(text, sizeof(text), "OpusDecoder"); break; case 2: util::SNPrintf(text, sizeof(text), "HardwareOpusDecoder"); break; default: util::SNPrintf(text, sizeof(text), "Decoder"); break; } decoderManager = nullptr; return false; }
    decoderManager = manager; if (decoder == nullptr) { decoder = decoderManager->AllocDecoder(); if (decoder == nullptr) { return false; } }
    IStreamDataDecoder::DataInfo info; if (!decoder->ReadDataInfo(&info, openedStream)) { return false; }
    const u32 count = info.channelCount; channelCount = count; dataInfo->channelCount = count; dataInfo->format = SampleFormat_PcmS16; dataInfo->sampleRate = info.sampleRate; dataInfo->isLoop = isLoopOverridden ? isLoop : false; dataInfo->loopStart = loopStart; dataInfo->sampleCount = loopEnd; dataInfo->originalLoopStart = loopStart; dataInfo->originalLoopEnd = loopEnd;
    dataInfo->blockSampleCount = info.blockSampleCount; dataInfo->blockSize = info.blockSize; dataInfo->lastBlockSize = dataInfo->blockSize; dataInfo->startOffset = info.startOffset; lastBlockIndex = static_cast<u32>((dataInfo->sampleCount - 1) / dataInfo->blockSampleCount);
    dataInfo->lastBlockSampleCount = dataInfo->isLoop ? dataInfo->sampleCount - lastBlockIndex * dataInfo->blockSampleCount : dataInfo->blockSampleCount; for (u32 i = 0; i < count; i++) { command->parameters[i] = nullptr; }
    u32 startBlock = static_cast<u32>(dataInfo->loopStart / dataInfo->blockSampleCount); s64 startSample = dataInfo->loopStart - startBlock * dataInfo->blockSampleCount;
    if (dataInfo->isLoop) {
        s64 end = dataInfo->sampleCount; if (startSample > 0) { const s64 rest = dataInfo->blockSampleCount - startSample; dataInfo->loopStart += rest; dataInfo->lastBlockSampleCount += rest; end += rest; }
        dataInfo->loopStart += dataInfo->startOffset; dataInfo->lastBlockSampleCount += dataInfo->startOffset; end += dataInfo->startOffset; while (dataInfo->lastBlockSampleCount > dataInfo->blockSampleCount) { dataInfo->lastBlockSampleCount -= dataInfo->blockSampleCount; }
        lastBlockIndex = static_cast<u32>((end - 1) / dataInfo->blockSampleCount); startBlock = static_cast<u32>(dataInfo->loopStart / dataInfo->blockSampleCount); startSample = dataInfo->loopStart - startBlock * dataInfo->blockSampleCount;
    }
    loopStartBlockIndex = startBlock; loopStartOffset = startSample;
    dataInfo->isRegionIndexCheckEnabled = false; return region.TryStart(fileLoader, *dataInfo);
}
// 0x1103360 _ZN2nn3atk6detail6driver17StreamSoundLoader13ReadTrackInfoERKNS1_21StreamSoundFileReaderE
bool StreamSoundLoader::ReadTrackInfo(const StreamSoundFileReader& reader) {
    const u32 trackCount = reader.GetTrackCount(); const u32 count = trackCount < StreamTrackCount ? trackCount : StreamTrackCount;
    for (u32 i = 0; i < count; i++) {
        StreamSoundFileReader::TrackInfo info; if (!reader.ReadStreamTrackInfo(&info, i)) { return false; }
        dataInfo->tracks.track[i].volume = info.volume; dataInfo->tracks.track[i].pan = info.pan; dataInfo->tracks.track[i].channelCount = info.channelCount; for (int n = 0; n < info.channelCount; n++) { dataInfo->tracks.track[i].globalChannelIndex[n] = info.globalChannelIndex[n]; }
        dataInfo->tracks.track[i].surroundPan = 0; dataInfo->tracks.track[i].flags = 0; dataInfo->tracks.track[i].mainSend = 127; for (int n = 0; n < 3; n++) { dataInfo->tracks.track[i].fxSend[n] = 0; } dataInfo->tracks.track[i].lpfFrequency = 64; dataInfo->tracks.track[i].biquadType = 0; dataInfo->tracks.track[i].biquadValue = 0;
    }
    return true;
}
// 0x11034f0 _ZN2nn3atk6detail6driver17StreamSoundLoader13ReadAdpcmInfoERKNS1_21StreamSoundFileReaderEiPPNS1_14AdpcmParameterE
bool StreamSoundLoader::ReadAdpcmInfo(const StreamSoundFileReader& reader, int count, AdpcmParameter** parameters) {
    for (int i = 0; i < count; i++) { WaveFile::AdpcmStart start; AdpcmContext loop; if (!reader.ReadDspAdpcmChannelInfo(&start, &loop, i)) { return false; } SetParameter(&adpcmInfo[i].parameter, start.parameter); SetContext(&adpcmInfo[i].context.context, start.context); SetContext(&adpcmInfo[i].loopContext.context, loop); parameters[i] = &adpcmInfo[i].parameter; } return true;
}
// 0x11035f0 _ZN2nn3atk6detail6driver17StreamSoundLoader8LoadDataEPPvjmlRNS1_17TaskProfileLoggerE
void StreamSoundLoader::LoadData(void* buffers[], u32 index, size_t startOffset, s64 prefetchOffset, TaskProfileLogger& logger) {
    if (isFinished) { return; }
    DriverCommand& commands = DriverCommand::GetInstanceForTaskThread(); StreamSoundLoadDataCommand* command = commands.AllocateCommand<StreamSoundLoadDataCommand>(false); command->id = 0x36; command->assignNumber = assignNumber;
    bool isSuccess = false; if (openedStream != nullptr) { switch (fileType) { case FileType_Bfstm: isSuccess = LoadDataForBfstm(command, buffers, index, startOffset, prefetchOffset, logger); break; case FileType_Opus: isSuccess = LoadDataForOpus(command, buffers, index, startOffset, prefetchOffset, logger); break; default: break; } }
    command->isSuccess = isSuccess; command->player = player; commands.PushCommand(command); commands.Flush(true, false);
}
// OPEN 0x1103700 _ZN2nn3atk6detail6driver17StreamSoundLoader16LoadDataForBfstmEPNS2_26StreamSoundLoadDataCommandEPPvjmlRNS1_17TaskProfileLoggerE: only the places of some locals on the stack and registers differ
bool StreamSoundLoader::LoadDataForBfstm(StreamSoundLoadDataCommand* command, void* buffers[], u32 index, size_t startOffset, s64 prefetchOffset, TaskProfileLogger& logger) {
    const os::Tick beginTick = os::GetSystemTick(); bool isFirst = prefetchOffset == 0; bool isContextNeeded = false; int loopCount = 0;
    if (startOffset != 0 || prefetchOffset != 0) {
        if (!MoveToOffset(startOffset + prefetchOffset, &loopCount)) { isFinished = true; command->info.sampleCount = 0; return true; } SeekToPosition(region.position); isContextNeeded = format == SampleFormat_DspAdpcm;
    }
    const s64 position = region.position; command->info.isShort = false; bool isFirstBlock = true; size_t startOffsetSamples = 0; size_t sampleCount = 0; size_t loadedSize = 0;
    while (sampleCount < MinimumSampleCount || static_cast<size_t>(region.end - region.position) < MinimumSampleCount) {
        LoadDataParam param = {}; const size_t* count; if (loadingBlockIndex == lastBlockIndex) { param.blockSize = dataInfo->lastBlockSize; count = &dataInfo->lastBlockSampleCount; } else { param.blockSize = dataInfo->blockSize; count = &dataInfo->blockSampleCount; } param.sampleCount = *count;
        param.startOffsetSamples = region.position % dataInfo->blockSampleCount; param.alignedStartOffsetSamples = param.startOffsetSamples; if (format == SampleFormat_DspAdpcm) { const int aligned = static_cast<int>(param.startOffsetSamples / 14) * 14; param.alignedStartOffsetSamples = aligned; }
        param.startOffsetBytes = GetByteBySample(param.alignedStartOffsetSamples, format); param.readSize = param.blockSize - param.startOffsetBytes; param.sampleCount -= param.startOffsetSamples;
        if (static_cast<s64>(region.position + param.sampleCount) > region.end) { param.sampleCount = region.end - region.position; if (param.sampleCount < MinimumSampleCount) { param.readSize = DataBlockMargin; } }
        if (isFirst) {
            startOffsetSamples = param.startOffsetSamples - param.alignedStartOffsetSamples;
            if (isContextNeeded) {
                const s64 filePosition = openedStream->GetCurrentPosition(); u16 yn1[StreamChannelCount]; u16 yn2[StreamChannelCount]; if (!fileLoader.ReadSeekBlockData(yn1, yn2, loadingBlockIndex, channelCount)) { return false; } openedStream->Seek(filePosition, fnd::Stream::SeekOrigin_Begin);
                for (int i = 0; i < channelCount; i++) { region.contexts[i].context.history[0] = yn1[i]; region.contexts[i].context.history[1] = yn2[i]; }
            }
        }
        if (IsCacheUsed()) { if (!LoadStreamDirect(buffers, param, loadedSize, isFirst, isContextNeeded)) { return false; } } else { if (!LoadStreamViaBuffer(buffers, param, loadedSize, isFirst, isContextNeeded)) { return false; } }
        sampleCount += param.sampleCount; loadedSize += param.readSize; region.AddPosition(param.sampleCount); loadingBlockIndex++;
        if (region.position == region.end) {
            if (region.TryMoveNextRegion(fileLoader, *dataInfo)) { SeekToPosition(region.position); loopCount++; } else { isFinished = true; }
            if ((startOffset != 0 || prefetchOffset != 0) && isFirstBlock && sampleCount < MinimumSampleCount) { command->info.isShort = true; } break;
        }
        isFirst = false; isFirstBlock = false;
    }
    command->info.isContextUsed = false;
    if (format == SampleFormat_DspAdpcm) {
        if (position == 0) { for (int i = 0; i < channelCount; i++) { command->info.contexts[i] = adpcmInfo[i].context.context; } command->info.isContextUsed = true; }
        else if (dataInfo->isLoop && position == dataInfo->loopStart) { for (int i = 0; i < channelCount; i++) { command->info.contexts[i] = adpcmInfo[i].loopContext.context; } command->info.isContextUsed = true; }
        else if (position == region.contextPosition) { for (int i = 0; i < channelCount; i++) { AdpcmContext& context = command->info.contexts[i]; context = region.contexts[i].context; } command->info.isContextUsed = true; }
    }
    command->info.index = index; command->info.sampleCount = sampleCount; command->info.position = position; command->info.loopCount = loopCount; command->info.startOffset = startOffsetSamples; command->info.size = loadedSize; command->info.isLast = isFinished;
    if (logger.isEnabled) { const os::Tick endTick = os::GetSystemTick(); TaskProfile profile; profile.type = TaskProfile::Type_LoadStreamBlock; CacheProfile cache; ReadCacheProfile(&cache); profile.load.SetData(beginTick, endTick, cache); logger.Record(profile); }
    return true;
}
// OPEN 0x1103ee0 _ZN2nn3atk6detail6driver17StreamSoundLoader15LoadDataForOpusEPNS2_26StreamSoundLoadDataCommandEPPvjmlRNS1_17TaskProfileLoggerE: 6 lines, the time of the seek is stored earlier in the game
bool StreamSoundLoader::LoadDataForOpus(StreamSoundLoadDataCommand* command, void* buffers[], u32 index, size_t startOffset, s64, TaskProfileLogger& logger) {
    const os::Tick beginTick = os::GetSystemTick(); bool isProfiled = false; if (logger.isEnabled && decoder != nullptr) { decoder->ResetProfile(); isProfiled = true; } s64 seekTime = 0;
    if (loadingBlockIndex > lastBlockIndex && dataInfo->isLoop) {
        loadingBlockIndex = loopStartBlockIndex; const os::Tick seekBegin = os::GetSystemTick(); openedStream->Seek(loopStartFilePosition, fnd::Stream::SeekOrigin_Begin); const os::Tick seekEnd = os::GetSystemTick();
        if (isLoopSkipped && loopStartBlockIndex != 0) { if (!DecodeBlock(buffers, IStreamDataDecoder::DecodeType_Skip)) { return false; } } else if (decoderManager != nullptr) { decoder->Reset(); }
        region.SetPosition(dataInfo->loopStart); isLoopJumped = true; seekTime = seekEnd.value - seekBegin.value; 
    }
    int loopCount = 0; s64 startOffsetSamples = 0;
    if (startOffset != 0) {
        if (!MoveToOffset(startOffset, &loopCount)) { isFinished = true; command->info.sampleCount = 0; return true; }
        SkipStream(buffers); startOffsetSamples = region.position - loadingBlockIndex * dataInfo->blockSampleCount;
    } else if (isLoopJumped) { startOffsetSamples = loopStartOffset; }
    const u32 current = loadingBlockIndex; if (GetLoopStartReadBlockIndex() == current) { loopStartFilePosition = openedStream->GetCurrentPosition(); }
    const IStreamDataDecoder::DecodeType type = loadingBlockIndex == lastBlockIndex ? IStreamDataDecoder::DecodeType_Last : IStreamDataDecoder::DecodeType_Normal; size_t sampleCount = loadingBlockIndex == lastBlockIndex ? dataInfo->lastBlockSampleCount : dataInfo->blockSampleCount; const s64 position = region.position;
    if (static_cast<s64>(openedStream->GetCurrentPosition()) >= static_cast<s64>(openedStream->GetSize())) { sampleCount = 0; }
    if (sampleCount != 0) {
        if (!DecodeBlock(buffers, type)) { return false; } for (int i = 0; i < channelCount; i++) { FlushDataCache(buffers[i], sampleCount * sizeof(s16)); }
        if (!dataInfo->isLoop && static_cast<s64>(openedStream->GetCurrentPosition()) >= static_cast<s64>(openedStream->GetSize())) { lastBlockIndex = loadingBlockIndex; }
    }
    region.AddPosition(sampleCount); isLoopJumped = false; loadingBlockIndex++; if (loadingBlockIndex > lastBlockIndex) { if (dataInfo->isLoop) { loopCount++; } else { isFinished = true; } }
    command->info.isContextUsed = false; command->info.index = index; command->info.sampleCount = sampleCount; command->info.position = position; command->info.loopCount = loopCount; command->info.startOffset = startOffsetSamples; command->info.size = sampleCount * sizeof(s16); command->info.isLast = isFinished;
    if (isProfiled) { const os::Tick endTick = os::GetSystemTick(); DecodeProfile decodeProfile = decoder->GetProfile(); decodeProfile.decodeTick.value += seekTime; TaskProfile profile; profile.type = TaskProfile::Type_DecodeStreamBlock; CacheProfile cache; ReadCacheProfile(&cache); profile.decode.SetData(beginTick, endTick, decodeProfile, cache); logger.Record(profile); }
    return true;
}
// 0x1104450 _ZN2nn3atk6detail6driver17StreamSoundLoader16LoadStreamDirectEPKPvRKNS2_13LoadDataParamEmbb
bool StreamSoundLoader::LoadStreamDirect(void* const buffers[], const LoadDataParam& param, size_t offset, bool isFirst, bool isContextNeeded) {
    for (int i = 0; i < channelCount; i++) {
        if (player->isFinalizing) { return false; } u8* p = static_cast<u8*>(buffers[i]) + offset; if (param.startOffsetBytes != 0) { openedStream->Seek(param.startOffsetBytes, fnd::Stream::SeekOrigin_Current); }
        const size_t size = param.readSize; if (openedStream->Read(p, size, nullptr) != size) { return false; } FlushDataCache(p, param.readSize);
        if (isFirst && isContextNeeded) { region.contexts[i].context.scale = *p; MultiVoiceBase::CalculateOffsetContext(&region.contexts[i].context, adpcmInfo[i].parameter, static_cast<u32>(param.startOffsetSamples / 14 * 14), p); region.contextPosition = region.position; }
    }
    return true;
}
// OPEN 0x1104610 _ZN2nn3atk6detail6driver17StreamSoundLoader19LoadStreamViaBufferEPKPvRKNS2_13LoadDataParamEmbb: other registers, the game loads the address of loadBuffer again in the loop
bool StreamSoundLoader::LoadStreamViaBuffer(void* const buffers[], const LoadDataParam& param, size_t offset, bool isFirst, bool isContextNeeded) {
    for (int i = 0; i < channelCount;) {
        if (player->isFinalizing) { return false; } const int count = i + 2 > channelCount ? channelCount - i : 2; const size_t size = param.blockSize * static_cast<u32>(count); if (openedStream->Read(loadBuffer, size, nullptr) != size) { return false; }
        for (int n = 0; n < count; n++) {
            const u8* source = loadBuffer + param.blockSize * n; u8* p = static_cast<u8*>(buffers[i + n]) + offset; memcpy(p, source + param.startOffsetBytes, param.readSize); FlushDataCache(p, param.readSize);
            if (isFirst && isContextNeeded) { region.contexts[i + n].context.scale = *source; MultiVoiceBase::CalculateOffsetContext(&region.contexts[i + n].context, adpcmInfo[i + n].parameter, static_cast<u32>(param.startOffsetSamples / 14 * 14), source); region.contextPosition = region.position; }
        }
        i += count;
    }
    return true;
}
// 0x1104850 _ZN2nn3atk6detail6driver17StreamSoundLoader10SkipStreamEPKPv
void StreamSoundLoader::SkipStream(void* const buffers[]) {
    loadingBlockIndex = static_cast<u32>(region.position / dataInfo->blockSampleCount);
    for (u32 i = 0; i < loadingBlockIndex; i++) {
        if (i == GetLoopStartReadBlockIndex()) { loopStartFilePosition = openedStream->GetCurrentPosition(); }
        if (i == loadingBlockIndex - 1) { if (i != 0) { DecodeBlock(buffers, IStreamDataDecoder::DecodeType_Skip); } } else { decoder->Skip(openedStream); }
    }
}
// 0x1104960 _ZN2nn3atk6detail6driver20StreamHeaderLoadTaskD0Ev
// 0x1104990 _ZN2nn3atk6detail6driver20StreamHeaderLoadTask7ExecuteERNS1_17TaskProfileLoggerE
void StreamHeaderLoadTask::Execute(TaskProfileLogger&) {
    const fnd::FndResult result = loader->Open(); if (!result.IsFailed()) { loader->LoadHeader(); return; }
    char message[32]; switch (result.value) {
    case fnd::FndResult::IoError: util::SNPrintf(message, sizeof(message), ""); break; case fnd::FndResult::NotFound: util::SNPrintf(message, sizeof(message), "fs::ResultPathNotFound"); break;
    case fnd::FndResult::NoSpace: util::SNPrintf(message, sizeof(message), "fs::ResultDataCorrupted"); break; case fnd::FndResult::Locked: util::SNPrintf(message, sizeof(message), "fs::ResultTargetLocked"); break; default: UnexpectedDefault("", "", 0); }
    loader->SendFinishCommand();
}
// 0x1104ab0 _ZN2nn3atk6detail6driver15StreamCloseTaskD0Ev
// 0x1104ae0 _ZN2nn3atk6detail6driver15StreamCloseTask7ExecuteERNS1_17TaskProfileLoggerE
void StreamCloseTask::Execute(TaskProfileLogger&) { loader->Close(); }
// 0x1104b40 _ZN2nn3atk6detail6driver18StreamDataLoadTaskD0Ev
// 0x1104b70 _ZN2nn3atk6detail6driver18StreamDataLoadTask7ExecuteERNS1_17TaskProfileLoggerE
void StreamDataLoadTask::Execute(TaskProfileLogger& logger) { loader->LoadData(address, index, startOffset, prefetchOffset, logger); }
} } } }
