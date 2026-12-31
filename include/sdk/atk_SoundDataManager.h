// nn::atk: the two owners of loaded sound files. SoundDataManager keeps a table with an address for each file of the archive; detail::SoundArchiveLoader (PlayerHeapDataManager in the public library) keeps the nine files that one sound can need.
#pragma once
#include "sdk/atk_FileManager.h"
#include "sdk/atk_Channel.h"
namespace nn { namespace atk {
namespace detail { class FileAddressHook { public: virtual ~FileAddressHook() {} virtual const void* GetFileAddress(u32 id) = 0; }; }   // the name is ours
class SoundDataManager : public detail::driver::DisposeCallback, public detail::FileManager {   // tables 0x1c52f58, 0x1c52f98, 0x240 bytes
public:
    SoundDataManager(); virtual ~SoundDataManager() {} size_t GetRequiredMemorySize(const SoundArchive* archive) const; bool Initialize(const SoundArchive* archive, void* buffer, size_t size); void Finalize();   // 0x10e4ae0, 0x10e4b40, 0x10e4bc0, 0x10e4bf0, 0x10e4ce0
    virtual void InvalidateData(const void* begin, const void* end); virtual const void* SetFileAddressToTable(FileId id, const void* address); virtual const void* GetFileAddressFromTable(FileId id) const; virtual const void* GetFileAddressImpl(FileId id) const;   // 0x10e4d50, 0x10e4fa0, 0x10e4fe0, 0x10e4ec0
    const void* GetFileAddress(FileId id) const;                           // 0x10e4eb0
    struct FileAddressTable { u32 count; const void* address[1]; }; FileAddressTable* fileTable; detail::FileAddressHook* fileHook;   // 0x230, 0x238
};
namespace detail {
class SoundArchiveLoader : public driver::DisposeCallback, public FileManager {   // tables 0x1c53928, 0x1c53968, 0x2c8 bytes
public:
    SoundArchiveLoader(); virtual ~SoundArchiveLoader(); void Initialize(const SoundArchive* archive); void Finalize();   // 0x10f6570, 0x10f65d0, 0x10f6790, 0x10f6640
    virtual void InvalidateData(const void* begin, const void* end); virtual const void* SetFileAddressToTable(FileId id, const void* address); virtual const void* GetFileAddressFromTable(FileId id) const; virtual const void* GetFileAddressImpl(FileId id) const;   // 0x10f6800, 0x10f6850, 0x10f6be0, 0x10f6e20
    enum { FileCount = 9 }; struct File { FileId id; const void* address; }; File files[FileCount]; bool isInitialized, isFinalized;   // 0x230, 0x2c0
};
} } }
