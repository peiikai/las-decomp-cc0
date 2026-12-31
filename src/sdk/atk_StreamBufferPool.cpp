// nn::atk::detail::driver::StreamBufferPool: the memory of the streams in blocks of equal size, one bit for each. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_StreamSoundPlayer.h"
namespace nn { namespace atk { namespace detail {
void PrepareMemory(void* buffer, size_t size);                             // 0x110b1d0
namespace driver {
// OPEN 0x1104b90 _ZN2nn3atk6detail6driver16StreamBufferPool10InitializeEPvmi: only registers
void StreamBufferPool::Initialize(void* p, size_t bufferSize, int blockCount) {
    if (blockCount == 0) { return; } PrepareMemory(p, bufferSize); buffer = p; size = bufferSize; blockSize = bufferSize / blockCount & ~static_cast<size_t>(0x3f); count = blockCount; allocCount = 0; memset(flags, 0, sizeof(flags));
}
// 0x1104bf0 _ZN2nn3atk6detail6driver16StreamBufferPool8FinalizeEv
void StreamBufferPool::Finalize() { buffer = nullptr; size = 0; blockSize = 0; count = 0; }
// 0x1104c00 _ZN2nn3atk6detail6driver16StreamBufferPool5AllocEv
void* StreamBufferPool::Alloc() {
    if (allocCount >= count) { return nullptr; }
    const int byteCount = util::AlignUp(count, 8) / 8;
    for (int i = 0; i < byteCount; i++) {
        const u8 byte = flags[i]; if (byte == 0xff) { continue; } u8 mask = 1;
        for (int bit = 0; bit < 8; bit++, mask <<= 1) { if ((byte & mask) == 0) { flags[i] = byte | mask; allocCount++; const int index = i * 8 + bit; return static_cast<u8*>(buffer) + blockSize * index; } }
    }
    return nullptr;
}
// 0x1104d00 _ZN2nn3atk6detail6driver16StreamBufferPool4FreeEPv
void StreamBufferPool::Free(void* p) {
    const size_t offset = static_cast<u8*>(p) - static_cast<u8*>(buffer); const size_t index = offset / blockSize; const size_t byteIndex = index / 8; const size_t bit = index & 7; const u8 mask = 1 << bit; flags[byteIndex] &= ~mask; allocCount--;
}
} } } }
