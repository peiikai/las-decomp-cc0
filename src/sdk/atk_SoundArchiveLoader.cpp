// nn::atk::detail::SoundArchiveLoader: the files of one sound that were loaded into the heap of a player (PlayerHeapDataManager in the public library).
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_SoundDataManager.h"
namespace nn { namespace atk { namespace detail {
// 0x10f6570 _ZN2nn3atk6detail18SoundArchiveLoaderC2Ev
SoundArchiveLoader::SoundArchiveLoader() : isInitialized(false), isFinalized(true) {}
// 0x10f65d0 _ZN2nn3atk6detail18SoundArchiveLoaderD1Ev
// 0x10f6660 _ZThn24_N2nn3atk6detail18SoundArchiveLoaderD1Ev
// 0x10f66d0 _ZN2nn3atk6detail18SoundArchiveLoaderD0Ev
// OPEN 0x10f6730 _ZThn24_N2nn3atk6detail18SoundArchiveLoaderD0Ev: the two saved registers change places
SoundArchiveLoader::~SoundArchiveLoader() { Finalize(); }
// 0x10f6790 _ZN2nn3atk6detail18SoundArchiveLoader10InitializeEPKNS0_12SoundArchiveE
void SoundArchiveLoader::Initialize(const SoundArchive* p) { if (isInitialized) { return; } isInitialized = true; isFinalized = false; for (int i = 0; i < FileCount; i++) { files[i].id = SoundArchive::InvalidId; files[i].address = nullptr; } SetSoundArchive(p); }
// 0x10f6640 _ZN2nn3atk6detail18SoundArchiveLoader8FinalizeEv
void SoundArchiveLoader::Finalize() { if (isFinalized) { return; } isInitialized = false; isFinalized = true; SetSoundArchive(nullptr); }
// 0x10f6800 _ZN2nn3atk6detail18SoundArchiveLoader14InvalidateDataEPKvS4_
void SoundArchiveLoader::InvalidateData(const void*, const void*) { for (int i = 0; i < FileCount; i++) { files[i].id = SoundArchive::InvalidId; files[i].address = nullptr; } }
// 0x10f6850 _ZN2nn3atk6detail18SoundArchiveLoader21SetFileAddressToTableEjPKv
// 0x10f6a40 _ZThn24_N2nn3atk6detail18SoundArchiveLoader21SetFileAddressToTableEjPKv
const void* SoundArchiveLoader::SetFileAddressToTable(FileId id, const void* address) {
    for (int i = 0; i < FileCount; i++) { if (files[i].id == id) { const void* old = files[i].address; files[i].address = address; return old; } }
    for (int i = 0; i < FileCount; i++) { if (files[i].id == SoundArchive::InvalidId) { files[i].id = id; files[i].address = address; return nullptr; } }
    return nullptr;
}
// 0x10f6be0 _ZNK2nn3atk6detail18SoundArchiveLoader23GetFileAddressFromTableEj
// 0x10f6cf0 _ZThn24_NK2nn3atk6detail18SoundArchiveLoader23GetFileAddressFromTableEj
const void* SoundArchiveLoader::GetFileAddressFromTable(FileId id) const { for (int i = 0; i < FileCount; i++) { if (files[i].id == id) { return files[i].address; } } return nullptr; }
// 0x10f6e20 _ZNK2nn3atk6detail18SoundArchiveLoader18GetFileAddressImplEj
// 0x10f6e30 _ZThn24_NK2nn3atk6detail18SoundArchiveLoader18GetFileAddressImplEj
const void* SoundArchiveLoader::GetFileAddressImpl(FileId id) const { return GetFileAddressFromTable(id); }
} } }
