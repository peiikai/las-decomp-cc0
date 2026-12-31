// nn::atk::detail::FileManager (SoundArchiveLoader in the public library): loads the files of a sound, a bank, a group. Names are ours.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_FileManager.h"
#include "sdk/atk_WaveArchiveFile.h"
#include "sdk/atk_GroupFile.h"
#include "sdk/atk_Stream.h"
namespace nn { namespace atk { namespace detail {
namespace {
struct WaveOfSound { u32 waveArchiveId, waveIndex; };
inline bool ReadWave(u32* id, u32* wi, const void* file, u32 index) { WaveSoundFileReader reader(file); WaveSoundNoteInfo info; const bool ok = reader.ReadNoteInfo(&info, index, 0); *id = ok ? info.waveArchiveId : 0xffffffff; *wi = info.waveIndex; return ok; }
inline bool ReadWaveOfWaveSound(u32* waveArchiveId, u32* waveIndex, const void* file, u32 index) {
    WaveSoundFileReader reader(file); WaveSoundNoteInfo info; const bool isRead = reader.ReadNoteInfo(&info, index, 0);
    *waveArchiveId = isRead ? info.waveArchiveId : SoundArchive::InvalidId; *waveIndex = info.waveIndex; return isRead;
}
}
// 0x10edfd0 _ZN2nn3atk6detail11FileManagerC2Ev
FileManager::FileManager() : archive(nullptr) {}
// 0x10edff0 _ZN2nn3atk6detail11FileManagerD2Ev
FileManager::~FileManager() { archive = nullptr; }
// 0x10ee020 _ZN2nn3atk6detail11FileManager15SetSoundArchiveEPKNS0_12SoundArchiveE
void FileManager::SetSoundArchive(const SoundArchive* p) { archive = p; }
// 0x10ee030 _ZN2nn3atk6detail11FileManager8LoadDataEjPNS0_22SoundMemoryAllocatableEjm
bool FileManager::LoadData(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize) {
    if (!IsAvailable()) { return false; } if (id == SoundArchive::InvalidId) { return false; } if (allocator == nullptr) { return false; }
    archive->FileAccessBegin();
    SoundArchive::SoundArchivePlayerInfo info; if (!archive->ReadSoundArchivePlayerInfo(&info)) { return false; }
    bool result = false;
    switch (id >> 24) {
    case SoundArchive::ItemType_Sound:
        switch (archive->GetSoundType(id)) {
        case SoundArchive::SoundType_Sequence: result = LoadSequenceSound(id, allocator, loadFlag, loadBlockSize); break;
        case SoundArchive::SoundType_Wave: if (info.isAdvancedWaveSoundEnabled) { result = LoadAdvancedWaveSound(id, allocator, loadFlag, loadBlockSize); } else { result = LoadWaveSound(id, allocator, loadFlag, loadBlockSize, SoundArchive::InvalidId); } break;
        case SoundArchive::SoundType_Stream: result = LoadStreamSoundPrefetch(id, allocator, loadBlockSize); break;
        default: break;
        }
        break;
    case SoundArchive::ItemType_SoundGroup: result = LoadSoundGroup(id, allocator, loadFlag, loadBlockSize); break;
    case SoundArchive::ItemType_Bank: result = LoadBank(id, allocator, loadFlag, loadBlockSize); break;
    case SoundArchive::ItemType_WaveArchive: result = LoadWaveArchive(id, allocator, loadFlag, loadBlockSize); break;
    case SoundArchive::ItemType_Group: result = LoadGroup(id, allocator, loadBlockSize); break;
    case SoundArchive::ItemType_Player: break;
    default: break;
    }
    archive->FileAccessEnd(); return result;
}
// 0x10ee260 _ZN2nn3atk6detail11FileManager17LoadSequenceSoundEjPNS0_22SoundMemoryAllocatableEjm
bool FileManager::LoadSequenceSound(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize) {
    if (loadFlag & LoadFlag_Sequence) { if (LoadImpl(archive->GetItemFileId(id), allocator, loadBlockSize, false) == nullptr) { return false; } }
    if (loadFlag & (LoadFlag_Bank | LoadFlag_WaveArchive)) {
        SoundArchive::SequenceSoundInfo info; if (!archive->ReadSequenceSoundInfo(&info, id)) { return false; }
        for (int i = 0; i < SoundArchive::BankCount; i++) { if (info.bankIds[i] != SoundArchive::InvalidId) { if (!LoadBank(info.bankIds[i], allocator, loadFlag, loadBlockSize)) { return false; } } }
    }
    return true;
}
// 0x10ee3a0 _ZN2nn3atk6detail11FileManager21LoadAdvancedWaveSoundEjPNS0_22SoundMemoryAllocatableEjm
bool FileManager::LoadAdvancedWaveSound(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize) {
    const FileId fileId = archive->GetItemFileId(id);
    if (loadFlag & LoadFlag_WaveSound) { if (LoadImpl(fileId, allocator, loadBlockSize, false) == nullptr) { return false; } }
    if (loadFlag & LoadFlag_WaveArchive) {
        const void* file = GetFileAddressImpl(fileId); if (file == nullptr) { return false; }
        SoundArchive::AdvancedWaveSoundInfo info; if (!archive->ReadAdvancedWaveSoundInfo(id, &info)) { return false; }
        const ItemId waveArchiveId = info.waveSoundInfoIndex; if (LoadImpl(archive->GetItemFileId(waveArchiveId), allocator, loadBlockSize, true) == nullptr) { return false; }
    }
    return true;
}
inline bool FileManager::LoadWave(ItemId waveArchiveId, u32 waveIndex, SoundMemoryAllocatable* allocator, size_t loadBlockSize) {
    SoundArchive::WaveArchiveInfo info; if (!archive->ReadWaveArchiveInfo(waveArchiveId, &info)) { return false; }
    if (info.isLoadIndividual) { if (!LoadIndividualWave(waveArchiveId, waveIndex, allocator, loadBlockSize)) { return false; } }
    else { if (LoadImpl(archive->GetItemFileId(waveArchiveId), allocator, loadBlockSize, true) == nullptr) { return false; } }
    return true;
}
// 0x10ee480 _ZN2nn3atk6detail11FileManager13LoadWaveSoundEjPNS0_22SoundMemoryAllocatableEjmj
bool FileManager::LoadWaveSound(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize, ItemId setId) {
    const FileId fileId = archive->GetItemFileId(id);
    if (loadFlag & LoadFlag_WaveSound) { if (LoadImpl(fileId, allocator, loadBlockSize, false) == nullptr) { return false; } }
    if (loadFlag & LoadFlag_WaveArchive) {
        const void* file = GetFileAddressImpl(fileId);
        if (file != nullptr) {
            u32 index; { SoundArchive::WaveSoundInfo info; if (!archive->ReadWaveSoundInfo(id, &info)) { return false; } index = info.index; }
            u32 waveArchiveId, waveIndex; if (!ReadWaveOfWaveSound(&waveArchiveId, &waveIndex, file, index)) { return false; }
            if (!LoadWave(waveArchiveId, waveIndex, allocator, loadBlockSize)) { return false; }
        }
        else {
            const FileUtil::Table<u32>* table = archive->GetWaveArchiveIdTable(setId == SoundArchive::InvalidId ? id : setId);
            for (u32 i = 0; i < table->count; i++) { const u32 waveArchiveId = table->item[i]; if (LoadImpl(archive->GetItemFileId(waveArchiveId), allocator, loadBlockSize, true) == nullptr) { return false; } }
        }
    }
    return true;
}
// OPEN 0x10ee670 _ZN2nn3atk6detail11FileManager8LoadBankEjPNS0_22SoundMemoryAllocatableEjm: the compare in the loop is 32 bits wide in the game (1 or 2 words, about 160 forms tried)
bool FileManager::LoadBank(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize) {
    const FileId fileId = archive->GetItemFileId(id);
    if (loadFlag & LoadFlag_Bank) { if (LoadImpl(fileId, allocator, loadBlockSize, false) == nullptr) { return false; } }
    if (loadFlag & LoadFlag_WaveArchive) {
        const void* file = GetFileAddressImpl(fileId);
        if (file != nullptr) {
            BankFileReader reader(file); const Util::WaveIdTable* table = reader.GetWaveIdTable(); if (table == nullptr) { return false; }
            for (size_t i = 0; i < table->count; i++) { const Util::WaveId* wave = table->Get(i); if (wave == nullptr) { return false; } if (!LoadWave(wave->waveArchiveId, wave->waveIndex, allocator, loadBlockSize)) { return false; } }
        }
        else {
            const FileUtil::Table<u32>* table = archive->GetWaveArchiveIdTable(id);
            for (u32 i = 0; i < table->count; i++) { const u32 waveArchiveId = table->item[i]; if (LoadImpl(archive->GetItemFileId(waveArchiveId), allocator, loadBlockSize, true) == nullptr) { return false; } }
        }
    }
    return true;
}
// 0x10ee840 _ZN2nn3atk6detail11FileManager14LoadSoundGroupEjPNS0_22SoundMemoryAllocatableEjm
bool FileManager::LoadSoundGroup(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize) {
    SoundArchive::SoundGroupInfo info; if (!archive->ReadSoundGroupInfo(id, &info)) { return false; }
    if (info.startId == SoundArchive::InvalidId) { return true; }
    switch (archive->GetSoundType(info.startId)) {
    case SoundArchive::SoundType_Sequence: for (ItemId i = info.startId; i <= info.endId; i++) { if (!LoadSequenceSound(i, allocator, loadFlag, loadBlockSize)) { return false; } } break;
    case SoundArchive::SoundType_Wave: for (ItemId i = info.startId; i <= info.endId; i++) { if (!LoadWaveSound(i, allocator, loadFlag, loadBlockSize, id)) { return false; } } break;
    default: break;
    }
    return true;
}
// 0x10ee950 _ZN2nn3atk6detail11FileManager8LoadDataEPKcPNS0_22SoundMemoryAllocatableEjm
bool FileManager::LoadData(const char* name, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize) { return LoadData(archive->GetItemId(name), allocator, loadFlag, loadBlockSize); }
// 0x10ee9a0 _ZN2nn3atk6detail11FileManager8LoadImplEjPNS0_22SoundMemoryAllocatableEmb
const void* FileManager::LoadImpl(FileId id, SoundMemoryAllocatable* allocator, size_t loadBlockSize, bool needsSignature) {
    const void* file = GetFileAddressImpl(id);
    if (file == nullptr) {
        SoundArchive::FileInfo info; if (!archive->ReadFileInfo(id, &info)) { return nullptr; }
        const u32 size = info.fileSize; if (size == 0xffffffff || size == 0) { return nullptr; }
        void* buffer = allocator->Alloc(allocator->GetAllocateSize(size, needsSignature)); if (buffer == nullptr) { return nullptr; }
        const size_t readSize = static_cast<int>(size); if (ReadFile(id, buffer, readSize, 0, loadBlockSize) != readSize) { return nullptr; }
        FlushDataCache(buffer, size); SetFileAddressToTable(id, buffer); file = buffer;
    }
    return file;
}
// OPEN 0x10eeac0 _ZN2nn3atk6detail11FileManager18LoadIndividualWaveEjjPNS0_22SoundMemoryAllocatableEm: the padding of the header in front of the wave lies 4 bytes lower on the stack
bool FileManager::LoadIndividualWave(ItemId waveArchiveId, u32 waveIndex, SoundMemoryAllocatable* allocator, size_t loadBlockSize) {
    const FileId fileId = archive->GetItemFileId(waveArchiveId); const void* file = GetFileAddressImpl(fileId);
    if (file == nullptr) { file = LoadWaveArchiveTable(waveArchiveId, allocator, loadBlockSize); if (file == nullptr) { return false; } }
    WaveArchiveFileReader reader(file, true); if (reader.IsLoaded(waveIndex)) { return true; }
    const size_t size = reader.GetWaveFileSize(waveIndex); void* buffer = allocator->Alloc(util::AlignUp(size + sizeof(IndividualWaveInfo) + 0x40, 0x1000)); if (buffer == nullptr) { return false; }
    IndividualWaveInfo* info = reinterpret_cast<IndividualWaveInfo*>(util::AlignUp(reinterpret_cast<size_t>(buffer), 0x40)); *info = IndividualWaveInfo(fileId, waveIndex); void* waveFile = info + 1;
    if (ReadFile(fileId, waveFile, size, reader.GetWaveFileOffsetFromFileHead(waveIndex), loadBlockSize) != size) { return false; }
    reader.SetWaveFile(waveIndex, waveFile); FlushDataCache(waveFile, size); return true;
}
// OPEN 0x10eec40 _ZN2nn3atk6detail11FileManager20LoadWaveArchiveTableEjPNS0_22SoundMemoryAllocatableEm: size of the table by lsl and orr, ours by bfi (3 words)
const void* FileManager::LoadWaveArchiveTable(ItemId waveArchiveId, SoundMemoryAllocatable* allocator, size_t loadBlockSize) {
    const FileId fileId = archive->GetItemFileId(waveArchiveId); const void* file = GetFileAddressImpl(fileId);
    if (file != nullptr) { return file; }
        size_t tableSize; { SoundArchive::WaveArchiveInfo info; if (!archive->ReadWaveArchiveInfo(waveArchiveId, &info)) { return nullptr; } const u32 waveCount = info.waveCount; if (waveCount == 0) { return nullptr; } tableSize = sizeof(u32) + waveCount * sizeof(void*); }
        u32 size; { WaveArchiveFile::FileHeader header; if (ReadFile(fileId, &header, sizeof(header), 0, loadBlockSize) != sizeof(header)) { return nullptr; } size = header.GetFileBlockOffset(); if (header.GetInfoBlockOffset() > size) { return nullptr; } }
        void* buffer = allocator->Alloc(tableSize + size); if (buffer == nullptr) { return nullptr; }
        const size_t readSize = size; if (ReadFile(fileId, buffer, readSize, 0, loadBlockSize) != readSize) { return nullptr; }
        *reinterpret_cast<u32*>(static_cast<char*>(buffer) + size) = WaveArchiveFileReader::SignatureWarcTable;
        WaveArchiveFileReader reader(buffer, true); reader.InitializeFileTable(); SetFileAddressToTable(fileId, buffer); return buffer;
}
// OPEN 0x10eedb0 _ZN2nn3atk6detail11FileManager8ReadFileEjPvmim: registers in the loop over blocks, and the places of the two results on the stack
size_t FileManager::ReadFile(FileId id, void* buffer, size_t size, int offset, size_t loadBlockSize) {
    fnd::FileStream* stream = archive->OpenFileStream(id, streamBuffer, sizeof(streamBuffer), nullptr, 0);
    if (stream == nullptr) { return 0; } if (!stream->CanSeek()) { return 0; } if (!stream->CanRead()) { return 0; }
    stream->Seek(offset, fnd::Stream::SeekOrigin_Begin);
    if (loadBlockSize != 0) {
        char* p = static_cast<char*>(buffer); size_t rest = size;
        while (rest != 0) { fnd::FndResult result; const size_t readSize = stream->Read(p, rest < loadBlockSize ? rest : loadBlockSize, &result); if (result.IsFailed()) { return 0; } if (rest > readSize) { rest -= readSize; p += readSize; } else { rest = 0; } }
    }
    else { fnd::FndResult result; stream->Read(buffer, size, &result); if (result.IsFailed()) { return 0; } }
    return size;
}
inline bool FileManager::LoadGroupItemsEx(const GroupFileReader& reader, SoundMemoryAllocatable* allocator, size_t loadBlockSize) {
    const u32 count = reader.GetGroupItemExCount(); for (u32 i = 0; i < count; i++) { GroupFile::GroupItemInfoEx ex; if (reader.ReadGroupItemInfoEx(&ex, i)) { if (!LoadData(ex.itemId, allocator, ex.loadFlag, loadBlockSize)) { return false; } } }
    return true;
}
// OPEN 0x10eeee0 _ZN2nn3atk6detail11FileManager14LoadGroupItemsEPKvPNS0_22SoundMemoryAllocatableEm: one local lies at another place on the stack (2 words)
bool FileManager::LoadGroupItems(const void* file, SoundMemoryAllocatable* allocator, size_t loadBlockSize) {
    GroupFileReader reader(file); const u32 count = reader.GetGroupItemCount();
    for (u32 i = 0; i < count; i++) {
        GroupItemLocationInfo info; if (!reader.ReadGroupItemLocationInfo(&info, i)) { return false; }
        if (info.address != nullptr) { SetFileAddressToTable(info.fileId, info.address); }
        else if (i == 0) {
            const u32 exCount = reader.GetGroupItemExCount(); for (u32 j = 0; j < exCount; j++) { GroupFile::GroupItemInfoEx ex; if (reader.ReadGroupItemInfoEx(&ex, j)) { if (!LoadData(ex.itemId, allocator, ex.loadFlag, loadBlockSize)) { return false; } } }
            return true;
        }
    }
    const u32 exCount = reader.GetGroupItemExCount();
    for (u32 i = 0; i < exCount; i++) {
        GroupFile::GroupItemInfoEx ex; if (!reader.ReadGroupItemInfoEx(&ex, i)) { continue; } if (!(ex.loadFlag & LoadFlag_WaveArchive)) { continue; }
        switch (ex.itemId >> 24) {
        case SoundArchive::ItemType_Sound: if (archive->GetSoundType(ex.itemId) == SoundArchive::SoundType_Sequence) { SetWaveArchiveTableWithSequence(ex.itemId, allocator); } break;
        case SoundArchive::ItemType_SoundGroup: {
            SoundArchive::SoundGroupInfo info; if (!archive->ReadSoundGroupInfo(ex.itemId, &info)) { break; } if (info.startId == SoundArchive::InvalidId) { break; }
            switch (archive->GetSoundType(info.startId)) {
            case SoundArchive::SoundType_Sequence: for (ItemId id = info.startId; id <= info.endId; id++) { SetWaveArchiveTableWithSequence(id, allocator); } break;
            case SoundArchive::SoundType_Wave: SetWaveArchiveTableWithWaveSound(info.startId, allocator); break;
            default: break;
            }
            break;
        }
        case SoundArchive::ItemType_Bank: SetWaveArchiveTableWithBank(ex.itemId, allocator); break;
        default: break;
        }
    }
    return true;
}
inline void FileManager::SetWaveArchiveTableWithBank(ItemId id, SoundMemoryAllocatable* allocator) {
    if (id == SoundArchive::InvalidId) { return; }
    SoundArchive::BankInfo info; if (!archive->ReadBankInfo(&info, id)) { return; } const void* file = GetFileAddressImpl(info.fileId); if (file == nullptr) { return; }
    BankFileReader reader(file); const Util::WaveIdTable* table = reader.GetWaveIdTable(); if (table == nullptr) { return; } const Util::WaveId* wave = table->Get(0); if (wave == nullptr) { return; }
    SetWaveArchiveTable(wave->waveArchiveId, allocator);
}
// 0x10ef190 _ZN2nn3atk6detail11FileManager31SetWaveArchiveTableWithSequenceEjPNS0_22SoundMemoryAllocatableE
void FileManager::SetWaveArchiveTableWithSequence(ItemId id, SoundMemoryAllocatable* allocator) {
    SoundArchive::SequenceSoundInfo info; if (!archive->ReadSequenceSoundInfo(&info, id)) { return; }
    for (int i = 0; i < SoundArchive::BankCount; i++) { SetWaveArchiveTableWithBank(info.bankIds[i], allocator); }
}
// 0x10ef3a0 _ZN2nn3atk6detail11FileManager32SetWaveArchiveTableWithWaveSoundEjPNS0_22SoundMemoryAllocatableE
void FileManager::SetWaveArchiveTableWithWaveSound(ItemId id, SoundMemoryAllocatable* allocator) {
    if (id == SoundArchive::InvalidId) { return; }
    SoundArchive::SoundInfo soundInfo; if (!archive->ReadSoundInfo(&soundInfo, id)) { return; } SoundArchive::WaveSoundInfo info; if (!archive->ReadWaveSoundInfo(id, &info)) { return; }
    const void* file = GetFileAddressImpl(soundInfo.fileId); if (file == nullptr) { return; }
    WaveSoundFileReader reader(file); WaveSoundNoteInfo noteInfo; if (!reader.ReadNoteInfo(&noteInfo, info.index, 0)) { return; }
    SetWaveArchiveTable(noteInfo.waveArchiveId, allocator);
}
// 0x10ef460 _ZN2nn3atk6detail11FileManager19SetWaveArchiveTableEjPNS0_22SoundMemoryAllocatableE
void FileManager::SetWaveArchiveTable(ItemId waveArchiveId, SoundMemoryAllocatable* allocator) {
    SoundArchive::WaveArchiveInfo info; const bool isRead = archive->ReadWaveArchiveInfo(waveArchiveId, &info); if (!info.isLoadIndividual) { return; } if (!isRead) { return; }
    const void* file = GetFileAddressImpl(info.fileId); WaveArchiveFileReader reader(file, false); if (reader.HasIndividualLoadTable()) { return; }
    const u32 size = static_cast<const WaveArchiveFile::FileHeader*>(file)->GetFileBlockOffset(); void* buffer = allocator->Alloc(static_cast<u32>(size + info.waveCount * 4 + 4)); if (buffer == nullptr) { return; }
    memcpy(buffer, file, size); *reinterpret_cast<u32*>(static_cast<char*>(buffer) + size) = WaveArchiveFileReader::SignatureWarcTable;
    WaveArchiveFileReader table(buffer, true); table.InitializeFileTable(); for (u32 i = 0; i < info.waveCount; i++) { table.SetWaveFile(i, reader.GetWaveFile(i)); }
    SetFileAddressToTable(info.fileId, buffer);
}
// 0x10ef5a0 _ZNK2nn3atk6detail11FileManager12IsDataLoadedEPKcj
bool FileManager::IsDataLoaded(const char* name, u32 loadFlag) const { return IsDataLoaded(archive->GetItemId(name), loadFlag); }
// 0x10ef5e0 _ZNK2nn3atk6detail11FileManager12IsDataLoadedEjj
bool FileManager::IsDataLoaded(ItemId id, u32 loadFlag) const {
    if (!IsAvailable()) { return false; } if (id == SoundArchive::InvalidId) { return false; }
    switch (id >> 24) {
    case SoundArchive::ItemType_Sound:
        switch (archive->GetSoundType(id)) {
        case SoundArchive::SoundType_Sequence: return IsSequenceSoundLoaded(id, loadFlag);
        case SoundArchive::SoundType_Wave: return IsWaveSoundLoaded(id, loadFlag);
        default: return false;
        }
    case SoundArchive::ItemType_SoundGroup: return IsSoundGroupLoaded(id, loadFlag);
    case SoundArchive::ItemType_Bank: return IsBankLoaded(id, loadFlag);
    case SoundArchive::ItemType_WaveArchive: return IsWaveArchiveLoaded(id, 0xffffffff);
    case SoundArchive::ItemType_Group: return GetFileAddressImpl(archive->GetItemFileId(id)) != nullptr;
    case SoundArchive::ItemType_Player: return false;
    default: return false;
    }
}
// 0x10ef740 _ZNK2nn3atk6detail11FileManager21IsSequenceSoundLoadedEjj
bool FileManager::IsSequenceSoundLoaded(ItemId id, u32 loadFlag) const {
    if (loadFlag & LoadFlag_Sequence) { if (GetFileAddressImpl(archive->GetItemFileId(id)) == nullptr) { return false; } }
    if (loadFlag & (LoadFlag_Bank | LoadFlag_WaveArchive)) {
        SoundArchive::SequenceSoundInfo info; if (!archive->ReadSequenceSoundInfo(&info, id)) { return false; }
        for (int i = 0; i < SoundArchive::BankCount; i++) { if (info.bankIds[i] != SoundArchive::InvalidId) { if (!IsBankLoaded(info.bankIds[i], loadFlag)) { return false; } } }
    }
    return true;
}
// 0x10ef850 _ZNK2nn3atk6detail11FileManager17IsWaveSoundLoadedEjj
bool FileManager::IsWaveSoundLoaded(ItemId id, u32 loadFlag) const {
    const void* file = GetFileAddressImpl(archive->GetItemFileId(id));
    if ((loadFlag & LoadFlag_WaveSound) || (loadFlag & LoadFlag_WaveArchive)) { if (file == nullptr) { return false; } }
    if (loadFlag & LoadFlag_WaveArchive) {
u32 index; { SoundArchive::WaveSoundInfo info; if (!archive->ReadWaveSoundInfo(id, &info)) { return false; } index = info.index; } u32 a, w; { WaveSoundFileReader reader(file); WaveSoundNoteInfo noteInfo; if (!reader.ReadNoteInfo(&noteInfo, index, 0)) { return false; } a = noteInfo.waveArchiveId; w = noteInfo.waveIndex; } if (!IsWaveArchiveLoaded(a, w)) { return false; }
    }
    return true;
}
// OPEN 0x10ef940 _ZNK2nn3atk6detail11FileManager12IsBankLoadedEjj: the compare in the loop is 32 bits wide in the game (1 or 2 words, about 160 forms tried)
bool FileManager::IsBankLoaded(ItemId id, u32 loadFlag) const {
    const void* file = GetFileAddressImpl(archive->GetItemFileId(id));
    if ((loadFlag & LoadFlag_Bank) || (loadFlag & LoadFlag_WaveArchive)) { if (file == nullptr) { return false; } }
    if (loadFlag & LoadFlag_WaveArchive) {
        BankFileReader reader(file); const Util::WaveIdTable* table = reader.GetWaveIdTable(); if (table == nullptr) { return false; }
        for (size_t i = 0; i < table->count; i++) { const Util::WaveId* wave = table->Get(i); if (wave == nullptr) { return false; } if (!IsWaveArchiveLoaded(wave->waveArchiveId, wave->waveIndex)) { return false; } }
    }
    return true;
}
// 0x10efa20 _ZNK2nn3atk6detail11FileManager19IsWaveArchiveLoadedEjj
bool FileManager::IsWaveArchiveLoaded(ItemId id, u32 waveIndex) const {
    const void* file = GetFileAddressImpl(archive->GetItemFileId(id)); if (file == nullptr) { return false; }
    SoundArchive::WaveArchiveInfo info; if (!archive->ReadWaveArchiveInfo(id, &info)) { return false; }
    if (info.isLoadIndividual) {
        WaveArchiveFileReader reader(file, true);
        if (waveIndex != 0xffffffff) { if (!reader.IsLoaded(waveIndex)) { return false; } }
        else { const u32 count = reader.GetWaveFileCount(); for (u32 i = 0; i < count; i++) { if (!reader.IsLoaded(i)) { return false; } } }
    }
    return true;
}
// 0x10efb20 _ZNK2nn3atk6detail11FileManager18IsSoundGroupLoadedEjj
bool FileManager::IsSoundGroupLoaded(ItemId id, u32 loadFlag) const {
    SoundArchive::SoundGroupInfo info; if (!archive->ReadSoundGroupInfo(id, &info)) { return false; }
    switch (archive->GetSoundType(info.startId)) {
    case SoundArchive::SoundType_Sequence: for (ItemId i = info.startId; i <= info.endId; i++) { if (!IsSequenceSoundLoaded(i, loadFlag)) { return false; } } break;
    case SoundArchive::SoundType_Wave: for (ItemId i = info.startId; i <= info.endId; i++) { if (!IsWaveSoundLoaded(i, loadFlag)) { return false; } } break;
    default: break;
    }
    return true;
}
// 0x10efc00 _ZNK2nn3atk6detail11FileManager30GetFileAddressFromSoundArchiveEj
const void* FileManager::GetFileAddressFromSoundArchive(FileId id) const { if (archive == nullptr) { return nullptr; } return archive->GetFileAddress(id); }
// 0x10efc20 _ZNK2nn3atk6detail11FileManager7GetFileEj
const void* FileManager::GetFile(ItemId id) const {
    if (archive == nullptr) { return nullptr; }
    switch (id >> 24) {
    case SoundArchive::ItemType_Sound: { SoundArchive::SoundInfo info; archive->ReadSoundInfo(&info, id); if (info.fileId != SoundArchive::InvalidId) { return GetFileAddressImpl(info.fileId); } break; }
    case SoundArchive::ItemType_Bank: { SoundArchive::BankInfo info; archive->ReadBankInfo(&info, id); if (info.fileId != SoundArchive::InvalidId) { return GetFileAddressImpl(info.fileId); } break; }
    case SoundArchive::ItemType_WaveArchive: { SoundArchive::WaveArchiveInfo info; archive->ReadWaveArchiveInfo(id, &info); if (info.fileId != SoundArchive::InvalidId) { return GetFileAddressImpl(info.fileId); } break; }
    case SoundArchive::ItemType_Group: { SoundArchive::GroupInfo info; archive->ReadGroupInfo(&info, id); if (info.fileId != SoundArchive::InvalidId) { return GetFileAddressImpl(info.fileId); } break; }
    case SoundArchive::ItemType_SoundGroup: case SoundArchive::ItemType_Player: return nullptr;
    default: return nullptr;
    }
    return nullptr;
}
// OPEN 0x10efd20 _ZN2nn3atk6detail11FileManager25LoadWaveArchiveByBankFileEPKvPNS0_22SoundMemoryAllocatableE: the compare in the loop is 32 bits wide in the game (1 or 2 words, about 160 forms tried)
bool FileManager::LoadWaveArchiveByBankFile(const void* bankFile, SoundMemoryAllocatable* allocator) {
    if (bankFile == nullptr) { return false; }
    BankFileReader reader(bankFile); const Util::WaveIdTable* table = reader.GetWaveIdTable(); if (table == nullptr) { return false; }
    for (size_t i = 0; i < table->count; i++) { const Util::WaveId* wave = table->Get(i); if (wave == nullptr) { return false; } if (!LoadWave(wave->waveArchiveId, wave->waveIndex, allocator, 0)) { return false; } }
    return true;
}
// 0x10efe30 _ZN2nn3atk6detail11FileManager30LoadWaveArchiveByWaveSoundFileEPKvjPNS0_22SoundMemoryAllocatableE
bool FileManager::LoadWaveArchiveByWaveSoundFile(const void* file, u32 index, SoundMemoryAllocatable* allocator) {
    if (file == nullptr) { return false; }
    u32 waveArchiveId, waveIndex; if (!ReadWave(&waveArchiveId, &waveIndex, file, index)) { return false; }
    if (!LoadWave(waveArchiveId, waveIndex, allocator, 0)) { return false; }
    return true;
}
} } }
