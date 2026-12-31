// nn::atk::detail::StreamSoundRuntime: owns all the stream sounds, their loaders and the stream buffer, and collects what a stream sound starts with.
// The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchivePlayer.h"
#include "sdk/atk_SoundDataManager.h"
#include "sdk/atk_Effect.h"
namespace nn { namespace atk { namespace detail {
extern const char StreamSoundDataTypeName[], StreamSoundPrefetchFileTypeName[];   // 0x1c94378, 0x1c94380, names are ours
// 0x11051e0 _ZN2nn3atk6detail18StreamSoundRuntimeC2Ev
StreamSoundRuntime::StreamSoundRuntime() : hook(nullptr), streamBufferTimes(5) {}
// 0x1105230 _ZN2nn3atk6detail18StreamSoundRuntimeD2Ev
StreamSoundRuntime::~StreamSoundRuntime() {}
inline void StreamSoundRuntime::CreateLoaders(char* p, size_t loaderSize) { driver::StreamSoundLoader* loader = reinterpret_cast<driver::StreamSoundLoader*>(p); const int count = static_cast<int>(loaderSize / sizeof(driver::StreamSoundLoader)); for (int i = 0; i < count; ++i) { loaders.freeList.push_back(*new (loader) driver::StreamSoundLoader()); ++loader; } loaders.buffer = reinterpret_cast<driver::StreamSoundLoader*>(p); loaders.size = loaderSize; }
// 0x1105240 _ZN2nn3atk6detail18StreamSoundRuntime10InitializeEiPPvPKvS3_m
bool StreamSoundRuntime::Initialize(int soundCount, void** pointer, const void* end, void* soundBuffer, size_t) {
    if ((reinterpret_cast<uintptr_t>(soundBuffer) & 63) != 0) { return false; }
    const size_t size = GetRequiredPoolSize(soundCount); sounds.Create(soundBuffer, size, GetOutputBusMixSettings());
    if ((reinterpret_cast<uintptr_t>(*pointer) & 63) != 0) { return false; }
    char* const p = static_cast<char*>(*pointer); const size_t loaderSize = sizeof(driver::StreamSoundLoader) * soundCount; char* const next = p + loaderSize; if (next - static_cast<const char*>(end) > 0) { return false; }
    CreateLoaders(p, loaderSize); *pointer = next;
    for (StreamSoundInstanceManager::SoundList::iterator it = sounds.freeList.begin(); it != sounds.freeList.end(); ++it) { (*it).player.SetLoaderManager(&loaders); }
    driver::SoundThread::GetInstance().RegisterSoundFrameCallback(&loaders); return true;
}
// 0x11053d0 _ZN2nn3atk6detail18StreamSoundRuntime19GetRequiredPoolSizeEi
size_t StreamSoundRuntime::GetRequiredPoolSize(int soundCount) { return (StreamSoundInstanceManager::GetObjectSize(GetOutputBusMixSettings()) * soundCount + 63) & ~static_cast<size_t>(63); }
// 0x1105430 _ZN2nn3atk6detail20SoundInstanceManagerINS1_11StreamSoundEE6CreateEPvmRKNS0_20OutputBusMixSettingsE
// 0x11059f0 _ZN2nn3atk6detail20SoundInstanceManagerINS1_11StreamSoundEE16SortPriorityListEv
// 0x11067f0 _ZN2nn3atk6detail20SoundInstanceManagerINS1_11StreamSoundEE5AllocEiiPv
template class SoundInstanceManager<StreamSound>;
inline size_t GetStreamChannelCount(const SoundArchive* archive) { SoundArchive::SoundArchivePlayerInfo info; return archive->ReadSoundArchivePlayerInfo(&info) ? info.streamChannelCount : 0; }
inline size_t GetStreamSoundCount(const SoundArchive* archive) { SoundArchive::SoundArchivePlayerInfo info; return archive->ReadSoundArchivePlayerInfo(&info) ? info.streamSoundCount : 0; }
// 0x11055a0 _ZN2nn3atk6detail18StreamSoundRuntime17SetupStreamBufferEPKNS0_12SoundArchiveEPvm
bool StreamSoundRuntime::SetupStreamBuffer(const SoundArchive* archive, void* buffer, size_t size) {
    GetRequiredStreamBufferSize(archive); GetRequiredStreamBufferSize(archive);
    if (GetRequiredStreamBufferSize(archive) > size) { return false; } pool.Initialize(buffer, size, GetStreamChannelCount(archive)); return true;
}
// 0x1105660 _ZNK2nn3atk6detail18StreamSoundRuntime27GetRequiredStreamBufferSizeEPKNS0_12SoundArchiveE
size_t StreamSoundRuntime::GetRequiredStreamBufferSize(const SoundArchive* archive) const { SoundArchive::SoundArchivePlayerInfo info; size_t count = 0; if (archive->ReadSoundArchivePlayerInfo(&info)) { count = info.streamChannelCount; } return static_cast<size_t>(streamBufferTimes) * 0x2900 * count; }
// 0x11056b0 _ZN2nn3atk6detail18StreamSoundRuntime16SetupCacheBufferEPKNS0_12SoundArchiveEPvm
bool StreamSoundRuntime::SetupCacheBuffer(const SoundArchive* archive, void* buffer, size_t size) {
    SoundArchive::SoundArchivePlayerInfo info; if (!archive->ReadSoundArchivePlayerInfo(&info)) { return false; }
    char* p = static_cast<char*>(buffer); for (StreamSoundInstanceManager::SoundList::iterator it = sounds.freeList.begin(); it != sounds.freeList.end(); ++it) { const size_t n = size / info.streamSoundCount; (*it).cacheBuffer = p; (*it).cacheSize = n; p += n; }
    return true;
}
// 0x1105730 _ZN2nn3atk6detail18StreamSoundRuntime8FinalizeEv
void StreamSoundRuntime::Finalize() { pool.Finalize(); sounds.Destroy(); loaders.Destroy(); driver::SoundThread::GetInstance().UnregisterSoundFrameCallback(&loaders); }
// OPEN 0x11058f0 _ZN2nn3atk6detail18StreamSoundRuntime21GetRequiredMemorySizeERKNS0_12SoundArchive22SoundArchivePlayerInfoEi: order of one addition, 1 of 32 words
size_t StreamSoundRuntime::GetRequiredMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, int alignment) {
    const int count = info.streamSoundCount; const OutputBusMixSettings settings = GetOutputBusMixSettings();
    return util::AlignUp(StreamSoundInstanceManager::GetObjectSize(settings) * count, 0x1000) + ((sizeof(driver::StreamSoundLoader) * info.streamSoundCount + alignment - 1) & -static_cast<s64>(alignment));
}
// 0x1105970 _ZN2nn3atk6detail18StreamSoundRuntime20GetRequiredCacheSizeEPKNS0_12SoundArchiveEm
size_t StreamSoundRuntime::GetRequiredCacheSize(const SoundArchive* archive, size_t size) { return GetStreamSoundCount(archive) * size; }
// 0x11059b0 _ZN2nn3atk6detail18StreamSoundRuntime14SetupUserParamEPPvm
void StreamSoundRuntime::SetupUserParam(void** buffer, size_t size) {
    char* p = static_cast<char*>(*buffer); for (StreamSoundInstanceManager::SoundList::iterator it = sounds.freeList.begin(); it != sounds.freeList.end(); ++it) { (*it).userParam = p; (*it).userParamSize = size; p += size; } *buffer = p;
}
// 0x11059e0 _ZN2nn3atk6detail18StreamSoundRuntime6UpdateEv
void StreamSoundRuntime::Update() { sounds.SortPriorityList(); }
// 0x1106090 _ZN2nn3atk6detail18StreamSoundRuntime10AllocSoundEjiiPKNS1_10BasicSound11AmbientInfoEPNS0_14OutputReceiverE
StreamSound* StreamSoundRuntime::AllocSound(u32 id, int priority, int ambientPriority, const BasicSound::AmbientInfo* ambientInfo, OutputReceiver* receiver) {
    StreamSound* sound = sounds.Alloc(priority, ambientPriority, receiver); if (sound != nullptr) { sound->SetId(id); if (ambientInfo != nullptr) { sound->SetAmbientInfo(*ambientInfo); } } return sound;
}
// 0x11060f0 _ZN2nn3atk6detail18StreamSoundRuntime10SetupSoundEPKNS0_12SoundArchiveEPKNS0_16SoundDataManagerEjPNS1_11StreamSoundEPKNS3_9SoundInfoERKNS1_15StartInfoReaderE
SoundStartable::StartResult StreamSoundRuntime::SetupSound(const SoundArchive* archive, const SoundDataManager* manager, u32 id, StreamSound* sound, const SoundArchive::SoundInfo* info, const StartInfoReader& reader) {
    const SoundStartable::StartInfo::StreamSoundMetaInfo* const metaInfo = reader.streamSoundMetaInfo; const SoundStartable::StartInfo::StreamSoundMetaInfo2* const metaInfo2 = reader.streamSoundMetaInfo2; SoundArchive::StreamSoundInfo streamInfo;
    if (metaInfo != nullptr) { streamInfo = metaInfo->info; } else if (!archive->ReadStreamSoundInfo(&streamInfo, id)) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorInvalidSoundId); }
    SoundArchive::StreamSoundInfo2 loopInfo; const SoundArchive::StreamSoundInfo2* loop = nullptr;
    if (metaInfo2 != nullptr) { loopInfo = metaInfo2->info; loop = &loopInfo; }
    else if (streamInfo.streamFileType == 3) { if (!archive->ReadStreamSoundInfo2(id, &loopInfo)) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorInvalidSoundId); } loop = &loopInfo; }
    {
    driver::StreamSoundPlayer::SetupArg setup;
    switch (streamInfo.streamFileType) { case 1: setup.fileType = 0; break; case 3: setup.fileType = 1; break; default: return SoundStartable::StartResult(SoundStartable::StartResult::ErrorUnknown); }
    switch (streamInfo.decodeMode) { case 0: setup.decodeMode = 0; break; case 1: setup.decodeMode = 1; break; case 2: setup.decodeMode = 2; break; default: return SoundStartable::StartResult(SoundStartable::StartResult::ErrorUnknown); }
    for (int i = 0; i < StreamTrackCount; i++) {
        driver::TrackDataInfo& track = setup.tracks.track[i]; const SoundArchive::StreamTrackInfo& source = streamInfo.trackInfo[i];
        track.volume = source.volume; track.pan = source.pan; track.surroundPan = source.span; track.flags = source.flags; track.mainSend = source.mainSend; for (int n = 0; n < 3; n++) { track.fxSend[n] = source.fxSend[n]; }
        track.lpfFrequency = source.lpfFreq; track.biquadType = source.biquadType; track.biquadValue = source.biquadValue; track.channelCount = source.channelCount; for (int n = 0; n < 2; n++) { track.globalChannelIndex[n] = source.globalChannelIndex[n]; }
    }
    setup.bufferPool = reader.streamSoundInfo != nullptr && reader.streamSoundInfo->bufferPool != nullptr ? reader.streamSoundInfo->bufferPool : &pool;
    setup.allocChannelCount = streamInfo.allocateChannelCount; setup.allocTrackFlag = streamInfo.allocateTrackFlags; setup.isLoop = false; setup.isLoopOverridden = false; setup.loopStart = 0; setup.loopEnd = 0xffffffff; setup.isLoopSkipped = reader.isFlag;
    if (loop != nullptr) { setup.isLoop = loop->isLoop; setup.isLoopOverridden = true; if (loop->isLoop) { setup.loopStart = loop->loopStartFrame; setup.loopEnd = loop->loopEndFrame; } }
    if (reader.loopInfo != nullptr && reader.loopInfo->enableFlag & 1) { setup.isLoop = reader.loopInfo->isLoop; setup.isLoopOverridden = true; }
    setup.pitch = streamInfo.pitch; setup.mainSend = streamInfo.mainSend; for (int i = 0; i < 3; i++) { setup.fxSend[i] = streamInfo.fxSend[i]; }
    sound->Setup(setup);
    }
    int startOffset; driver::StreamSoundPlayer::StartOffsetType type; const int offset = reader.startOffset; switch (reader.startOffsetType) { case 0: type = driver::StreamSoundPlayer::StartOffsetType_Millisecond; startOffset = offset; break; case 1: type = driver::StreamSoundPlayer::StartOffsetType_Sample; startOffset = 0; break; case 2: type = driver::StreamSoundPlayer::StartOffsetType_Sample; startOffset = offset; break; default: type = driver::StreamSoundPlayer::StartOffsetType_Sample; startOffset = 0; break; }
    const SoundStartable::StartInfo::StreamSoundInfo* const startInfo = reader.streamSoundInfo; driver::StreamSoundPlayer::PrepareBaseArg arg;
    if (hook != nullptr) { arg.hook = reinterpret_cast<driver::IFileStreamHook*>(hook); arg.hookArgument = const_cast<char*>(archive->GetItemLabel(sound->id)); }   // the two classes have the same functions
    arg.startOffsetType = type; arg.startOffset = startOffset; arg.delayTime = reader.delayTime; arg.delayCount = reader.delayCount;
    if (startInfo != nullptr) { arg.regionCallback = startInfo->regionCallback; arg.regionCallbackArgument = startInfo->regionCallbackArgument; } else { arg.regionCallback = nullptr; arg.regionCallbackArgument = nullptr; }
    arg.updateType = reader.updateType;
    if (startInfo != nullptr && startInfo->filePath != nullptr) { util::Strlcpy(arg.filePath, startInfo->filePath, StreamFilePathMax); }
    else {
        if (startInfo != nullptr && startInfo->externalData != nullptr) { arg.externalData.address = startInfo->externalData; arg.externalData.size = startInfo->externalDataSize; }
        if (hook == nullptr || !hook->IsEnabled()) {
            SoundArchive::FileInfo fileInfo; if (!archive->ReadFileInfo(info->fileId, &fileInfo)) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorInvalidFileId); }
            if (fileInfo.externalFilePath == nullptr) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorNoExternalFile); }
            char path[StreamFilePathMax]; archive->MakeExternalFilePath(fileInfo.externalFilePath, path, sizeof(path)); util::Strlcpy(arg.filePath, path, StreamFilePathMax);
        }
    }
    const void* prefetchFile = nullptr; if (startInfo != nullptr) { prefetchFile = startInfo->prefetchFile; }
    if (prefetchFile == nullptr && streamInfo.prefetchFileId != SoundArchive::InvalidId) {
        if (hook != nullptr) { const char* const label = archive->GetItemLabel(sound->id); if (label != nullptr) { prefetchFile = hook->GetReplacement(label, StreamSoundDataTypeName, StreamSoundPrefetchFileTypeName, 0); } }
        if (prefetchFile == nullptr) { prefetchFile = manager->GetFileAddress(streamInfo.prefetchFileId); }
    }
    if (prefetchFile != nullptr && arg.startOffset == 0) { sound->PreparePrefetch(prefetchFile, arg); }
    sound->Prepare(arg); return SoundStartable::StartResult(SoundStartable::StartResult::Success);
}
namespace driver {
// 0x1106740 _ZN2nn3atk6detail6driver24StreamSoundLoaderManagerD0Ev
// 0x1106750 _ZN2nn3atk6detail6driver24StreamSoundLoaderManager17OnBeginSoundFrameEv
void StreamSoundLoaderManager::OnBeginSoundFrame() {
    for (LoaderList::iterator it = busyList.begin(); it != busyList.end();) { LoaderList::iterator current = it++; StreamSoundLoader& loader = *current; if (!loader.IsInUse()) { busyList.erase(current); freeList.push_back(loader); } }
}
}
} } }
