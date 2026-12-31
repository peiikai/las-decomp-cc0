// nn::atk::detail::SequenceSoundRuntime: owns all the sequence sounds, their loaders and tracks, and finds the files that a sequence sound needs.
// The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchivePlayer.h"
#include "sdk/atk_SoundDataManager.h"
#include "sdk/atk_Effect.h"
namespace nn { namespace atk { namespace detail {
// 0x10f71a0 _ZN2nn3atk6detail20SequenceSoundRuntimeC2Ev
SequenceSoundRuntime::SequenceSoundRuntime() : trackAllocator(nullptr), mmlTrackAllocator(&mmlParser), noteOnCallback(this), userProcedure(nullptr), userProcedureArgument(nullptr), archiveManager(nullptr), hook(nullptr) {}
// 0x10f7230 _ZN2nn3atk6detail20SequenceSoundRuntimeD2Ev
SequenceSoundRuntime::~SequenceSoundRuntime() { archiveManager = nullptr; }
inline void SequenceSoundRuntime::CreateLoaders(char* next, size_t loaderSize) { const int count = static_cast<int>(loaderSize / sizeof(driver::SequenceSoundLoader)); driver::SequenceSoundLoader* loader = reinterpret_cast<driver::SequenceSoundLoader*>(next); for (int i = 0; i < count; ++i) { driver::SequenceSoundLoader* const p = new (loader) driver::SequenceSoundLoader(); loaders.freeList.push_back(*p); ++loader; } loaders.buffer = reinterpret_cast<driver::SequenceSoundLoader*>(next); loaders.size = loaderSize; }
// 0x10f7240 _ZN2nn3atk6detail20SequenceSoundRuntime10InitializeEiPPvPKv
bool SequenceSoundRuntime::Initialize(int soundCount, void** pointer, const void* end) {
    if ((reinterpret_cast<uintptr_t>(*pointer) & 63) == 0) {
        const OutputBusMixSettings settings = GetOutputBusMixSettings(); const size_t size = (SequenceSoundInstanceManager::GetObjectSize(settings) * soundCount + 63) & ~static_cast<size_t>(63);
        char* const next = static_cast<char*>(*pointer) + size;
        if (next - static_cast<const char*>(end) <= 0) {
            sounds.Create(*pointer, size, settings); *pointer = next;
            const size_t loaderSize = (sizeof(driver::SequenceSoundLoader) * soundCount + 63) & ~static_cast<size_t>(63); char* const last = next + loaderSize;
            if (last - static_cast<const char*>(end) <= 0) {
                CreateLoaders(next, loaderSize); *pointer = last;
                for (SequenceSoundInstanceManager::SoundList::iterator it = sounds.freeList.begin(); it != sounds.freeList.end(); ++it) { (*it).player.SetLoaderManager(&loaders); }
                driver::SoundThread::GetInstance().RegisterSoundFrameCallback(&loaders); trackAllocator = &mmlTrackAllocator; return true;
            }
        }
    }
    return false;
}
// 0x10f7480 _ZN2nn3atk6detail20SoundInstanceManagerINS1_13SequenceSoundEE6CreateEPvmRKNS0_20OutputBusMixSettingsE
// 0x10f91a0 _ZN2nn3atk6detail20SoundInstanceManagerINS1_13SequenceSoundEE5AllocEiiPv
template class SoundInstanceManager<SequenceSound>;
// 0x10f75e0 _ZN2nn3atk6detail20SequenceSoundRuntime8FinalizeEv
void SequenceSoundRuntime::Finalize() { trackAllocator = nullptr; sounds.Destroy(); loaders.Destroy(); driver::SoundThread::GetInstance().UnregisterSoundFrameCallback(&loaders); mmlTrackAllocator.Destroy(); }
// 0x10f7780 _ZN2nn3atk6detail20SequenceSoundRuntime10SetupTrackEiPPvPKv
bool SequenceSoundRuntime::SetupTrack(int trackCount, void** pointer, const void* end) {
    if ((reinterpret_cast<uintptr_t>(*pointer) & 63) != 0) return false;
    const size_t size = (sizeof(driver::MmlSequenceTrack) * trackCount + 63) & ~static_cast<size_t>(63); char* const next = static_cast<char*>(*pointer) + size; if (next - static_cast<const char*>(end) > 0) return false;
    mmlTrackAllocator.Create(*pointer, size); *pointer = next; return true;
}
// 0x10f7800 _ZN2nn3atk6detail20SequenceSoundRuntime14SetupUserParamEPPvm
void SequenceSoundRuntime::SetupUserParam(void** buffer, size_t size) {
    char* p = static_cast<char*>(*buffer); for (SequenceSoundInstanceManager::SoundList::iterator it = sounds.freeList.begin(); it != sounds.freeList.end(); ++it) { (*it).userParam = p; (*it).userParamSize = size; p += size; } *buffer = p;
}
// 0x10f7830 _ZN2nn3atk6detail20SequenceSoundRuntime21GetRequiredMemorySizeERKNS0_12SoundArchive22SoundArchivePlayerInfoEi
size_t SequenceSoundRuntime::GetRequiredMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, int alignment) {
    const int count = info.sequenceSoundCount; const OutputBusMixSettings settings = GetOutputBusMixSettings();
    return ((SequenceSoundInstanceManager::GetObjectSize(settings) * count + alignment - 1) & -static_cast<s64>(alignment)) + ((sizeof(driver::SequenceSoundLoader) * info.sequenceSoundCount + alignment - 1) & -static_cast<s64>(alignment));
}
// 0x10f78b0 _ZN2nn3atk6detail20SequenceSoundRuntime26GetRequiredTrackMemorySizeERKNS0_12SoundArchive22SoundArchivePlayerInfoEi
size_t SequenceSoundRuntime::GetRequiredTrackMemorySize(const SoundArchive::SoundArchivePlayerInfo& info, int alignment) { return (sizeof(driver::MmlSequenceTrack) * info.sequenceTrackCount + alignment - 1) & -static_cast<s64>(alignment); }
// 0x10f7f80 _ZN2nn3atk6detail20SequenceSoundRuntime10AllocSoundEjiiPKNS1_10BasicSound11AmbientInfoEPNS0_14OutputReceiverE
SequenceSound* SequenceSoundRuntime::AllocSound(u32 id, int priority, int ambientPriority, const BasicSound::AmbientInfo* ambientInfo, OutputReceiver* receiver) {
    SequenceSound* sound = sounds.Alloc(priority, ambientPriority, receiver); if (sound != nullptr) { sound->SetId(id); if (ambientInfo != nullptr) { sound->SetAmbientInfo(*ambientInfo); } } return sound;
}
// OPEN 0x10f7fe0 _ZN2nn3atk6detail20SequenceSoundRuntime10SetupSoundERKNS1_20SoundArchiveSnapshotEjPNS1_13SequenceSoundEPKNS0_12SoundArchive9SoundInfoERKNS1_15StartInfoReaderE: 2 words, order of two loads for the call of Setup
SoundStartable::StartResult SequenceSoundRuntime::SetupSound(const SoundArchiveSnapshot& archives, u32 id, SequenceSound* sound, const SoundArchive::SoundInfo* info, const StartInfoReader& reader) {
    SoundArchive::SequenceSoundInfo sequenceInfo; const SoundStartable::StartInfo::SequenceSoundInfo* const startInfo = reader.sequenceSoundInfo;
    if (!archives.archive->ReadSequenceSoundInfo(&sequenceInfo, id)) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorInvalidSoundId); }
    if (startInfo != nullptr) { for (int i = 0; i < 4; i++) { if (startInfo->bankIds[i] != SoundArchive::InvalidId) { sequenceInfo.bankIds[i] = startInfo->bankIds[i]; } } }
LoadData data; data.isPlayerHeapUsed = sound->soundPlayer->heapCount != 0; data.startOffset = sequenceInfo.startOffset; data.allocateTrackFlags = sequenceInfo.allocateTrackFlags;
    { const SoundStartable::StartResult result = SetupSequence(&data, sound, archives.archive, archives.dataManager, info, reader.sequenceSoundInfo); if (!result.IsSuccess()) { return result; } }
    { const SoundStartable::StartResult result = SetupBanks(&data, sound, &sequenceInfo, &archives, reader.sequenceSoundInfo); if (!result.IsSuccess()) { return result; } }
    sound->Setup(trackAllocator, data.allocateTrackFlags, &noteOnCallback, sequenceInfo.channelPriority, sequenceInfo.isReleasePriorityFix, userProcedure, userProcedureArgument);
    const int sequenceOffset = data.startOffset; int offset = 0; driver::SequenceSoundPlayer::StartOffsetType offsetType = driver::SequenceSoundPlayer::StartOffsetType_Tick; const int startOffset = reader.startOffset; 
    if (reader.startOffsetType == 0) { offsetType = driver::SequenceSoundPlayer::StartOffsetType_Millisecond; offset = startOffset; } else if (reader.startOffsetType == 1) { offsetType = driver::SequenceSoundPlayer::StartOffsetType_Tick; offset = startOffset; } else if (reader.startOffsetType == 2) { offsetType = driver::SequenceSoundPlayer::StartOffsetType_Tick; offset = 0; }
    driver::SequenceSoundPlayer::StartInfo playerInfo; playerInfo.sequenceOffset = sequenceOffset; playerInfo.offsetType = offsetType; playerInfo.offset = offset; playerInfo.delayTime = reader.delayTime; playerInfo.delayCount = reader.delayCount; playerInfo.updateType = reader.updateType;
    if (data.isLoadNeeded) {
        const driver::SequenceSoundLoader::LoadInfo loadInfo(archives.archive, archives.dataManager, &data.sequence, data.banks, reinterpret_cast<driver::SlotManager*>(sound->soundPlayer)); sound->Prepare(loadInfo, playerInfo);
    } else {
        driver::SequenceSoundData files; files.sequenceFile = data.sequenceFile; for (int i = 0; i < 4; i++) { files.bankFiles[i] = data.banks[i].address; files.waveArchiveFiles[i] = data.waveArchives[i].address; files.isWaveArchiveIndividual[i] = data.isWaveArchiveIndividual[i]; }
        sound->Prepare(files, playerInfo);
    }
    return SoundStartable::StartResult(SoundStartable::StartResult::Success);
}
// 0x10f8280 _ZN2nn3atk6detail20SequenceSoundRuntime13SetupSequenceEPNS2_8LoadDataEPNS1_13SequenceSoundEPKNS0_12SoundArchiveEPKNS0_16SoundDataManagerEPKNS7_9SoundInfoEPKNS0_14SoundStartable9StartInfo17SequenceSoundInfoE
SoundStartable::StartResult SequenceSoundRuntime::SetupSequence(LoadData* data, SequenceSound* sound, const SoundArchive* archive, const SoundDataManager* manager, const SoundArchive::SoundInfo* info, const SoundStartable::StartInfo::SequenceSoundInfo* startInfo) {
    if (hook != nullptr) { const char* const label = archive->GetItemLabel(sound->id); if (label == nullptr) { data->sequenceFile = nullptr; } else { data->sequenceFile = hook->GetReplacement(label, SequenceSoundDataTypeName, SequenceSoundFileTypeName, 0); } }
    if (data->sequenceFile == nullptr) {
        data->sequenceFile = manager->GetFileAddress(info->fileId);
        if (startInfo != nullptr) {
            if (startInfo->sequenceFile != nullptr) { data->sequenceFile = startInfo->sequenceFile; }
            const SequenceSoundFileReader reader(data->sequenceFile);
            if (startInfo->label != nullptr) {
                if (!reader.GetOffsetByLabel(startInfo->label, &data->startOffset)) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorInvalidSequenceLabel); }
                data->startOffset = driver::MmlParser::ParseAllocateTrack(reader.GetSequenceData(), data->startOffset, &data->allocateTrackFlags);
            }
        }
    }
    data->sequence.itemId = sound->id; data->sequence.address = data->sequenceFile;
    if (data->sequenceFile == nullptr) { if (!data->isPlayerHeapUsed) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorNotSequenceLoaded); } data->isLoadNeeded = true; }
    return SoundStartable::StartResult(SoundStartable::StartResult::Success);
}
// OPEN 0x10f83e0 _ZN2nn3atk6detail20SequenceSoundRuntime10SetupBanksEPNS2_8LoadDataEPNS1_13SequenceSoundEPKNS0_12SoundArchive17SequenceSoundInfoEPKNS1_20SoundArchiveSnapshotEPKNS0_14SoundStartable9StartInfo17SequenceSoundInfoE: 6 branches, the game tests the hook again after a bank that the hook replaced
SoundStartable::StartResult SequenceSoundRuntime::SetupBanks(LoadData* data, SequenceSound* sound, const SoundArchive::SequenceSoundInfo* info, const SoundArchiveSnapshot* archives, const SoundStartable::StartInfo::SequenceSoundInfo* startInfo) {
    if (hook != nullptr) { ReplaceBanks(data, sound, archives->archive); }
    for (int i = 0; i < 4; i++) {
        if (hook != nullptr && data->banks[i].address != nullptr && data->waveArchives[i].address != nullptr) { continue; }
        u32 bankId = startInfo != nullptr ? startInfo->bankIds[i] : info->bankIds[i]; const SoundArchive* archive = archives->archive; const SoundDataManager* manager = archives->dataManager;
        if (bankId != SoundArchive::InvalidId && archive->IsAddon()) { const char* const label = archive->GetItemLabel(bankId); const u32 mainId = archives->mainArchive->GetItemId(label); if (mainId != SoundArchive::InvalidId) { archive = archives->mainArchive; manager = archives->mainDataManager; bankId = mainId; } }
        SoundArchive::BankInfo bankInfo; if (!archive->ReadBankInfo(&bankInfo, bankId)) { continue; }
        const void* const file = manager->GetFileAddress(bankInfo.fileId); data->banks[i].address = file;
        if (file == nullptr) { if (data->isPlayerHeapUsed) { data->banks[i].itemId = bankId; data->isLoadNeeded = true; return SoundStartable::StartResult(SoundStartable::StartResult::Success); } continue; }
        switch (ReadWaveArchiveFromBank(&data->waveArchives[i], &data->isWaveArchiveIndividual[i], file, *archive, *manager)) {
        case WaveArchiveResult_InvalidFile: return SoundStartable::StartResult(SoundStartable::StartResult::ErrorNotBankLoaded);
        case WaveArchiveResult_NotLoaded: if (!data->isPlayerHeapUsed) { return SoundStartable::StartResult(SoundStartable::StartResult::ErrorNotWaveArchiveLoaded); } data->isLoadNeeded = true; break;
        case WaveArchiveResult_PartlyLoaded: if (data->isPlayerHeapUsed) { data->isLoadNeeded = true; } break;
        case WaveArchiveResult_Success: case WaveArchiveResult_Empty: break;
        default: return SoundStartable::StartResult(SoundStartable::StartResult::ErrorUnknown);
        }
    }
    return SoundStartable::StartResult(SoundStartable::StartResult::Success);
}
// 0x10f8c60 _ZN2nn3atk6detail20SequenceSoundRuntime14NoteOnCallback6NoteOnEPNS1_6driver19SequenceSoundPlayerEhRKNS4_10NoteOnInfoE
driver::Channel* SequenceSoundRuntime::NoteOnCallback::NoteOn(driver::SequenceSoundPlayer* player, u8 bankIndex, const driver::NoteOnInfo& info) {
    if (runtime->archiveManager == nullptr) return nullptr; if (!runtime->archiveManager->IsAvailable()) return nullptr;
    const BankFileReader& bank = player->GetBank(bankIndex); return driver::Bank().NoteOn(bank, player->GetWaveArchive(bankIndex), info);
}
// 0x10f8cf0 _ZN2nn3atk6detail20SequenceSoundRuntime12ReplaceBanksEPNS2_8LoadDataEPNS1_13SequenceSoundEPKNS0_12SoundArchiveE
void SequenceSoundRuntime::ReplaceBanks(LoadData* data, SequenceSound* sound, const SoundArchive* archive) {
    const char* const label = archive->GetItemLabel(sound->id); if (label == nullptr) return;
    for (int i = 0; i < 4; i++) {
        const bool isEnabled = hook->IsEnabled(); if (!isEnabled) { archive->GetParametersHook()->SetEnabled(true); hook->SetEnabled(true); }
        const void* const bank = hook->GetReplacement(label, SequenceSoundDataTypeName, SequenceSoundBankTypeName, i); const void* const waveArchive = hook->GetReplacement(label, SequenceSoundDataTypeName, SequenceSoundWaveArchiveTypeName, i);
        if (!isEnabled) { archive->GetParametersHook()->SetEnabled(false); hook->SetEnabled(false); }
        if (bank == nullptr || waveArchive == nullptr) { data->banks[i].address = nullptr; data->waveArchives[i].address = nullptr; }
        else { data->banks[i].address = bank; data->isWaveArchiveIndividual[i] = false; data->waveArchives[i].address = waveArchive; }
    }
}
namespace driver {
// 0x10f90e0 _ZN2nn3atk6detail6driver26SequenceSoundLoaderManager17OnBeginSoundFrameEv
void SequenceSoundLoaderManager::OnBeginSoundFrame() {
    for (LoaderList::iterator it = busyList.begin(); it != busyList.end();) { LoaderList::iterator current = it++; SequenceSoundLoader& loader = *current; if (!loader.IsInUse()) { busyList.erase(current); freeList.push_back(loader); } }
}
}
} } }
