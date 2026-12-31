// nn::atk::SoundDataManager: the addresses of all loaded files of one archive. Method names follow the public library.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundDataManager.h"
#include "sdk/atk_WaveArchiveFile.h"
#include "sdk/atk_Command.h"
namespace nn { namespace atk {
// 0x10e4ae0 _ZN2nn3atk16SoundDataManagerC2Ev
SoundDataManager::SoundDataManager() : fileTable(nullptr), fileHook(nullptr) {}
// 0x10e4bc0 _ZNK2nn3atk16SoundDataManager21GetRequiredMemorySizeEPKNS0_12SoundArchiveE
size_t SoundDataManager::GetRequiredMemorySize(const SoundArchive* archive) const { return util::AlignUp(sizeof(u32) + archive->GetFileCount() * sizeof(void*), 8); }
// 0x10e4bf0 _ZN2nn3atk16SoundDataManager10InitializeEPKNS0_12SoundArchiveEPvm
bool SoundDataManager::Initialize(const SoundArchive* p, void* buffer, size_t size) {
    char* const end = static_cast<char*>(buffer) + size; const size_t tableSize = sizeof(u32) + p->GetFileCount() * sizeof(void*);
    if (static_cast<ptrdiff_t>(util::AlignUp(reinterpret_cast<size_t>(buffer) + tableSize, 8) - reinterpret_cast<size_t>(end)) > 0) { return false; }
    fileTable = static_cast<FileAddressTable*>(buffer); fileTable->count = p->GetFileCount(); for (u32 i = 0; i < fileTable->count; i++) { fileTable->address[i] = nullptr; }
    SetSoundArchive(p);
    detail::DriverCommand& commands = detail::DriverCommand::GetInstance(); detail::DriverCommandDisposeCallback* command = commands.AllocateCommand<detail::DriverCommandDisposeCallback>();
    command->id = detail::DriverCommandId_RegisterDisposeCallback; command->callback = this; commands.PushCommand(command); return true;
}
// 0x10e4ce0 _ZN2nn3atk16SoundDataManager8FinalizeEv
void SoundDataManager::Finalize() {
    detail::DriverCommand& commands = detail::DriverCommand::GetInstance(); detail::DriverCommandDisposeCallback* command = commands.AllocateCommand<detail::DriverCommandDisposeCallback>();
    command->id = detail::DriverCommandId_UnregisterDisposeCallback; command->callback = this; commands.PushCommand(command); commands.WaitCommandReply(commands.FlushCommand(true));
    fileHook = nullptr; fileTable = nullptr;
}
// 0x10e4d50 _ZN2nn3atk16SoundDataManager14InvalidateDataEPKvS3_
void SoundDataManager::InvalidateData(const void* begin, const void* end) {
    if (fileTable != nullptr) { for (u32 i = 0; i < fileTable->count; i++) { const void* p = fileTable->address[i]; if (p >= begin && p <= end) { fileTable->address[i] = nullptr; } } }
    const SoundArchive* p = archive; if (p == nullptr) { return; }
    const u32 count = p->GetWaveArchiveCount();
    for (u32 i = 0; i < count; i++) {
        SoundArchive::WaveArchiveInfo info; const bool isRead = p->ReadWaveArchiveInfo(i | (SoundArchive::ItemType_WaveArchive << 24), &info);
        if (!info.isLoadIndividual) { continue; } if (!isRead) { continue; }
        const void* file = GetFileAddressFromTable(info.fileId); if (file == nullptr) { continue; }
        detail::WaveArchiveFileReader reader(file, true);
        for (u32 j = 0; j < info.waveCount; j++) { const void* wave = reader.GetWaveFile(j); if (wave != nullptr && wave >= begin && wave <= end) { reader.SetWaveFile(j, nullptr); } }
    }
}
// 0x10e4eb0 _ZNK2nn3atk16SoundDataManager14GetFileAddressEj
const void* SoundDataManager::GetFileAddress(FileId id) const { return GetFileAddressImpl(id); }
// 0x10e4ec0 _ZNK2nn3atk16SoundDataManager18GetFileAddressImplEj
// OPEN 0x10e4f30 _ZThn24_NK2nn3atk16SoundDataManager18GetFileAddressImplEj: this is moved back and forth before the call, ours folds it
const void* SoundDataManager::GetFileAddressImpl(FileId id) const {
    if (fileHook != nullptr) { const void* p = fileHook->GetFileAddress(id); if (p != nullptr) { return p; } }
    const void* p = GetFileAddressFromSoundArchive(id); if (p != nullptr) { return p; }
    return GetFileAddressFromTable(id);
}
// 0x10e4fa0 _ZN2nn3atk16SoundDataManager21SetFileAddressToTableEjPKv
// 0x10e4fc0 _ZThn24_N2nn3atk16SoundDataManager21SetFileAddressToTableEjPKv
const void* SoundDataManager::SetFileAddressToTable(FileId id, const void* address) { if (fileTable == nullptr) { return nullptr; } const void* old = fileTable->address[id]; fileTable->address[id] = address; return old; }
// 0x10e4fe0 _ZNK2nn3atk16SoundDataManager23GetFileAddressFromTableEj
// 0x10e5010 _ZThn24_NK2nn3atk16SoundDataManager23GetFileAddressFromTableEj
const void* SoundDataManager::GetFileAddressFromTable(FileId id) const { if (fileTable == nullptr) { return nullptr; } if (id >= fileTable->count) { return nullptr; } return fileTable->address[id]; }
// 0x10e4b40 _ZN2nn3atk16SoundDataManagerD2Ev
// 0x10e4b50 _ZThn24_N2nn3atk16SoundDataManagerD1Ev
// 0x10e4b60 _ZN2nn3atk16SoundDataManagerD0Ev
// 0x10e4b90 _ZThn24_N2nn3atk16SoundDataManagerD0Ev
} }
