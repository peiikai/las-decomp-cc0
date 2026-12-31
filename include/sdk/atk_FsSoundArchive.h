// nn::atk::FsSoundArchive: a sound archive that stays in its file. The names follow older sound libraries of the same family.
#pragma once
#include "sdk/atk_SoundArchiveFile.h"
#include "sdk/atk_Stream.h"
namespace nn {
namespace os { struct MutexType { u64 data[4]; }; void InitializeMutex(MutexType*, bool, int) noexcept; void FinalizeMutex(MutexType*) noexcept; void LockMutex(MutexType*) noexcept; void UnlockMutex(MutexType*) noexcept; }
namespace atk {
class FsSoundArchive : public SoundArchive {                               // table 0x1c52ba8: a sound archive that stays in its file
public:
    enum FileAccessMode : u8 { FileAccessMode_Always, FileAccessMode_InFunction };
    FsSoundArchive(); virtual ~FsSoundArchive();
    bool Open(const char* path); void Close(); bool LoadHeader(void* buffer, size_t size); bool LoadLabelStringData(void* buffer, size_t size);
    virtual const void* GetFileAddress(FileId id) const; virtual size_t GetRequiredStreamBufferSize() const; virtual void FileAccessBegin() const; virtual void FileAccessEnd() const;
protected:
    virtual detail::fnd::FileStream* OpenStream(void* buffer, size_t size, size_t begin, size_t length) const; virtual detail::fnd::FileStream* OpenExtStream(void* buffer, size_t size, const char* path, void* cacheBuffer, size_t cacheSize) const;
private:
    struct Mutex { Mutex() { os::InitializeMutex(&mutex, true, 0); } ~Mutex() { os::FinalizeMutex(&mutex); } void Lock() { os::LockMutex(&mutex); } void Unlock() { os::UnlockMutex(&mutex); } os::MutexType mutex; };
    detail::SoundArchiveFileReader fileReader; mutable detail::fnd::FileStreamImpl stream; bool isOpened; FileAccessMode accessMode; mutable int openCount; char filePath[FilePathMax]; mutable Mutex lock;   // 0x2a0, 0x2e8, 0x368, 0x369, 0x36c, 0x370, 0x5f0
};
} }
