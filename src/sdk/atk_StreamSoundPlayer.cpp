// nn::atk::detail::driver::StreamSoundPlayer. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundPlayer.h"
extern "C" { void* memcpy(void*, const void*, size_t); [[noreturn]] void abort(); }
namespace nn { namespace util { int Strlcpy(char* out, const char* in, int size); } namespace atk { namespace detail { [[noreturn]] void UnexpectedDefault(const char*, const char*, int); namespace driver {
namespace { struct ScopedLock { explicit ScopedLock(os::MutexType& m) : mutex(m) { os::LockMutex(&mutex); } ~ScopedLock() { os::UnlockMutex(&mutex); } os::MutexType& mutex; }; enum { FileType_Opus = 1 }; }
// OPEN 0x10fd030 _ZN2nn3atk6detail6driver17StreamSoundPlayerC2Ev: 9 of 773 words, the volumes of the last track are stored in other pairs
StreamSoundPlayer::StreamSoundPlayer() : isInitialized(false), isRegistered(false), loaderManager(nullptr), loader(nullptr), prefetchFile(nullptr), channelCount(0), trackCount(0) { prepareArg.cacheSize = 0; isPrepareHandled = false; isPrefetchStored = false; os::InitializeMutex(&mutex, true, 0); }
// 0x10fdc50 _ZN2nn3atk6detail6driver17StreamSoundPlayerD2Ev
// 0x10fde10 _ZN2nn3atk6detail6driver17StreamSoundPlayer10InitializeEPv
void StreamSoundPlayer::Initialize(void* receiver) {
    ScopedLock lock(mutex); BasicSoundPlayer::Initialize(receiver); ResetPosition();
    isPrepareHandled = false; isPrefetchStored = false; loopCount = 0; lastLoopCount = 0; prefetchPosition = 0; isRevisionCheckEnabled = false; revisionValue = 0; delayCount = 0; isDelayed = false; isLoadFinished = false; isVoicePaused = false; isLoadWaiting = false; isInitialized = false; isPrepared = false; isFinalizing = false; isPrefetchPrepared = false; position.Set(0, 0);
    if (TryAllocLoader()) { loader->Initialize(); }
    pitch = 1.0f; mainSend = 1.0f; for (int i = 0; i < 3; i++) { fxSend[i] = 0.0f; }
    for (int i = 0; i < StreamTrackCount; i++) { SetTrackActive(i, false); Track& p = tracks[i]; p.userVolume = 1.0f; p.outputLine = 0xffffffff; ChannelOutputParameter& q = p.output; q.volume = 1.0f; q.mixMode = 0; memset(&q.pan, 0, 24); }
    for (int i = 0; i < StreamChannelCount; i++) { Channel& p = channels[i]; p.bufferAddress = nullptr; p.voice = nullptr; for (int n = 0; n < StreamBlockCount; n++) { p.waveBuffers[n].Initialize(); } }
    for (int i = 0; i < StreamBlockCount; i++) { items[i].position = 0; items[i].sampleCount = 0; items[i].loopCount = 0; }
}
// 0x10fee90 _ZN2nn3atk6detail6driver17StreamSoundPlayer8FinalizeEv
void StreamSoundPlayer::Finalize() {
    ScopedLock lock(mutex); Finish(); if (!isInitialized) { return; }
    isFinalizing = true; FreeBuffers(); FreeVoices(); if (loader != nullptr) { loader->Finalize(); FreeLoader(); }
    bufferPool = nullptr; BasicSoundPlayer::Finalize(); SetActive(false); isInitialized = false;
}
// 0x10ff050 _ZN2nn3atk6detail6driver17StreamSoundPlayer5SetupERKNS3_8SetupArgE
void StreamSoundPlayer::Setup(const SetupArg& arg) {
    ScopedLock lock(mutex); if (loader == nullptr) { setupArg = arg; return; }
    fileType = arg.fileType; isLoopSkipped = arg.isLoopSkipped; decodeMode = arg.decodeMode; isLoop = arg.isLoop; isLoopOverridden = arg.isLoopOverridden; loopStart = arg.loopStart; loopEnd = arg.loopEnd; assignNumber = nextAssignNumber++; loader->assignNumber = assignNumber;
    pitch = arg.pitch; mainSend = arg.mainSend / 127.0f - 1.0f; for (int i = 0; i < 3; i++) { fxSend[i] = arg.fxSend[i] / 127.0f; }
    { u32 flags = arg.allocTrackFlag; u32 index = 0; for (; flags != 0; flags >>= 1, index++) { if (flags & 1) { if (index >= StreamTrackCount) { break; } SetTrackActive(index, true); } } trackCount = index < StreamTrackCount ? index : StreamTrackCount; }
    if (trackCount == 0) { Finalize(); return; }
    for (int i = 0; i < StreamTrackCount; i++) { dataInfo.tracks.track[i] = arg.tracks.track[i]; } bufferPool = arg.bufferPool; isInitialized = true;
}
// 0x10ff2f0 _ZN2nn3atk6detail6driver17StreamSoundPlayer7PrepareERKNS3_10PrepareArgE
void StreamSoundPlayer::Prepare(const PrepareArg& arg) {
    if (!isRegistered) { SoundThread::GetInstance().RegisterPlayerCallback(this); isRegistered = true; }
    if (loader == nullptr) { prepareArg = arg; isPrepareHandled = false; return; }
    if (!isInitialized) { return; } if (!isPrefetchPrepared) { SetBaseArg(arg.base); }
    isLoadWaitStarted = false; isLoadWaitForced = false; isPrepareHandled = true; loader->SetLoopInfo(isLoop, isLoopOverridden, loopStart, loopEnd); const char* const path = arg.base.filePath; util::Strlcpy(loader->filePath, path, StreamFilePathMax);
    loader->SetFileStreamHook(arg.base.hook, arg.base.hookArgument); loader->SetExternalData(arg.base.externalData); loader->SetCacheBuffer(arg.cacheBuffer, arg.cacheSize); const bool isHalt = isOpenFailureHalt; loader->SetOpenedStream(nullptr, isHalt); loader->RequestLoadHeader();
}
// 0x10ff4c0 _ZN2nn3atk6detail6driver17StreamSoundPlayer15PreparePrefetchERKNS3_18PreparePrefetchArgE
void StreamSoundPlayer::PreparePrefetch(const PreparePrefetchArg& arg) {
    ScopedLock lock(mutex); if (loader == nullptr) { prefetchArg = arg; isPrefetchStored = true; return; } if (!isInitialized) { return; }
    prefetchFile = arg.prefetchFile; StreamSoundPrefetchFileReader reader; reader.Initialize(prefetchFile); if (!ReadPrefetchFile(reader)) { return; } SetBaseArg(arg.base);
    if (reader.IsRegionInfoAvailable()) { dataInfo.isRegionIndexCheckEnabled = reader.IsRegionIndexCheckAvailable(); if (loader == nullptr || !loader->region.TryStart(reader, dataInfo)) { return; } if (!loader->region.IsFirstRegion()) { SetActive(false); return; } }
    if (!dataInfo.isLoop && static_cast<u64>(GetStartOffset()) >= static_cast<u64>(dataInfo.sampleCount)) { FinishByError(); return; }
    SetupTracks(dataInfo); if (!CalculateBlockCount()) { return; } if (!AllocVoices()) { FreeBuffers(); return; } isPrefetchPrepared = true; LoadPrefetchBlocks(reader);
}
// 0x10ff860 _ZN2nn3atk6detail6driver17StreamSoundPlayer16ReadPrefetchFileERNS2_29StreamSoundPrefetchFileReaderE
bool StreamSoundPlayer::ReadPrefetchFile(StreamSoundPrefetchFileReader& reader) {
    StreamSoundPrefetchFileReader::PrefetchData data; if (!reader.ReadPrefetchData(&data, 0)) { return false; } prefetchData.startFrame = data.startFrame; prefetchData.size = data.size; prefetchData.address = data.address;
    StreamSoundFile::StreamSoundInfo info; reader.ReadStreamSoundInfo(&info); dataInfo.channelCount = reader.GetChannelCount(); dataInfo.SetStreamSoundInfo(info, reader.IsRevisionCheckAvailable());
    if (reader.IsRevisionCheckAvailable()) { isRevisionCheckEnabled = true; revisionValue = info.secretParameter; } else { isRevisionCheckEnabled = false; revisionValue = 0; }
    channelCount = dataInfo.channelCount < StreamChannelCount ? dataInfo.channelCount : StreamChannelCount; return true;
}
// OPEN 0x10ff940 _ZN2nn3atk6detail6driver17StreamSoundPlayer18LoadPrefetchBlocksERNS2_29StreamSoundPrefetchFileReaderE: order of the first calculations and of the stores of the block info
bool StreamSoundPlayer::LoadPrefetchBlocks(StreamSoundPrefetchFileReader& reader) {
    const u32 lastBlock = static_cast<u32>((dataInfo.sampleCount - 1) / dataInfo.blockSampleCount); const u32 loopStartBlock = static_cast<u32>(dataInfo.loopStart / dataInfo.blockSampleCount); const u32 loopBlockCount = lastBlock + 1 - loopStartBlock; const s64 loopStartOffset = dataInfo.loopStart % dataInfo.blockSampleCount;  s64 position = 0;
    for (u32 i = 0; static_cast<int>(i) < blockCount; i++) {
        PrefetchBlockInfo info; info.position = position; u32 loopBlock = 0; if (i > lastBlock) { loopBlock = (i - lastBlock) % loopBlockCount; } const bool isLoopEnd = i > lastBlock && loopBlock == 0;
        if (lastBlock == 0 || i == lastBlock || isLoopEnd) {
            info.sampleCount = dataInfo.lastBlockSampleCount; info.blockSize = dataInfo.lastBlockSize; info.blockIndex = lastBlock;
            if (dataInfo.isLoop) { info.loopCount = 1; prefetchPosition = dataInfo.loopStart; } else { info.isLast = true; prefetchPosition = 0; }
        } else if (dataInfo.isLoop && i > lastBlock) {
            info.sampleCount = dataInfo.blockSampleCount; info.blockSize = dataInfo.blockSize;
            if (loopBlock == 1) { info.position = loopStartOffset; info.blockIndex = loopStartBlock; prefetchPosition = (loopStartBlock + 1) * info.sampleCount; if (dataInfo.format == SampleFormat_DspAdpcm) { if (!SetPrefetchAdpcmLoop(reader, dataInfo, prefetchParameters, info.contexts)) { return false; } info.isContextUsed = true; } position = 0; }
            else { info.blockIndex = loopStartBlock - 1 + loopBlock; prefetchPosition += info.sampleCount; }
        } else {
            info.blockIndex = i; info.sampleCount = dataInfo.blockSampleCount; info.blockSize = dataInfo.blockSize; prefetchPosition += info.sampleCount;
            if (i == 0 && dataInfo.format == SampleFormat_DspAdpcm) { if (!SetPrefetchAdpcm(reader, dataInfo, prefetchParameters, info.contexts)) { return false; } info.isContextUsed = true; }
        }
        info.index = loadingIndex; info.startOffset = 0; const size_t sampleCount = info.sampleCount; LoadStreamData(true, info, assignNumber, true, info.blockIndex, info.blockSize); MoveLoadingIndex(); if (info.isLast) { break; } position += sampleCount;
    }
    return true;
}
// 0x10ffbc0 _ZN2nn3atk6detail6driver17StreamSoundPlayer5StartEv
void StreamSoundPlayer::Start() { if (isDelayed) { return; } if (!isStarted) { StartPlayer(); } }
// 0x10ffbe0 _ZN2nn3atk6detail6driver17StreamSoundPlayer11StartPlayerEv
void StreamSoundPlayer::StartPlayer() {
    for (int i = 0; i < trackCount; i++) {
        const Track& track = tracks[i]; if (!track.isActive) { continue; }
        for (int n = 0; n < track.channelCount; n++) {
            Channel* channel = track.channels[n]; if (channel == nullptr) { continue; } MultiVoice* voice = channel->voice; if (voice == nullptr) { continue; }
            voice->SetSampleFormat(dataInfo.format); voice->SetSampleRate(dataInfo.sampleRate); voice->state = updateType; voice->SetOutputReceiver(static_cast<OutputReceiver*>(outputReceiver)); voice->Start();
        }
    }
    UpdatePause(); isStarted = true;
}
// 0x10ffd40 _ZN2nn3atk6detail6driver17StreamSoundPlayer4StopEv
void StreamSoundPlayer::Stop() { Finish(); }
// 0x10ffdd0 _ZN2nn3atk6detail6driver17StreamSoundPlayer5PauseEb
void StreamSoundPlayer::Pause(bool b) { isPaused = b; if (b) { isLoadWaiting = true; } UpdatePause(); }
// 0x10ffe80 _ZNK2nn3atk6detail6driver17StreamSoundPlayer18ReadStreamDataInfoEPNS0_14StreamDataInfoE
bool StreamSoundPlayer::ReadStreamDataInfo(StreamDataInfo* info) const {
    ScopedLock lock(mutex); if (!IsPrepared()) { return false; }
    info->isLoop = dataInfo.isLoop; info->sampleRate = dataInfo.sampleRate; info->loopStart = dataInfo.originalLoopStart; info->loopEnd = dataInfo.originalLoopEnd; info->originalLoopStart = dataInfo.loopStart; info->originalLoopEnd = dataInfo.sampleCount; info->channelCount = dataInfo.channelCount < StreamChannelCount ? dataInfo.channelCount : StreamChannelCount; return true;
}
// OPEN 0x10fff30 _ZNK2nn3atk6detail6driver17StreamSoundPlayer21GetPlaySamplePositionEb: two registers changed places
s64 StreamSoundPlayer::GetPlaySamplePosition(bool isOriginal) const { if (!isOriginal) { return position.play; } return position.original; }
// 0x10fff60 _ZN2nn3atk6detail6driver17StreamSoundPlayer10LoadHeaderEbPPNS1_14AdpcmParameterEt
bool StreamSoundPlayer::LoadHeader(bool isSuccess, AdpcmParameter** parameters, u16 number) {
    if (!isInitialized) { return false; } if (number != assignNumber) { return false; } if (!isSuccess) { FinishByError(); return false; }
    channelCount = dataInfo.channelCount < StreamChannelCount ? dataInfo.channelCount : StreamChannelCount;
    if (isPrefetchPrepared) { for (int i = 0; i < channelCount; i++) { if (channels[i].voice == nullptr) { return false; } } if (isRevisionCheckEnabled && dataInfo.isRevisionCheckEnabled && dataInfo.revisionValue != revisionValue) { return false; } }
    if (!AllocBuffers()) { Finalize(); p3c = true; return false; }
    if (!dataInfo.isLoop && static_cast<u64>(GetStartOffset()) >= static_cast<u64>(dataInfo.sampleCount)) { FinishByError(); return false; }
    SetupTracks(dataInfo);
    if (isPrefetchPrepared) { SetPrepared(); }
    else { if (!CalculateBlockCount()) { return false; } if (!AllocVoices()) { FreeBuffers(); return false; } loadWaitCount = 0; for (int i = 0; i < blockCount; i++) { RequestBlock(); MoveLoadingIndex(); loadWaitCount++; } }
    for (int i = 0; i < channelCount; i++) { if (parameters[i] != nullptr) { channels[i].voice->SetAdpcmParameter(0, *parameters[i]); } }
    return true;
}
// 0x11004c0 _ZN2nn3atk6detail6driver17StreamSoundPlayer14LoadStreamDataEbRKNS3_9BlockInfoEt
bool StreamSoundPlayer::LoadStreamData(bool isSuccess, const BlockInfo& info, u16 number) { return LoadStreamData(isSuccess, info, number, false, 0, 0); }
// 0x11004e0 _ZN2nn3atk6detail6driver17StreamSoundPlayer14LoadStreamDataEbRKNS3_9BlockInfoEtbjm
bool StreamSoundPlayer::LoadStreamData(bool isSuccess, const BlockInfo& info, u16 number, bool isPrefetch, u32 blockIndex, size_t blockSize) {
    if (!isInitialized) { return false; } if (!isSuccess) { FinishByError(); return false; } if (number != assignNumber) { return false; }
    if (!isLoadWaiting && isPrepared) { bool isDone = false; for (int i = 0; i < blockCount; i++) { const WaveBuffer::Status s = channels[0].waveBuffers[i].status; if (s == WaveBuffer::Status_Free) { continue; } if (s != WaveBuffer::Status_Done) { isDone = false; break; } isDone = true; } if (isDone) { ForceWaitForLoad(); } }
    if (info.sampleCount != 0) {
        for (int i = 0; i < channelCount; i++) {
            const void* address = isPrefetch ? static_cast<const u8*>(prefetchData.address) + channelCount * static_cast<u64>(blockIndex) * dataInfo.blockSize + blockSize * i : static_cast<const u8*>(channels[i].bufferAddress) + (dataInfo.blockSize + DataBlockMargin) * info.index;
            WaveBuffer& buffer = channels[i].waveBuffers[info.index]; AdpcmContext* context = &channels[i].contexts[info.index].context; if (info.isContextUsed) { *context = info.contexts[i]; } else { context = nullptr; }
            buffer.Initialize(); buffer.address = address; buffer.size = isPrefetch ? dataInfo.blockSize : info.size; buffer.sampleCount = info.sampleCount; buffer.offset = info.startOffset; buffer.context = context; channels[i].AppendWaveBuffer(&buffer, info.isLast);
        }
        ItemData& item = items[info.index]; item.position = info.position; item.sampleCount = info.sampleCount; item.loopCount = info.loopCount;
    }
    if (info.isLast) { isLoadFinished = true; } if (!isPrepared && !isPrefetch) { loadWaitCount--; if (loadWaitCount == 0 || isLoadFinished) { SetPrepared(); } }
    return true;
}
// 0x11008d0 _ZN2nn3atk6detail6driver17StreamSoundPlayer13VoiceCallbackEPNS2_10MultiVoiceENS4_14CallbackStatusEPv
void StreamSoundPlayer::VoiceCallback(MultiVoice* voice, MultiVoice::CallbackStatus status, void* argument) {
    Channel* channel = static_cast<Channel*>(argument); switch (status) { case MultiVoice::CallbackStatus_FinishWave: case MultiVoice::CallbackStatus_Cancel: voice->Free(); channel->voice = nullptr; break; case MultiVoice::CallbackStatus_DropVoice: case MultiVoice::CallbackStatus_DropRenderer: channel->voice = nullptr; break; }
}
// 0x1100910 _ZN2nn3atk6detail6driver17StreamSoundPlayer6UpdateEv
void StreamSoundPlayer::Update() {
    ScopedLock lock(mutex); if (TryAllocLoader()) { if (!isPrepareHandled) { loader->Initialize(); Setup(setupArg); if (isPrefetchStored) { PreparePrefetch(prefetchArg); isPrefetchStored = false; } Prepare(prepareArg); } } if (loader == nullptr) { return; }
    loader->Update(); if (delayCount > 0) { delayCount--; return; } if (isDelayed && isPrepared && !isStarted) { StartPlayer(); } UpdateBuffer();
    if (isStarted) { for (int i = 0; i < channelCount; i++) { if (channels[i].voice == nullptr) { Stop(); isFinished = true; return; } } for (int i = 0; i < trackCount; i++) { UpdateVoiceParams(&tracks[i]); } }
    if (isLoadWaiting && !IsLoadWaitNeeded()) { isLoadWaiting = false; isLoadWaitForced = false; UpdatePause(); } if (isLoadWaitStarted) { isLoadWaitStarted = false; }
}
// OPEN 0x1100b80 _ZN2nn3atk6detail6driver17StreamSoundPlayer12UpdateBufferEv: one loop is turned in another way
void StreamSoundPlayer::UpdateBuffer() {
    if (!isStarted) { return; } if (!tracks[0].isActive) { return; } if (isPrefetchPrepared && !isPrepared) { return; } if (isLoadWaitTest) { WaitForLoad(); }
    while (IsBlockFinished()) { for (int i = 0; i < channelCount; i++) { channels[i].waveBuffers[playingIndex].Initialize(); } loopCount += items[playingIndex].loopCount; RequestBlock(); MoveLoadingIndex(); lastFinishedIndex = playingIndex; playingIndex++; if (playingIndex >= static_cast<u32>(blockCount)) { playingIndex = 0; } }
    if (!isLoadWaiting && (IsStalled() || isLoadWaitForced)) { ForceWaitForLoad(); }
    const bool isEnd = !IsBlockUsed() && isLoadFinished; s64 play;
    if ((isLoadWaitForced && IsStalled()) || isEnd) { int index = playingIndex; if (index <= 0) { index = blockCount; } const ItemData& item = items[index - 1]; play = item.position + item.sampleCount; }
    else { play = items[playingIndex].position + (channels[0].voice != nullptr ? channels[0].voice->GetPlayPosition() : 0); }
    s64 original = play; int count = 0;
    if (dataInfo.isLoop && play > dataInfo.originalLoopEnd) { const s64 length = dataInfo.originalLoopEnd - dataInfo.originalLoopStart; if (length >= 0x480) { count = 1; original = play - dataInfo.originalLoopEnd + dataInfo.originalLoopStart; } else { count = static_cast<int>((play - dataInfo.originalLoopStart) / length); original = (play - dataInfo.originalLoopStart) % length + dataInfo.originalLoopStart; } }
    lastLoopCount = count; SetPosition(play, original);
}
// 0x1101230 _ZN2nn3atk6detail6driver17StreamSoundPlayer17UpdateVoiceParamsEPNS3_5TrackE
void StreamSoundPlayer::UpdateVoiceParams(Track* track) {
    if (!track->isActive) { return; }
    float volume = track->volume / 127.0f; float lpf = track->lpfFrequency / 64.0f; s8 biquadType = track->biquadType; float biquadValue = track->biquadValue / 127.0f; const float pan = static_cast<float>(track->pan <= 1 ? track->pan - 63 : track->pan - 64) / 63.0f;
    const float surroundPan = track->surroundPan <= 63 ? track->surroundPan / 63.0f : (track->surroundPan + 1) / 64.0f;
    const float main = track->mainSend / 127.0f - 1.0f; const float fx0 = track->fxSend[0] / 127.0f; const float fx1 = track->fxSend[1] / 127.0f; const float fx2 = track->fxSend[2] / 127.0f;
    volume *= param.volume; volume *= track->userVolume; float voicePitch = param.pitch * pitch; if (fileType == FileType_Opus && voicePitch > 4.0f) { voicePitch = 4.0f; } lpf += param.lpfFrequency; if (param.biquadType != -1) { biquadType = param.biquadType; biquadValue = param.biquadValue; }
    u32 outputLine = track->outputLine; if (outputLine == 0xffffffff) { outputLine = param.outputLine; }
    ChannelOutputParameter output = param.output; output.volume *= track->output.volume; for (int i = 0; i < 2; i++) { float* p = output.mix[i].front; const float* q = track->output.mix[i].front; for (int n = 0; n < 6; n++) { p[n] *= q[n]; } }
    output.pan += pan + track->output.pan; output.surroundPan += surroundPan + track->output.surroundPan; for (int i = 0; i < 4; i++) { output.sends[i] = track->output.sends[i] + output.sends[i]; } output.sends[0] += main + mainSend; output.sends[1] += fx0 + fxSend[0]; output.sends[2] += fx1 + fxSend[1]; output.sends[3] += fx2 + fxSend[2];
    for (int i = 0; i < track->channelCount; i++) {
        MultiVoice* voice = track->channels[i]->voice; if (voice == nullptr) { continue; }
        voice->SetVolume(volume); voice->SetPitch(voicePitch); voice->SetLpfFrequency(lpf); voice->SetBiquadFilter(biquadType, biquadValue); voice->SetOutputLine(outputLine); voice->SetPanCurve(param.panCurve); voice->SetPanMode(param.panMode);
        if (track->channelCount == 1) { voice->SetSide(MultiVoice::Side_Both); voice->SetOutputParameter(output); if (param.outputBusMix != nullptr) { voice->SetOutputBusMix(param.outputBusMix); } }
        else if (track->channelCount == 2) { MultiVoice::Side side; if (i == 1) { side = MultiVoice::Side_Right; } else if (i == 0) { side = MultiVoice::Side_Left; } else { UnexpectedDefault("", "", 0); } voice->SetSide(side); SetOutputParameters(output, param.outputBusMix, voice, i, output.mixMode); }
    }
}
// 0x1101640 _ZN2nn3atk6detail6driver17StreamSoundPlayer19SetOutputParametersERKNS2_22ChannelOutputParameterEPKNS0_12OutputBusMixEPNS2_10MultiVoiceEii
void StreamSoundPlayer::SetOutputParameters(const ChannelOutputParameter& output, const OutputBusMix* busMix, MultiVoice* voice, int channel, int mixMode) {
    ChannelOutputParameter p = output;
    if (busMix != nullptr) {
        if (busMix->GetMix() != nullptr) {
            float volumes[2][24]; memcpy(volumes, busMix->GetMixVolumes(), sizeof(volumes));
            if (mixMode == 1 && channel == 1) { MoveRightToLeft(&p); for (int i = 0; i < 24; i++) { volumes[0][i] = volumes[1][i]; volumes[1][i] = 0.0f; } }
            voice->SetOutputParameter(p); voice->SetOutputBusMixVolumes(busMix->GetSends(), busMix->GetMix(), reinterpret_cast<const BusMix*>(volumes), busMix->GetVolumes());
        } else { if (mixMode == 1 && channel == 1) { MoveRightToLeft(&p); } voice->SetOutputParameter(p); voice->SetOutputBusMixVolumes(busMix->GetSends(), busMix->GetMix(), nullptr, busMix->GetVolumes()); }
    } else { if (mixMode == 1 && channel == 1) { MoveRightToLeft(&p); } voice->SetOutputParameter(p); }
}
// 0x1101920 _ZN2nn3atk6detail6driver17StreamSoundPlayer11SetupTracksERKNS2_20StreamDataInfoDetailE
void StreamSoundPlayer::SetupTracks(const StreamDataInfoDetail& info) {
    for (int i = 0; i < trackCount; i++) {
        const TrackDataInfo& p = info.tracks.track[i]; Track& track = tracks[i]; track.volume = p.volume; track.pan = p.pan; track.surroundPan = p.surroundPan; track.mainSend = p.mainSend; for (int n = 0; n < 3; n++) { track.fxSend[n] = p.fxSend[n]; }
        track.lpfFrequency = p.lpfFrequency; track.biquadType = p.biquadType; track.biquadValue = p.biquadValue; track.flags = p.flags; track.channelCount = p.channelCount; for (int n = 0; n < p.channelCount; n++) { track.channels[n] = &channels[p.globalChannelIndex[n]]; }
    }
}
namespace { inline void SetParameter(AdpcmParameter* p, const AdpcmParameter& q) { for (int i = 0; i < 8; i++) { p->coefficients[i] = q.coefficients[i]; } } inline void SetContext(AdpcmContext* p, const AdpcmContext& q) { p->scale = q.scale; p->history[0] = q.history[0]; p->history[1] = q.history[1]; } }
// 0x1101a70 _ZN2nn3atk6detail6driver17StreamSoundPlayer20SetPrefetchAdpcmLoopERNS2_29StreamSoundPrefetchFileReaderERKNS2_20StreamDataInfoDetailEPNS1_14AdpcmParameterEPNS1_12AdpcmContextE
bool StreamSoundPlayer::SetPrefetchAdpcmLoop(StreamSoundPrefetchFileReader& reader, const StreamDataInfoDetail& info, AdpcmParameter* parameters, AdpcmContext* contexts) {
    for (int i = 0; i < info.channelCount; i++) { WaveFile::AdpcmStart start; AdpcmContext loop; if (!reader.ReadDspAdpcmChannelInfo(&start, &loop, i)) { return false; } SetParameter(&parameters[i], start.parameter); channels[i].voice->SetAdpcmParameter(0, parameters[i]); SetContext(&contexts[i], loop); } return true;
}
// 0x1101b80 _ZN2nn3atk6detail6driver17StreamSoundPlayer16SetPrefetchAdpcmERNS2_29StreamSoundPrefetchFileReaderERKNS2_20StreamDataInfoDetailEPNS1_14AdpcmParameterEPNS1_12AdpcmContextE
bool StreamSoundPlayer::SetPrefetchAdpcm(StreamSoundPrefetchFileReader& reader, const StreamDataInfoDetail& info, AdpcmParameter* parameters, AdpcmContext* contexts) {
    for (int i = 0; i < info.channelCount; i++) { WaveFile::AdpcmStart start; AdpcmContext loop; if (!reader.ReadDspAdpcmChannelInfo(&start, &loop, i)) { return false; } SetParameter(&parameters[i], start.parameter); channels[i].voice->SetAdpcmParameter(0, parameters[i]); SetContext(&contexts[i], start.context); } return true;
}
// 0x1101c90 _ZN2nn3atk6detail6driver17StreamSoundPlayer9SetActiveEb
void StreamSoundPlayer::SetActive(bool b) { isActive = b; ResetPosition(); }
// 0x1101ce0 _ZN2nn3atk6detail6driver17StreamSoundPlayer14SetTrackVolumeEjf
void StreamSoundPlayer::SetTrackVolume(u32 flags, float value) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].userVolume = value; } } }
// 0x1101d30 _ZN2nn3atk6detail6driver17StreamSoundPlayer21SetTrackInitialVolumeEjh
void StreamSoundPlayer::SetTrackInitialVolume(u32 flags, u8 value) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].volume = value; } } }
// 0x1101d80 _ZN2nn3atk6detail6driver17StreamSoundPlayer18SetTrackOutputLineEjj
void StreamSoundPlayer::SetTrackOutputLine(u32 flags, u32 value) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].outputLine = value; } } }
// 0x1101dd0 _ZN2nn3atk6detail6driver17StreamSoundPlayer20ResetTrackOutputLineEj
void StreamSoundPlayer::ResetTrackOutputLine(u32 flags) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].outputLine = 0xffffffff; } } }
// 0x1101e20 _ZN2nn3atk6detail6driver17StreamSoundPlayer20SetTrackOutputVolumeEjf
void StreamSoundPlayer::SetTrackOutputVolume(u32 flags, float value) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].output.volume = value; } } }
// 0x1101e70 _ZN2nn3atk6detail6driver17StreamSoundPlayer11SetTrackMixEjjRKNS0_12MixParameterE
void StreamSoundPlayer::SetTrackMix(u32 flags, u32 channel, const MixParameter& mix) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { for (int n = 0; n < 6; n++) { tracks[i].output.mix[channel].front[n] = mix.front[n]; } } } }
// 0x1101ef0 _ZN2nn3atk6detail6driver17StreamSoundPlayer11SetTrackPanEjf
void StreamSoundPlayer::SetTrackPan(u32 flags, float value) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].output.pan = value; } } }
// 0x1101f40 _ZN2nn3atk6detail6driver17StreamSoundPlayer19SetTrackSurroundPanEjf
void StreamSoundPlayer::SetTrackSurroundPan(u32 flags, float value) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].output.surroundPan = value; } } }
// 0x1101f90 _ZN2nn3atk6detail6driver17StreamSoundPlayer16SetTrackMainSendEjf
void StreamSoundPlayer::SetTrackMainSend(u32 flags, float value) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].output.sends[0] = value; } } }
// 0x1101fe0 _ZN2nn3atk6detail6driver17StreamSoundPlayer14SetTrackFxSendEjif
void StreamSoundPlayer::SetTrackFxSend(u32 flags, int bus, float value) { for (int i = 0; i < trackCount && flags != 0; i++, flags >>= 1) { if (flags & 1) { tracks[i].output.sends[bus + 1] = value; } } }
// 0x1102040 _ZN2nn3atk6detail6driver17StreamSoundPlayer24OnUpdateFrameSoundThreadEj
void StreamSoundPlayer::OnUpdateFrameSoundThread(u32) { Update(); }
// 0x1102050 _ZN2nn3atk6detail6driver17StreamSoundPlayer42OnUpdateFrameSoundThreadWithAudioFrequencyEj
void StreamSoundPlayer::OnUpdateFrameSoundThreadWithAudioFrequency(u32) { if (updateType == 0) { Update(); } }
// 0x1102070 _ZN2nn3atk6detail6driver17StreamSoundPlayer21OnShutdownSoundThreadEv
void StreamSoundPlayer::OnShutdownSoundThread() { Stop(); }
} } } }
