// nn::atk::SoundArchivePlayer. The names follow older sound libraries of the same family, the helper functions are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchivePlayer.h"
#include "sdk/atk_Command.h"
namespace nn { namespace os { Tick GetSystemTick(); TimeSpan ConvertToTimeSpan(Tick tick); } namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); } }
namespace nn { namespace atk {
namespace detail {
namespace driver { class DoubleBuffer { public: struct Half { Half() : count(0) {} u8 data[0x300]; std::atomic<int> count; }; DoubleBuffer() : current(&halves[0]) {} void Swap(); void ClearBack(); Half halves[2]; Half* current; }; }   // 0x110b230, 0x110b270
class SoundSystemLog : public driver::DoubleBuffer { public: __attribute__((noinline)) static SoundSystemLog& GetInstance() { static SoundSystemLog instance; return instance; } };   // the game keeps GetInstance as a function of its own
}
namespace {
enum { BufferAlignment = 4096, SoundAlignment = 64, UserParamAlignment = 4 };
inline size_t RoundUp(size_t value, size_t alignment) { return (value + alignment - 1) & ~(alignment - 1); }
inline bool IsAligned(const void* p, size_t alignment) { return (reinterpret_cast<uintptr_t>(p) & (alignment - 1)) == 0; }
inline void* Add(void* p, size_t n) { return static_cast<char*>(p) + n; }
inline OutputReceiver* GetOutputReceiver(const detail::StartInfoReader& reader, OutputReceiver* defaultReceiver) {
    detail::driver::HardwareManager& hardware = detail::driver::HardwareManager().GetInstance();
    if (hardware.extraSubMixes) { return hardware.GetSubMixReceiver(reader.subMixIndex); } OutputReceiver* receiver = reader.outputReceiver; if (receiver == nullptr) { receiver = defaultReceiver == nullptr ? hardware.GetFinalMix() : defaultReceiver; } return receiver;
}
// The hooks answer for the sound of a tool, not for the others.
inline void DisableHooks(detail::SoundArchivePlayerHook*& hook, const SoundArchive* archive) { archive->GetParametersHook()->SetEnabled(false); hook->SetEnabled(false); }
// The game writes the flag to memory and reads it again at once, and tests only its lowest bit: the name and the volatile access are ours.
struct HookFlag { bool value; HookFlag(bool b) : value(b) {} operator bool() const volatile { return *reinterpret_cast<const volatile u8*>(&value) & 1; } void operator=(bool b) { *reinterpret_cast<volatile bool*>(&value) = b; } };
inline void EndHooks(detail::SoundArchivePlayerHook*& hook, const SoundArchive* archive, const HookFlag& isDisabled) { if (isDisabled) { archive->GetParametersHook()->SetEnabled(true); hook->SetEnabled(true); } if (hook != nullptr) { hook->Unlock(); } }
inline s64 Distance(const void* from, const void* to) { return static_cast<const char*>(to) - static_cast<const char*>(from); }
inline size_t GetPlayerSize(const OutputBusMixSettings& settings) { const size_t n = OutputBusMix::GetRequiredMemorySize(settings); return n == 0 ? sizeof(SoundPlayer) : sizeof(SoundPlayer) + sizeof(OutputBusMix) + n; }
}
// 0x10e3130 _ZN2nn3atk18SoundArchivePlayerC2Ev
SoundArchivePlayer::SoundArchivePlayer() : playerCount(0), players(nullptr), userParamSize(0), addonArchiveCount(0), addonArchives(nullptr), p2c8(nullptr), isStreamPoolAttached(false), isHeapPoolAttached(false), hook(nullptr), isWarningLogEnabled(false), isInitialized(false), isAdvancedWaveSoundEnabled(false), defaultOutputReceiver(nullptr) {}
// 0x10e31b0 _ZN2nn3atk18SoundArchivePlayerD2Ev
SoundArchivePlayer::~SoundArchivePlayer() {}
// 0x10e3270 _ZN2nn3atk18SoundArchivePlayer10InitializeERKNS1_15InitializeParamE
bool SoundArchivePlayer::Initialize(const InitializeParam& param) {
    if (isInitialized || !SoundSystem::IsInitialized()) { return false; }
    void* setupBuffer = param.setupBuffer; size_t setupBufferSize = param.setupBufferSize; void* poolBuffer; size_t poolSize;
    if (param.isPoolInSetupBuffer) {
        poolBuffer = setupBuffer; poolSize = 0;
        SoundArchive::SoundArchivePlayerInfo info;
        if (param.archive->ReadSoundArchivePlayerInfo(&info)) { poolSize = RoundUp(detail::StreamSoundRuntime::GetRequiredPoolSize(info.streamSoundCount), BufferAlignment); }
        if (poolSize != 0) { setupBuffer = Add(setupBuffer, poolSize); setupBufferSize -= poolSize; SoundSystem::AttachMemoryPool(&streamPool, poolBuffer, poolSize); isStreamPoolAttached = true; }
    }
    else { poolBuffer = param.poolBuffer; poolSize = param.poolSize; }
    if (!SetupMemory(param.archive, setupBuffer, setupBufferSize, param.userParamSizePerSound, param.addonArchiveCount, poolBuffer, poolSize)) { return false; }
    if (!streamSounds.SetupStreamBuffer(param.archive, param.streamBuffer, param.streamBufferSize)) { return false; }
    archiveManager.Initialize(param.archive, param.dataManager); p2c8 = nullptr; sequenceSounds.archiveManager = &archiveManager;
    if (param.streamCacheBuffer != nullptr) { if (!streamSounds.SetupCacheBuffer(param.archive, param.streamCacheBuffer, param.streamCacheSize)) { return false; } }
    isInitialized = true; return true;
}
// 0x10e33b0 _ZN2nn3atk18SoundArchivePlayer8FinalizeEv
void SoundArchivePlayer::Finalize() {
    if (!isInitialized) { return; }
    for (u32 i = 0; i < playerCount; i++) { players[i].StopAllSound(0); }
    detail::DriverCommand& command = detail::DriverCommand::GetInstance(); const u32 tag = command.Flush(true, true); command.WaitCommandReply(tag);
    addonArchives = nullptr; addonArchiveCount = 0; playerCount = 0; players = nullptr; archiveManager.Finalize(); sequenceSounds.Finalize();
    if (isAdvancedWaveSoundEnabled) { advancedWaveSounds.Finalize(); } else { waveSounds.Finalize(); }
    streamSounds.Finalize();
    if (isStreamPoolAttached) { SoundSystem::DetachMemoryPool(&streamPool); isStreamPoolAttached = false; }
    if (isHeapPoolAttached) { SoundSystem::DetachMemoryPool(&heapPool); isHeapPoolAttached = false; }
    defaultOutputReceiver = nullptr; isInitialized = false;
}
// 0x10e34d0 _ZN2nn3atk18SoundArchivePlayer21GetRequiredMemorySizeEPKNS0_12SoundArchiveEmi
size_t SoundArchivePlayer::GetRequiredMemorySize(const SoundArchive* archive, size_t userParamSizePerSound, int addonArchiveCount) {
    size_t size = 0;
    {
        OutputBusMixSettings settings = detail::GetOutputBusMixSettings(); settings.isMixUsed = false; settings.isVolumeUsed = false; const u32 count = archive->GetPlayerCount(); size += RoundUp(count * GetPlayerSize(settings), BufferAlignment);
        for (u32 i = 0; i < count; i++) {
            SoundArchive::PlayerInfo info = {};
            if (archive->ReadPlayerInfo(&info, i | 0x4000000)) { if (info.playerHeapSize != 0) { for (int j = 0; j < info.playableSoundCount; j++) { size += (info.playerHeapSize + BufferAlignment - 1) & ~static_cast<u32>(BufferAlignment - 1); size += RoundUp(sizeof(detail::PlayerHeap), BufferAlignment); } } }
        }
    }
    SoundArchive::SoundArchivePlayerInfo info;
    if (archive->ReadSoundArchivePlayerInfo(&info)) {
        size += detail::StreamSoundRuntime::GetRequiredMemorySize(info, SoundAlignment); const bool isAdvanced = info.isAdvancedWaveSoundEnabled; size += detail::SequenceSoundRuntime::GetRequiredMemorySize(info, SoundAlignment);
        if (isAdvanced) { size += detail::AdvancedWaveSoundRuntime::GetRequiredMemorySize(info, SoundAlignment); } else { size += detail::WaveSoundRuntime::GetRequiredMemorySize(info, SoundAlignment); }
        size += detail::SequenceSoundRuntime::GetRequiredTrackMemorySize(info, SoundAlignment);
    }
    if (addonArchiveCount > 0) { size += RoundUp(sizeof(detail::AddonSoundArchiveContainer) * addonArchiveCount, SoundAlignment); }
    if (userParamSizePerSound != 0) { const u32 count = info.sequenceSoundCount + info.waveSoundCount + info.streamSoundCount; size += RoundUp(userParamSizePerSound, UserParamAlignment) * count; }
    return size;
}
inline bool SoundArchivePlayer::SetupAddonArchives(int count, void** buffer, const void* end) {
    void* begin = *buffer; if (!IsAligned(begin, SoundAlignment)) { return false; }
    void* next = Add(begin, RoundUp(sizeof(detail::AddonSoundArchiveContainer) * count, SoundAlignment)); if (Distance(end, next) > 0) { return false; }
    *buffer = next; addonArchives = static_cast<detail::AddonSoundArchiveContainer*>(begin); addonArchiveCount = count;
    for (int i = 0; i < addonArchiveCount; i++) { new (&addonArchives[i]) detail::AddonSoundArchiveContainer(); }
    return true;
}
inline bool SoundArchivePlayer::SetupUserParam(void** buffer, const void* end, size_t userParamSizePerSound, const SoundArchive::SoundArchivePlayerInfo& info) {
    void* begin = *buffer; if (!IsAligned(begin, SoundAlignment)) { return false; }
    const size_t count = static_cast<size_t>(info.sequenceSoundCount) + info.waveSoundCount + info.streamSoundCount; const size_t size = RoundUp(userParamSizePerSound, UserParamAlignment); void* next = Add(begin, count * size); void* p = begin; *buffer = next;
    if (isAdvancedWaveSoundEnabled) { advancedWaveSounds.SetupUserParam(&p, size); } else { waveSounds.SetupUserParam(&p, size); }
    sequenceSounds.SetupUserParam(&p, size); streamSounds.SetupUserParam(&p, size); userParamSize = size;
    return Distance(end, p) <= 0;
}
// OPEN 0x10e3680 _ZN2nn3atk18SoundArchivePlayer11SetupMemoryEPKNS0_12SoundArchiveEPvmmiS5_m: two factors of one product change places
bool SoundArchivePlayer::SetupMemory(const SoundArchive* archive, void* buffer, size_t size, size_t userParamSizePerSound, int addonCount, void* poolBuffer, size_t poolSize) {
    if (!IsAligned(buffer, BufferAlignment)) { return false; }
    void* p = buffer; const void* end = Add(buffer, size);
    if (!SetupSoundPlayer(archive, &p, end)) { return false; }
    SoundArchive::SoundArchivePlayerInfo info;
    if (archive->ReadSoundArchivePlayerInfo(&info)) {
        if (!streamSounds.Initialize(info.streamSoundCount, &p, end, poolBuffer, poolSize)) { return false; }
        isAdvancedWaveSoundEnabled = info.isAdvancedWaveSoundEnabled;
        if (!sequenceSounds.Initialize(info.sequenceSoundCount, &p, end)) { return false; }
        if (isAdvancedWaveSoundEnabled) { if (!advancedWaveSounds.Initialize(info.waveSoundCount, &p, end)) { return false; } } else { if (!waveSounds.Initialize(info.waveSoundCount, &p, end)) { return false; } }
        if (!sequenceSounds.SetupTrack(info.sequenceTrackCount, &p, end)) { return false; }
    }
    if (addonCount > 0) { if (!SetupAddonArchives(addonCount, &p, end)) { return false; } }
    if (userParamSizePerSound != 0) { if (!SetupUserParam(&p, end, userParamSizePerSound, info)) { return false; } }
    return true;
}
inline detail::PlayerHeap* SoundArchivePlayer::CreatePlayerHeap(void** buffer, const void* end, size_t heapSize) {
    void* p = *buffer; if (!IsAligned(p, BufferAlignment)) { return nullptr; }
    void* next = reinterpret_cast<void*>(RoundUp(reinterpret_cast<uintptr_t>(p) + sizeof(detail::PlayerHeap), BufferAlignment)); if (Distance(end, next) > 0) { return nullptr; }
    *buffer = next; detail::PlayerHeap* heap = new (p) detail::PlayerHeap();
    void* heapBuffer = *buffer; next = Add(heapBuffer, RoundUp(heapSize, BufferAlignment)); if (Distance(end, next) > 0) { return nullptr; }
    *buffer = next; if (!heap->Create(heapBuffer, heapSize)) { return nullptr; } return heap;
}
// 0x10e38c0 _ZN2nn3atk18SoundArchivePlayer16SetupSoundPlayerEPKNS0_12SoundArchiveEPPvPKv
bool SoundArchivePlayer::SetupSoundPlayer(const SoundArchive* archive, void** buffer, const void* end) {
    if (!IsAligned(*buffer, BufferAlignment)) { return false; }
    OutputBusMixSettings settings = detail::GetOutputBusMixSettings(); settings.isMixUsed = false; settings.isVolumeUsed = false; const size_t mixSize = OutputBusMix::GetRequiredMemorySize(settings); const size_t mixObjectSize = mixSize != 0 ? sizeof(OutputBusMix) : 0;
    const u32 count = archive->GetPlayerCount(); const size_t size = RoundUp(count * GetPlayerSize(settings), BufferAlignment);
    void* begin = *buffer; void* heapBegin = Add(begin, size); if (Distance(end, heapBegin) > 0) { return false; }
    *buffer = heapBegin; players = static_cast<SoundPlayer*>(begin); playerCount = count;
    SoundPlayer* player = static_cast<SoundPlayer*>(begin); void* mixBuffer = Add(begin, sizeof(SoundPlayer) * count);
    for (u32 i = 0; i < count; i++) {
        OutputBusMix* mix = nullptr;
        if (mixSize != 0) { mix = new (mixBuffer) OutputBusMix(); mixBuffer = Add(mixBuffer, mixObjectSize); mix->Initialize(mixBuffer, mixSize, settings); mixBuffer = Add(mixBuffer, mixSize); }
        player->Initialize(mix);
        SoundArchive::PlayerInfo info = {};
        if (archive->ReadPlayerInfo(&info, i | 0x4000000)) {
            player->SetPlayableSoundCount(info.playableSoundCount);
            if (info.playerHeapSize != 0) {
                for (int j = 0; j < info.playableSoundCount; j++) { detail::PlayerHeap* heap = CreatePlayerHeap(buffer, end, info.playerHeapSize); if (heap == nullptr) { return false; } player->AppendPlayerHeap(heap); }
                player->SetPlayableSoundLimit(info.playableSoundCount);
            }
        }
        player++;
    }
    const size_t heapSize = Distance(heapBegin, *buffer); if (heapSize != 0) { SoundSystem::AttachMemoryPool(&heapPool, heapBegin, heapSize); isHeapPoolAttached = true; }
    return true;
}
// 0x10e3c20 _ZN2nn3atk18SoundArchivePlayer6UpdateEv
void SoundArchivePlayer::Update() {
    detail::SoundSystemLog::GetInstance().Swap(); if (isWarningLogEnabled) { detail::SoundSystemLog::GetInstance().ClearBack(); }
    for (u32 i = 0; i < playerCount; i++) { const u32 index = i & 0xffffff; (players + index)->Update(); }
    sequenceSounds.Update(); if (isAdvancedWaveSoundEnabled) { advancedWaveSounds.Update(); } else { waveSounds.Update(); } streamSounds.Update();
    detail::DriverCommand& command = detail::DriverCommand::GetInstance(); command.ProcessCommandReply(); command.Flush(false, false);
}
// 0x10e3cd0 _ZN2nn3atk6detail14SoundSystemLog11GetInstanceEv
// OPEN 0x10e3d90 _ZN2nn3atk18SoundArchivePlayer14SetupSoundImplEPNS0_11SoundHandleEjPKNS0_6detail10BasicSound11AmbientInfoEPNS0_10SoundActorEbPKcPKNS0_14SoundStartable9StartInfoE: the order of the two first tests (hook, label) and the registers of the four kinds of sounds in the switch
SoundStartable::StartResult SoundArchivePlayer::SetupSoundImpl(SoundHandle* handle, u32 id, const detail::BasicSound::AmbientInfo* ambientInfo, SoundActor* actor, bool isHold, const char* archiveName, const StartInfo* startInfo) {
    archiveManager.ChangeTargetArchive(archiveName); const detail::SoundArchiveSnapshot archives = archiveManager.GetSnapshot(); const SoundArchive* archive = archives.archive;
    if (!archiveManager.IsAvailable()) { return StartResult(0xc); }
    if (handle->IsAttachedSound()) { handle->DetachSound(); }
    const char* label = archive->GetItemLabel(id); HookFlag isHookDisabled(false);   // the game writes it and reads it again at once
    SoundArchive::SoundInfo soundInfo; detail::BasicSound* sound = nullptr; detail::ExternalSoundPlayer* actorPlayer = nullptr; StartResult result(0);
    SoundArchive::SoundType type;
    if (hook != nullptr && label != nullptr && hook->IsEnabled()) {
        hook->Lock();
        if (hook->IsTargetSound(label)) {
            type = archive->GetParametersHook()->ReadSoundType(label); if (archiveName != nullptr) { id = archive->GetParametersHook()->ReadItemId(label); }
            if (type == SoundArchive::SoundType_Sequence) { isHookDisabled = !hook->HasReplacement(label, detail::SequenceSoundDataTypeName, detail::SequenceSoundFileTypeName); }
            else if (type == SoundArchive::SoundType_Stream) { isHookDisabled = false; }
            else if (type == SoundArchive::SoundType_Wave) { isHookDisabled = !hook->HasReplacement(label, detail::WaveSoundDataTypeName, detail::WaveSoundFileTypeName); }
            if (isHookDisabled) { DisableHooks(hook, archive); }
        }
        else { DisableHooks(hook, archive); isHookDisabled = true; type = archive->GetSoundType(id); }
    }
    else { if (id == 0xffffffff) { return StartResult(2); } type = archive->GetSoundType(id); }
    if (!archive->ReadSoundInfo(&soundInfo, id)) { EndHooks(hook, archive, isHookDisabled); return StartResult(3); }
    detail::StartInfoReader reader(soundInfo); reader.Read(startInfo);
    OutputReceiver* receiver = GetOutputReceiver(reader, defaultOutputReceiver);
    if (soundInfo.singlePlayType != 0) { const StartResult checkResult = CheckSinglePlay(soundInfo, id, GetSoundPlayer(reader.playerId)); if (!checkResult.IsSuccess()) { EndHooks(hook, archive, isHookDisabled); return checkResult; } }
    const int priority = reader.playerPriority - (isHold ? 1 : 0); const int ambientPriority = ambientInfo != nullptr ? detail::BasicSound::GetAmbientPriority(*ambientInfo, id) : 0; const int playerPriority = detail::ClampPriority(priority + ambientPriority);
    if (actor != nullptr) { actorPlayer = actor->GetPlayer(reader.actorPlayerId); if (actorPlayer == nullptr) { EndHooks(hook, archive, isHookDisabled); return StartResult(0xf); } }
    u32 playerId = reader.playerId;
    if (hook == nullptr || !hook->IsEnabled()) { if (archive->IsAddon()) { const char* playerLabel = archive->GetItemLabel(soundInfo.playerId); playerId = archives.mainArchive->GetItemId(playerLabel); } }
    if (playerId == 0xffffffff) { EndHooks(hook, archive, isHookDisabled); return StartResult(0xf); }
    SoundPlayer& player = GetSoundPlayer(playerId);
    if (!player.CanPlaySound(playerPriority)) { EndHooks(hook, archive, isHookDisabled); return StartResult(1); }
    if (actorPlayer != nullptr && !actorPlayer->CanPlaySound(playerPriority)) { EndHooks(hook, archive, isHookDisabled); return StartResult(1); }
    detail::SequenceSound* sequenceSound = nullptr; detail::StreamSound* streamSound = nullptr; detail::AdvancedWaveSound* advancedWaveSound = nullptr; detail::WaveSound* waveSound = nullptr;
    switch (type) {
    case SoundArchive::SoundType_Sequence: { detail::SequenceSound* p = sequenceSounds.AllocSound(id, priority, ambientPriority, ambientInfo, receiver); if (p == nullptr) { detail::IsWarningEnabled(1); EndHooks(hook, archive, isHookDisabled); return StartResult(0xe); } sound = reinterpret_cast<detail::BasicSound*>(p); sequenceSound = p; } break;
    case SoundArchive::SoundType_Stream: { detail::StreamSound* p = streamSounds.AllocSound(id, priority, ambientPriority, ambientInfo, receiver); if (p == nullptr) { detail::IsWarningEnabled(2); EndHooks(hook, archive, isHookDisabled); return StartResult(0xe); } sound = reinterpret_cast<detail::BasicSound*>(p); streamSound = p; } break;
    case SoundArchive::SoundType_Wave:
        if (isAdvancedWaveSoundEnabled) { { detail::AdvancedWaveSound* p = advancedWaveSounds.AllocSound(id, priority, ambientPriority, ambientInfo, receiver); if (p == nullptr) { detail::IsWarningEnabled(3); EndHooks(hook, archive, isHookDisabled); return StartResult(0xe); } sound = reinterpret_cast<detail::BasicSound*>(p); advancedWaveSound = p; } }
        else { { detail::WaveSound* p = waveSounds.AllocSound(id, priority, ambientPriority, ambientInfo, receiver); if (p == nullptr) { detail::IsWarningEnabled(3); EndHooks(hook, archive, isHookDisabled); return StartResult(0xe); } sound = p; waveSound = p; } }
        break;
    default: EndHooks(hook, archive, isHookDisabled); return StartResult(3);
    }
    if (!player.AppendSound(sound)) { sound->Finalize(); EndHooks(hook, archive, isHookDisabled); return StartResult(0xff); }
    if (startInfo != nullptr && (startInfo->enableFlag & StartInfo::EnableFlagBit_SoundStopCallback)) { sound->soundStopCallback = startInfo->soundStopCallback; }
    sound->SetOutputLineFromPlayer();
    switch (type) {
    case SoundArchive::SoundType_Sequence: result = sequenceSounds.SetupSound(archives, id, sequenceSound, &soundInfo, reader); if (!result.IsSuccess()) { reinterpret_cast<detail::BasicSound*>(sequenceSound)->Finalize(); EndHooks(hook, archive, isHookDisabled); return result; } break;
    case SoundArchive::SoundType_Stream: result = streamSounds.SetupSound(archive, archives.dataManager, id, streamSound, &soundInfo, reader); if (!result.IsSuccess()) { reinterpret_cast<detail::BasicSound*>(streamSound)->Finalize(); EndHooks(hook, archive, isHookDisabled); return result; } break;
    case SoundArchive::SoundType_Wave:
        if (isAdvancedWaveSoundEnabled) { result = advancedWaveSounds.SetupSound(archive, archives.dataManager, id, advancedWaveSound, &soundInfo, reader); if (!result.IsSuccess()) { EndHooks(hook, archive, isHookDisabled); return result; } }
        else { result = reinterpret_cast<const StartResult&>(static_cast<const detail::SetupResult&>(waveSounds.SetupSound(archive, archives.dataManager, id, waveSound, &soundInfo, reader))); if (!result.IsSuccess()) { waveSound->Finalize(); EndHooks(hook, archive, isHookDisabled); return result; } }
        break;
    default: sound->Finalize(); EndHooks(hook, archive, isHookDisabled); return StartResult(3);
    }
    EndHooks(hook, archive, isHookDisabled);
    sound->SetInitialVolume(soundInfo.volume / 127.0f); sound->SetPanMode(soundInfo.panMode); sound->SetPanCurve(soundInfo.panCurve);
    if (actorPlayer != nullptr) { if (!actorPlayer->AppendSound(sound)) { sound->Finalize(); return StartResult(0xff); } }
    if (actor != nullptr) { sound->AttachSoundActor(actor); }
    if (isHold) { sound->SetPlayerPriority(reader.playerPriority); }
    sound->SetSoundArchive(archive); sound->SetStartTick(os::GetSystemTick().value); handle->AttachSound(sound); return StartResult(0);
}
// 0x10e4750 _ZN2nn3atk18SoundArchivePlayer15CheckSinglePlayERKNS0_12SoundArchive9SoundInfoEjRNS0_11SoundPlayerE
SoundStartable::StartResult SoundArchivePlayer::CheckSinglePlay(const SoundArchive::SoundInfo& info, u32 id, SoundPlayer& soundPlayer) {
    const os::Tick now = os::GetSystemTick(); TimeSpan duration = TimeSpan::FromMilliSeconds(info.singlePlayDuration);
bool isOk = true;
    switch (info.singlePlayType) {
    case 0: break;
    case 1: duration = TimeSpan::FromMilliSeconds(365ll * 24 * 60 * 60 * 1000);   // and on
    case 2: {
        u8 isFound = 0; os::Tick startTick = {};
        for (SoundPlayer::SoundList::iterator it = soundPlayer.sounds.begin(); it != soundPlayer.sounds.end();) { SoundPlayer::SoundList::iterator current = it++; SoundHandle handle; handle.AttachSoundAsTemporaryHandle(&*current); if (handle.GetId() == id) { startTick.value = handle.sound->startTick; isFound = 1; } }
        if (isFound != 0) { os::Tick passed = { now.value - startTick.value }; if (os::ConvertToTimeSpan(passed) < duration) { isOk = false; } }
        break;
    }
    case 3: duration = TimeSpan::FromMilliSeconds(365ll * 24 * 60 * 60 * 1000);   // and on
    case 4:
        for (SoundPlayer::SoundList::iterator it = soundPlayer.sounds.begin(); it != soundPlayer.sounds.end();) { SoundPlayer::SoundList::iterator current = it++; SoundHandle handle; handle.AttachSoundAsTemporaryHandle(&*current); if (handle.GetId() == id) { os::Tick passed = { static_cast<s64>(now.value - handle.sound->startTick) }; if (os::ConvertToTimeSpan(passed) < duration) { handle.Stop(0); } } }
        break;
    default: nn::detail::UnexpectedDefaultImpl("", "", 0);
    }
    if (!isOk) { return StartResult(4); } return StartResult(0);
}
} }
