// nn::atk::detail::fnd: streams of bytes: a file, a cache in front of it, and memory. Class names follow the public library, the rest are guesses.
#pragma once
#include "sdk/atk_Result.h"
namespace nn {
namespace fs {
struct FileHandle { void* handle; }; struct WriteOption { int flags; };
Result OpenFile(FileHandle*, const char*, int); void CloseFile(FileHandle); Result ReadFile(size_t*, FileHandle, s64, void*, size_t); Result WriteFile(FileHandle, s64, const void*, size_t, const WriteOption&); Result GetFileSize(s64*, FileHandle);
}
namespace atk { namespace detail { namespace fnd {
struct FndResult { enum : u32 { Ok = 0, False = 1, NotSupported = 0x80000000, IoError = 0x81000000, NotFound = 0x81000001, NoSpace = 0x81000002, Locked = 0x81000003 }; bool IsFailed() const { return static_cast<s32>(value) < 0; } u32 value; };
class Stream {
public:
    enum SeekOrigin { SeekOrigin_Begin, SeekOrigin_End, SeekOrigin_Current };
    virtual ~Stream() {} virtual void Close() = 0; virtual bool IsOpened() const = 0;                          // 0x10, 0x18
    virtual size_t Read(void* buffer, size_t length, FndResult* result) = 0; virtual size_t Write(const void* buffer, size_t length, FndResult* result) = 0;   // 0x20, 0x28
    virtual FndResult Seek(s64 offset, SeekOrigin origin) = 0; virtual size_t GetCurrentPosition() const = 0; virtual size_t GetSize() const = 0;   // 0x30, 0x38, 0x40
    virtual bool CanRead() const = 0; virtual bool CanWrite() const = 0; virtual bool CanSeek() const = 0;     // 0x48, 0x50, 0x58
};
class AccessCallback { public: virtual void OnBeginAccess(void* argument) = 0; virtual void OnEndAccess(void* argument) = 0; };
class StreamCache {                                                        // table 0x1c54828, 0x40 bytes
public:
    StreamCache(); virtual ~StreamCache() {} void Initialize(Stream* stream, void* buffer, size_t size); void Finalize();   // 0x1116b00, 0x1116b30, 0x1116b50
    bool IsInitialized() const { return stream != nullptr && buffer != nullptr && size != 0; }
    size_t Read(void* data, size_t length, FndResult* result, AccessCallback* callback, void* argument); size_t Write(const void* data, size_t length, FndResult* result);   // 0x1116b70, 0x1117000
    FndResult Seek(s64 offset, Stream::SeekOrigin origin); size_t GetCurrentPosition() const { return position; } size_t GetCachePosition() const { return cachePosition; } size_t GetCachedLength() const { return cachedLength; }   // 0x1117360
private:
    enum LastAccess : u8 { LastAccess_None, LastAccess_Read, LastAccess_Write };
    bool IsCacheUsed() const { return cachedLength != 0; }
    size_t ReadCache(void* data, size_t count); FndResult SeekStream(s64 target); FndResult WriteBack(); bool IsFlushNeeded() const; void ClearCache() { cachePosition = 0xffffffff; cachedLength = 0; }
    Stream* stream; s64 position; char* buffer; size_t size; s64 cachePosition; size_t cachedLength; u8 access;   // 8, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38
};
class FileStream : public Stream {
public:
    enum OpenMode { OpenMode_Read = 1, OpenMode_Write = 2, OpenMode_ReadWrite = 3, OpenMode_4 = 4, OpenMode_5 = 5, OpenMode_WriteAppend = 6 };
    virtual FndResult Open(const char* path, OpenMode mode) = 0; virtual void Flush() = 0; virtual void EnableCache(void* buffer, size_t size) = 0; virtual void DisableCache() = 0;   // 0x60, 0x68, 0x70, 0x78
    virtual bool IsCacheEnabled() const = 0; virtual int GetIoBufferAlignment() const = 0; virtual bool CanSetFsAccessLog() const = 0; virtual void* SetFsAccessLog(AccessCallback* log) = 0;   // 0x80, 0x88, 0x90, 0x98
    virtual size_t GetCachePosition() = 0; virtual size_t GetCachedLength() = 0;   // 0xa0, 0xa8
};
enum : s64 { InvalidPosition = 0xffffffff };
class FileStreamImpl : public FileStream {                                 // table 0x1c545d8, 0x80 bytes
public:
    class DirectStream : public Stream {                                   // table 0x1c546b8: the file without the cache
    public:
        DirectStream() : owner(nullptr) {} explicit DirectStream(FileStreamImpl* p) : owner(p) {}
        virtual void Close(); virtual bool IsOpened() const; virtual size_t Read(void* buffer, size_t length, FndResult* result); virtual size_t Write(const void* buffer, size_t length, FndResult* result);
        virtual FndResult Seek(s64 offset, SeekOrigin origin); virtual size_t GetCurrentPosition() const; virtual size_t GetSize() const; virtual bool CanRead() const; virtual bool CanWrite() const; virtual bool CanSeek() const;
        FileStreamImpl* owner;
    };
    FileStreamImpl(); virtual ~FileStreamImpl() {} virtual void Close(); virtual bool IsOpened() const;          // 0x11160f0
    virtual size_t Read(void* buffer, size_t length, FndResult* result); virtual size_t Write(const void* buffer, size_t length, FndResult* result);   // 0x1115eb0, 0x1115f30
    virtual FndResult Seek(s64 offset, SeekOrigin origin); virtual size_t GetCurrentPosition() const; virtual size_t GetSize() const;   // 0x1115fa0, 0x1116520, 0x1116290
    virtual bool CanRead() const; virtual bool CanWrite() const; virtual bool CanSeek() const;
    virtual FndResult Open(const char* path, OpenMode mode); virtual void Flush(); virtual void EnableCache(void* buffer, size_t size); virtual void DisableCache();   // 0x1116150, 0x1116240, 0x1116040, 0x11160d0
    virtual bool IsCacheEnabled() const; virtual int GetIoBufferAlignment() const; virtual bool CanSetFsAccessLog() const; virtual void* SetFsAccessLog(AccessCallback* log); virtual size_t GetCachePosition(); virtual size_t GetCachedLength();   // 0x1116560, .., 0x11165b0, 0x11165f0
    void ValidateAlignment(const void* buffer) const;                      // 0x11160e0
    size_t ReadDirect(void* buffer, size_t length, FndResult* result); size_t WriteDirect(const void* buffer, size_t length, FndResult* result); FndResult SeekDirect(s64 offset, SeekOrigin origin);   // 0x1116300, 0x1116390, 0x1116420
    fs::FileHandle handle; bool isOpened; mutable s64 fileSize; s64 position; StreamCache cache; DirectStream direct; AccessCallback* log;   // 8, 0x10, 0x18, 0x20, 0x28, 0x68, 0x78
};
class PartialStream : public FileStream {                                  // table 0x1c54748: a part of another file stream
public:
    PartialStream(); PartialStream(FileStream* stream, s64 begin, s64 size); virtual ~PartialStream(); virtual void Close(); virtual bool IsOpened() const;   // 0x1116890, 0x11168a0
    virtual size_t Read(void* buffer, size_t length, FndResult* result); virtual size_t Write(const void* buffer, size_t length, FndResult* result);
    virtual FndResult Seek(s64 offset, SeekOrigin origin); virtual size_t GetCurrentPosition() const; virtual size_t GetSize() const; virtual bool CanRead() const; virtual bool CanWrite() const; virtual bool CanSeek() const;
    virtual FndResult Open(const char* path, OpenMode mode); virtual void Flush(); virtual void EnableCache(void* buffer, size_t size); virtual void DisableCache(); virtual bool IsCacheEnabled() const; virtual int GetIoBufferAlignment() const;
    virtual bool CanSetFsAccessLog() const; virtual void* SetFsAccessLog(AccessCallback* log); virtual size_t GetCachePosition(); virtual size_t GetCachedLength();
    FileStream* stream; s64 begin; s64 size;              // 8, 0x10, 0x18
};
class MemoryStream : public FileStream {                                   // table 0x1c53f78
public:
    MemoryStream(const void* data, size_t size); virtual ~MemoryStream() {} virtual void Close(); virtual bool IsOpened() const { return data != nullptr; }   // 0x110a8e0, 0x110a9d0, 0x110a900, 0x110a9f0
    virtual size_t Read(void* buffer, size_t length, FndResult* result); virtual size_t Write(const void*, size_t, FndResult*) { return 0; }   // 0x110a910, 0x110aa00
    virtual FndResult Seek(s64 offset, SeekOrigin origin); virtual size_t GetCurrentPosition() const { return position; } virtual size_t GetSize() const { return size; }   // 0x110a970, 0x110aa10, 0x110aa20
    virtual bool CanRead() const { return true; } virtual bool CanWrite() const { return false; } virtual bool CanSeek() const { return true; }   // 0x110aa30 .. 0x110aa50
    virtual FndResult Open(const char*, OpenMode) { return FndResult{ FndResult::NotSupported }; } virtual void Flush() {} virtual void EnableCache(void*, size_t) {} virtual void DisableCache() {}   // 0x110aa60 .. 0x110aa90
    virtual bool IsCacheEnabled() const { return false; } virtual int GetIoBufferAlignment() const { return 1; } virtual bool CanSetFsAccessLog() const { return false; } virtual void* SetFsAccessLog(AccessCallback*) { return nullptr; }   // 0x110aaa0 .. 0x110aad0
    virtual size_t GetCachePosition() { return 0; } virtual size_t GetCachedLength() { return 0; }   // 0x110aae0, 0x110aaf0
    const char* data; size_t size, position;                               // 8, 0x10, 0x18
};
} } } }
