// nn::atk::SoundArchive: the list of all sounds, as the program sees it. The names follow older sound libraries of the same family.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundArchiveFile.h"
extern "C" char* strncat(char*, const char*, size_t);
namespace nn { namespace atk {
using namespace detail;
namespace { template <class T> inline T Min(T a, T b) { return a < b ? a : b; } }
// 0x10e2350 _ZN2nn3atk12SoundArchiveC2Ev
SoundArchive::SoundArchive() : reader(nullptr), hook(nullptr) { externalFileRoot[0] = '/'; externalFileRoot[1] = '\0'; }
// 0x10e2370 _ZN2nn3atk12SoundArchiveD2Ev
SoundArchive::~SoundArchive() {}
// 0x10e23a0 _ZN2nn3atk12SoundArchive10InitializeEPNS0_6detail22SoundArchiveFileReaderE
void SoundArchive::Initialize(SoundArchiveFileReader* p) { reader = p; fileBlockOffset = p->header.GetFileBlockOffset(); }
// 0x10e23d0 _ZN2nn3atk12SoundArchive8FinalizeEv
void SoundArchive::Finalize() { if (reader != nullptr) { reader->Finalize(); reader = nullptr; } externalFileRoot[0] = '/'; externalFileRoot[1] = '\0'; }
// 0x10e2390 _ZNK2nn3atk12SoundArchive11IsAvailableEv
bool SoundArchive::IsAvailable() const { return reader != nullptr; }
// 0x10e2410 _ZNK2nn3atk12SoundArchive14GetPlayerCountEv
u32 SoundArchive::GetPlayerCount() const { return reader->GetPlayerCount(); }
// 0x10e2420 _ZNK2nn3atk12SoundArchive19GetWaveArchiveCountEv
u32 SoundArchive::GetWaveArchiveCount() const { return reader->GetWaveArchiveCount(); }
// 0x10e2430 _ZNK2nn3atk12SoundArchive12GetFileCountEv
u32 SoundArchive::GetFileCount() const { return reader->GetFileCount(); }
// 0x10e2440 _ZNK2nn3atk12SoundArchive12GetItemLabelEj
const char* SoundArchive::GetItemLabel(ItemId id) const {
    if (hook != nullptr && hook->IsEnabled()) { const char* label = hook->GetItemLabel(id); if (label != nullptr) { return label; } }
    return reader->GetItemLabel(id);
}
// 0x10e24a0 _ZNK2nn3atk12SoundArchive9GetItemIdEPKc
SoundArchive::ItemId SoundArchive::GetItemId(const char* name) const {
    if (hook != nullptr && hook->IsEnabled()) { const ItemId id = hook->GetItemId(name); if (id != InvalidId) { return id; } }
    return reader->GetItemId(name);
}
// 0x10e2500 _ZNK2nn3atk12SoundArchive13GetItemFileIdEj
SoundArchive::FileId SoundArchive::GetItemFileId(ItemId id) const { return reader->GetItemFileId(id); }
// 0x10e2510 _ZNK2nn3atk12SoundArchive21GetItemPrefetchFileIdEj
SoundArchive::FileId SoundArchive::GetItemPrefetchFileId(ItemId id) const { return reader->GetItemPrefetchFileId(id); }
// 0x10e2520 _ZNK2nn3atk12SoundArchive17GetSoundUserParamEj
u32 SoundArchive::GetSoundUserParam(ItemId id) const {
    u32 value = reader->GetSoundUserParam(id); if (hook != nullptr && hook->IsEnabled()) { value = hook->GetSoundUserParam(id, value); }
    return value;
}
// 0x10e2580 _ZNK2nn3atk12SoundArchive18ReadSoundUserParamEPjji
bool SoundArchive::ReadSoundUserParam(u32* value, ItemId id, int index) const {
    bool result = reader->ReadSoundUserParam(value, id, index); if (hook != nullptr) { result |= hook->ReadSoundUserParam(value, id, index); }
    return result;
}
// 0x10e2600 _ZNK2nn3atk12SoundArchive12GetSoundTypeEj
SoundArchive::SoundType SoundArchive::GetSoundType(ItemId id) const {
    if (hook != nullptr) {
        const char* label = hook->IsEnabled() ? hook->GetItemLabel(id) : nullptr;
        if (label != nullptr) { const SoundType type = hook->IsEnabled() ? hook->GetSoundType(label) : SoundType_Invalid; if (type != SoundType_Invalid) { return type; } }
    }
    return reader->GetSoundType(id);
}
// 0x10e2680 _ZNK2nn3atk12SoundArchive13ReadSoundInfoEPNS1_9SoundInfoEj
bool SoundArchive::ReadSoundInfo(SoundInfo* info, ItemId id) const {
    bool result = reader->ReadSoundInfo(id, info); if (hook != nullptr) { result |= hook->ReadSoundInfo(id, info); }
    return result;
}
// 0x10e2700 _ZNK2nn3atk12SoundArchive21ReadSequenceSoundInfoEPNS1_17SequenceSoundInfoEj
bool SoundArchive::ReadSequenceSoundInfo(SequenceSoundInfo* info, ItemId id) const {
    bool result = reader->ReadSequenceSoundInfo(id, info); if (hook != nullptr) { result |= hook->ReadSequenceSoundInfo(id, info); }
    return result;
}
// 0x10e2780 _ZNK2nn3atk12SoundArchive19ReadStreamSoundInfoEPNS1_15StreamSoundInfoEj
bool SoundArchive::ReadStreamSoundInfo(StreamSoundInfo* info, ItemId id) const {
    bool result = reader->ReadStreamSoundInfo(id, info); if (hook != nullptr) { result |= hook->ReadStreamSoundInfo(id, info); }
    return result;
}
// 0x10e2800 _ZNK2nn3atk12SoundArchive20ReadStreamSoundInfo2EjPNS1_16StreamSoundInfo2E
bool SoundArchive::ReadStreamSoundInfo2(ItemId id, StreamSoundInfo2* info) const {
    bool result = reader->ReadStreamSoundInfo2(id, info); if (hook != nullptr) { result |= hook->ReadStreamSoundInfo2(id, info); }
    return result;
}
// 0x10e2870 _ZNK2nn3atk12SoundArchive17ReadWaveSoundInfoEjPNS1_13WaveSoundInfoE
bool SoundArchive::ReadWaveSoundInfo(ItemId id, WaveSoundInfo* info) const {
    bool result = reader->ReadWaveSoundInfo(id, info); if (hook != nullptr) { result |= hook->ReadWaveSoundInfo(id, info); }
    return result;
}
// 0x10e28e0 _ZNK2nn3atk12SoundArchive25ReadAdvancedWaveSoundInfoEjPNS1_21AdvancedWaveSoundInfoE
bool SoundArchive::ReadAdvancedWaveSoundInfo(ItemId id, AdvancedWaveSoundInfo* info) const { return reader->ReadAdvancedWaveSoundInfo(id, info); }
// 0x10e28f0 _ZNK2nn3atk12SoundArchive14ReadPlayerInfoEPNS1_10PlayerInfoEj
bool SoundArchive::ReadPlayerInfo(PlayerInfo* info, ItemId id) const {
    bool result = reader->ReadPlayerInfo(id, info); if (hook != nullptr) { result |= hook->ReadPlayerInfo(id, info); }
    return result;
}
// 0x10e2970 _ZNK2nn3atk12SoundArchive26ReadSoundArchivePlayerInfoEPNS1_22SoundArchivePlayerInfoE
bool SoundArchive::ReadSoundArchivePlayerInfo(SoundArchivePlayerInfo* info) const {
    bool result = reader->ReadSoundArchivePlayerInfo(info); if (hook != nullptr) { result |= hook->ReadSoundArchivePlayerInfo(info); }
    return result;
}
// 0x10e29e0 _ZNK2nn3atk12SoundArchive15ReadSound3DInfoEPNS1_11Sound3DInfoEj
bool SoundArchive::ReadSound3DInfo(Sound3DInfo* info, ItemId id) const {
    bool result = reader->ReadSound3DInfo(id, info); if (hook != nullptr) { result |= hook->ReadSound3DInfo(id, info); }
    return result;
}
// 0x10e2a60 _ZNK2nn3atk12SoundArchive12ReadBankInfoEPNS1_8BankInfoEj
bool SoundArchive::ReadBankInfo(BankInfo* info, ItemId id) const {
    bool result = reader->ReadBankInfo(id, info); if (hook != nullptr) { result |= hook->ReadBankInfo(id, info); }
    return result;
}
// 0x10e2ae0 _ZNK2nn3atk12SoundArchive19ReadWaveArchiveInfoEjPNS1_15WaveArchiveInfoE
bool SoundArchive::ReadWaveArchiveInfo(ItemId id, WaveArchiveInfo* info) const {
    bool result = reader->ReadWaveArchiveInfo(id, info); if (hook != nullptr) { result |= hook->ReadWaveArchiveInfo(id, info); }
    return result;
}
// 0x10e2b50 _ZNK2nn3atk12SoundArchive18ReadSoundGroupInfoEjPNS1_14SoundGroupInfoE
bool SoundArchive::ReadSoundGroupInfo(ItemId id, SoundGroupInfo* info) const {
    bool result = reader->ReadSoundGroupInfo(id, info); if (hook != nullptr) { result |= hook->ReadSoundGroupInfo(id, info); }
    return result;
}
// 0x10e2bc0 _ZNK2nn3atk12SoundArchive13ReadGroupInfoEPNS1_9GroupInfoEj
bool SoundArchive::ReadGroupInfo(GroupInfo* info, ItemId id) const {
    bool result = reader->ReadGroupInfo(id, info); if (hook != nullptr) { result |= hook->ReadGroupInfo(id, info); }
    return result;
}
// 0x10e2c40 _ZNK2nn3atk12SoundArchive12ReadFileInfoEjPNS1_8FileInfoE
bool SoundArchive::ReadFileInfo(FileId id, FileInfo* info) const {
    if (!reader->ReadFileInfo(id, info, 0)) { return false; }
    if (hook != nullptr) { hook->ReadFileInfo(id, info, 0); }
    return true;
}
// 0x10e2cb0 _ZNK2nn3atk12SoundArchive21GetWaveArchiveIdTableEj
const detail::FileUtil::Table<u32>* SoundArchive::GetWaveArchiveIdTable(ItemId id) const { return reader->GetWaveArchiveIdTable(id); }
// 0x10e2cc0 _ZNK2nn3atk12SoundArchive14OpenFileStreamEjPvmS2_m
detail::fnd::FileStream* SoundArchive::OpenFileStream(FileId id, void* buffer, size_t size, void* cacheBuffer, size_t cacheSize) const {
    FileInfo info; if (!ReadFileInfo(id, &info)) { return nullptr; }
    if (info.externalFilePath != nullptr) { return OpenExternalStream(buffer, size, info.externalFilePath, cacheBuffer, cacheSize); }
    if (info.fileSize == 0xffffffff || info.offsetFromFileBlockHead == 0xffffffff) { return nullptr; }
    return OpenStream(buffer, size, fileBlockOffset + info.offsetFromFileBlockHead, info.fileSize);
}
// 0x10e2dc0 _ZNK2nn3atk12SoundArchive18OpenExternalStreamEPvmPKcS2_m
detail::fnd::FileStream* SoundArchive::OpenExternalStream(void* buffer, size_t size, const char* path, void* cacheBuffer, size_t cacheSize) const {
    char fullPath[FilePathMax];
    if (path[0] != '/') {
        const size_t length = strlen(path), rootLength = strlen(externalFileRoot); if (length + rootLength >= sizeof(fullPath)) { return nullptr; }
        util::Strlcpy(fullPath, externalFileRoot, Min(static_cast<int>(rootLength + 1), static_cast<int>(sizeof(fullPath))));
        const size_t count = length + 1, used = strlen(fullPath); strncat(fullPath, path, used + count < sizeof(fullPath) ? count : sizeof(fullPath) - used - 1); fullPath[sizeof(fullPath) - 1] = '\0';
        path = fullPath;
    }
    return OpenExtStream(buffer, size, path, cacheBuffer, cacheSize);
}
// 0x10e2f20 _ZNK2nn3atk12SoundArchive20MakeExternalFilePathEPKcPcm
const char* SoundArchive::MakeExternalFilePath(const char* path, char* buffer, size_t size) const {
    if (path[0] == '/') { return path; }
    const size_t length = strlen(path), rootLength = strlen(externalFileRoot); if (length + rootLength >= size) { return nullptr; }
    util::Strlcpy(buffer, externalFileRoot, static_cast<int>(Min(rootLength + 1, size)));
    const size_t count = length + 1, used = strlen(buffer); strncat(buffer, path, used + count < size ? count : size - used - 1); buffer[size - 1] = '\0';
    return buffer;
}
// 0x10e3040 _ZN2nn3atk12SoundArchive19SetExternalFileRootEPKc
void SoundArchive::SetExternalFileRoot(const char* path) {
    size_t length = strlen(path); util::Strlcpy(externalFileRoot, path, Min(static_cast<int>(length + 1), static_cast<int>(FilePathMax)));
    if (path[length - 1] != '/') { externalFileRoot[length] = '/'; length++; }
    externalFileRoot[length] = '\0';
}
} }
