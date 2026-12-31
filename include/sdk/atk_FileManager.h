// nn::atk::detail::FileManager: brings the files of a sound (sequence, bank, waves) into memory. The public library calls it SoundArchiveLoader; that name was given to another class here before, so ours stays.
#pragma once
#include "sdk/atk_SoundArchiveFile.h"
namespace nn { namespace atk {
class SoundMemoryAllocatable {                                             // where the loaded files go
public:
    typedef void (*DisposeCallback)(void* p, size_t size, void* argument);
    virtual ~SoundMemoryAllocatable() {} virtual void* Alloc(size_t size) = 0; virtual void* Alloc(size_t size, DisposeCallback callback, void* argument) = 0; virtual size_t GetAllocateSize(size_t size, bool needsSignature) = 0;
};
namespace detail {
void FlushDataCache(void* p, size_t size);                                 // 0x10f2910
class FileManager {                                                        // table 0x1c533a8, 0x2a8 bytes in the classes that hold it
public:
    typedef SoundArchive::ItemId ItemId; typedef SoundArchive::FileId FileId;
    enum { LoadFlag_Sequence = 1, LoadFlag_WaveSound = 2, LoadFlag_Bank = 4, LoadFlag_WaveArchive = 8 }; enum { SignatureIndividualWave = 0x56574946 };   // "FIWV"
    FileManager(); virtual ~FileManager(); void SetSoundArchive(const SoundArchive* archive); bool IsAvailable() const { if (archive == nullptr) { return false; } return archive->IsAvailable(); }   // 0x10edfd0, 0x10edff0, 0x10ee020
    bool LoadData(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize); bool LoadData(const char* name, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize);   // 0x10ee030, 0x10ee950
    bool IsDataLoaded(const char* name, u32 loadFlag) const; bool IsDataLoaded(ItemId id, u32 loadFlag) const; const void* GetFile(ItemId id) const;   // 0x10ef5a0, 0x10ef5e0, 0x10efc20
    bool LoadWaveArchiveByBankFile(const void* bankFile, SoundMemoryAllocatable* allocator); bool LoadWaveArchiveByWaveSoundFile(const void* file, u32 index, SoundMemoryAllocatable* allocator);   // 0x10efd20, 0x10efe30
    virtual const void* SetFileAddressToTable(FileId id, const void* address) = 0; virtual const void* GetFileAddressFromTable(FileId id) const = 0; virtual const void* GetFileAddressImpl(FileId id) const = 0;
    const void* GetFileAddressFromSoundArchive(FileId id) const;           // 0x10efc00
    struct IndividualWaveInfo { IndividualWaveInfo(u32 file, u32 wave) : signature(SignatureIndividualWave), fileId(file), waveIndex(wave) {} u32 signature, fileId, waveIndex, padding[13]; };   // 0x40 bytes in front of a wave
    bool LoadSequenceSound(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize); bool LoadAdvancedWaveSound(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize); bool LoadWaveSound(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize, ItemId setId); bool LoadStreamSoundPrefetch(ItemId id, SoundMemoryAllocatable* allocator, size_t loadBlockSize) { return LoadImpl(archive->GetItemPrefetchFileId(id), allocator, loadBlockSize, true) != nullptr; }   // 0x10ee260, 0x10ee3a0, 0x10ee480
    bool LoadBank(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize); bool LoadWaveArchive(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize) { if (loadFlag & LoadFlag_WaveArchive) { if (LoadImpl(archive->GetItemFileId(id), allocator, loadBlockSize, true) == nullptr) { return false; } } return true; }   // 0x10ee670
    bool LoadGroup(ItemId id, SoundMemoryAllocatable* allocator, size_t loadBlockSize) { const void* file = LoadImpl(archive->GetItemFileId(id), allocator, loadBlockSize, true); if (file == nullptr) { return false; } return LoadGroupItems(file, allocator, loadBlockSize); }
    bool LoadSoundGroup(ItemId id, SoundMemoryAllocatable* allocator, u32 loadFlag, size_t loadBlockSize); bool LoadGroupItems(const void* file, SoundMemoryAllocatable* allocator, size_t loadBlockSize);   // 0x10ee840, 0x10eeee0
    const void* LoadImpl(FileId id, SoundMemoryAllocatable* allocator, size_t loadBlockSize, bool needsSignature); bool LoadIndividualWave(ItemId waveArchiveId, u32 waveIndex, SoundMemoryAllocatable* allocator, size_t loadBlockSize); const void* LoadWaveArchiveTable(ItemId waveArchiveId, SoundMemoryAllocatable* allocator, size_t loadBlockSize);   // 0x10ee9a0, 0x10eeac0, 0x10eec40
    bool LoadGroupItemsEx(const class GroupFileReader& reader, SoundMemoryAllocatable* allocator, size_t loadBlockSize);
    size_t ReadFile(FileId id, void* buffer, size_t size, int offset, size_t loadBlockSize);   // 0x10eedb0
    void SetWaveArchiveTableWithSequence(ItemId id, SoundMemoryAllocatable* allocator); void SetWaveArchiveTableWithWaveSound(ItemId id, SoundMemoryAllocatable* allocator); void SetWaveArchiveTable(ItemId waveArchiveId, SoundMemoryAllocatable* allocator);   // 0x10ef190, 0x10ef3a0, 0x10ef460
    void SetWaveArchiveTableWithBank(ItemId id, SoundMemoryAllocatable* allocator); bool LoadWave(ItemId waveArchiveId, u32 waveIndex, SoundMemoryAllocatable* allocator, size_t loadBlockSize);
    bool IsSequenceSoundLoaded(ItemId id, u32 loadFlag) const; bool IsWaveSoundLoaded(ItemId id, u32 loadFlag) const; bool IsBankLoaded(ItemId id, u32 loadFlag) const; bool IsWaveArchiveLoaded(ItemId id, u32 waveIndex) const; bool IsSoundGroupLoaded(ItemId id, u32 loadFlag) const;   // 0x10ef740, 0x10ef850, 0x10ef940, 0x10efa20, 0x10efb20
    const SoundArchive* archive; char streamBuffer[0x200]; UNKNOWN(210, 0x218);   // 8, 0x10
};
} } }
