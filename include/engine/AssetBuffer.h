// What AssetManager::read (0xfbdea0) works with: memory for the bytes of a file and the archive that a file is in. Names are ours.
#pragma once
#include "engine/AssetLoader.h"
#include <new>

namespace engine {

// AssetManager::mUnknownf8: where the memory for files comes from, if not from new.
class AssetAllocator {
public:
    virtual ~AssetAllocator();
    virtual void* allocate(size_t size, size_t align) = 0;      // +0x10
    virtual void free(void* memory) = 0;                        // +0x18
    virtual size_t getFree() = 0;                               // +0x20
};
struct AssetMemoryDeleter {
    void operator()(char* memory) const {               // 0xfc30a0
        if (mAllocator) mAllocator->free(memory);
        else delete[] memory;
    }
    AssetAllocator* mAllocator;
};

// Bytes and what keeps them.
struct AssetBytes {
    AssetBytes() noexcept : mData(nullptr) {}
    AssetBytes(const std::shared_ptr<char>& memory, void* data) noexcept : mMemory(memory), mData(data) {}
    explicit AssetBytes(void* data) noexcept : mData(data) {}
    AssetBytes(const AssetBytes& other) = default;
    AssetBytes& operator=(AssetBytes&& other);          // 0xfc1480
    std::shared_ptr<char> mMemory;
    void* mData;                        // +0x10
};

// The bytes of a file. Up to 64 bytes stay where the caller has them.
struct AssetBuffer : AssetBytes {       // size 0x20
    AssetBuffer() noexcept : mSize(0) {}
    AssetBuffer(void* data, size_t size) noexcept : AssetBytes(data), mSize(data ? size : 0) {}
    AssetBuffer(std::shared_ptr<char> memory, void* data, size_t size) noexcept : AssetBytes(memory, data), mSize(size) {}
    AssetBuffer(const AssetBuffer& other) = default;
    AssetBuffer& operator=(AssetBuffer&& other) {
        AssetBytes::operator=(std::move(other));
        mSize = other.mSize;
        other.mSize = 0;
        return *this;
    }
    void clear() {
        mMemory.reset();
        mData = nullptr;
        mSize = 0;
    }
    static AssetBuffer make(AssetManager& manager, size_t size, size_t align);           // 0xfc1500
    static AssetBuffer make(AssetManager& manager, size_t size, void* small) noexcept;   // 0xfc1440
    size_t mSize;
};

// The same for readers: AssetLoader::unknown7 gets the start of the file and the archive like this.
struct AssetData {              // size 0x20
    AssetData(std::shared_ptr<AssetFile> file, const void* data) : mFile(file), mData(data) {}
    AssetData(const AssetKey& key) : AssetData(key.mFile, key.mPath.mText) { mSize = key.mPath.mLength; }
    AssetData(const AssetBuffer& buffer) : AssetData(reinterpret_cast<const std::shared_ptr<AssetFile>&>(buffer.mMemory), buffer.mData) { mSize = buffer.mSize; }
    std::shared_ptr<AssetFile> mFile;
    const void* mData;                  // +0x10
    size_t mSize;
};

// A key that is moved with its parts copied first.
struct AssetArchiveKey {        // size 0x20
    AssetArchiveKey(std::shared_ptr<AssetFile> file, const char* text) : mFile(file), mText(text) {}
    explicit AssetArchiveKey(const AssetKey& key) : mFile(key.mFile), mText(key.mPath.mText), mLength(key.mPath.mLength) {}
    AssetArchiveKey(AssetArchiveKey&& other);           // 0xfc04e0
    void clear() {
        mFile.reset();
        mText = nullptr;
        mLength = 0;
    }
    std::shared_ptr<AssetFile> mFile;
    const char* mText;                  // +0x10
    size_t mLength;
};

// What kind of file a class is; the one object of it says so.
struct AssetType {
    AssetType() {}
    virtual bool isKind(const AssetType& other) const;          // vtable 0x1b523a8
};
__attribute__((noinline)) inline const AssetType& getFileType() {       // 0xfc4960
    static AssetType type;
    return type;
}

// The file, if it is of the right kind.
struct AssetFilePointer {
    AssetFilePointer() {}
    AssetFilePointer(const std::shared_ptr<AssetState>& file, AssetFile* state) : mFile(std::shared_ptr<AssetFile>(file, state)) {}
    static AssetFilePointer make(std::shared_ptr<AssetState> file);          // 0xfc48e0
    static AssetFilePointer make(const AssetHandle& handle);        // 0xfc03a0
    std::shared_ptr<AssetFile> mFile;
};

}  // namespace engine
