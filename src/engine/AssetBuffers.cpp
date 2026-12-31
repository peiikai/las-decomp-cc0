// build: lto AssetBufferUsers.cpp AssetFilePointer.cpp AssetManager.cpp
// flags: -g
// level: O3
// Helpers of AssetManager::read. Names are ours.
#include "engine/AssetBuffer.h"
#include <algorithm>

namespace engine {

struct AssetMemory {
    char* mMemory;
    char* mData;
};
static inline char* allocateMemory(AssetAllocator* allocator, size_t size, size_t align, char** out) noexcept {
    char *memory, *data;
    try {
        if (allocator) {
            memory = data = static_cast<char*>(allocator->allocate(size, align));
        } else {
            memory = new char[size + align - 1];
            data = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(memory) + align - 1) / align * align);
        }
    } catch (const std::bad_alloc&) {
        memory = data = nullptr;
    }
    *out = memory;
    if (!memory) return nullptr;
    return data;
}
bool makeRoom(AssetManager& manager, size_t size);      // 0xfc2f90

// 0x0fc1500 _ZN6engine11AssetBuffer4makeERNS_12AssetManagerEmm
AssetBuffer AssetBuffer::make(AssetManager& manager, size_t size, size_t align) {
    std::lock_guard<std::recursive_mutex> lock(manager.mReaderMutex);
    AssetAllocator* allocator = static_cast<AssetAllocator*>(manager.mUnknownf8);
    align = std::max<size_t>(align, 8);
    AssetMemory memory;
    memory.mData = allocateMemory(allocator, size, align, &memory.mMemory);
    if (!memory.mData) {
        if (!makeRoom(manager, size + align - 1)) return AssetBuffer();
        memory.mData = allocateMemory(static_cast<AssetAllocator*>(manager.mUnknownf8), size, align, &memory.mMemory);
        if (!memory.mData) return AssetBuffer();
    }
    std::shared_ptr<char> shared(memory.mMemory, AssetMemoryDeleter{allocator});
    return AssetBuffer(shared, memory.mData, size);
}
// 0x0fc1440 _ZN6engine11AssetBuffer4makeERNS_12AssetManagerEmPv
__attribute__((noinline)) AssetBuffer AssetBuffer::make(AssetManager& manager, size_t size, void* small) noexcept {
    if (size <= 0x40) return AssetBuffer(small, size);
    return make(manager, size, size_t(8));
}

// The game's copy (0xfc1480) is counted in a family.
__attribute__((noinline)) AssetBytes& AssetBytes::operator=(AssetBytes&& other) {
    mMemory = std::move(other.mMemory);
    mData = other.mData;
    other.mData = nullptr;
    return *this;
}

// OPEN 0x0fc04e0 _ZN6engine15AssetArchiveKeyC2EOS0_: lost with __release_shared 1000 6
__attribute__((noinline)) AssetArchiveKey::AssetArchiveKey(AssetArchiveKey&& other) : AssetArchiveKey(other.mFile, other.mText) {
    mLength = other.mLength;
    other.clear();
}

void waitFor(AssetPending* pending);        // 0x3dc20
// 0x0fc03a0 _ZN6engine16AssetFilePointer4makeERKNS_11AssetHandleE
AssetFilePointer AssetFilePointer::make(const AssetHandle& handle) {
    AssetPending* pending = handle.mPending.get();
    return pending ? (waitFor(pending), make(pending->mFile)) : make(handle.mFile);
}

}  // namespace engine
