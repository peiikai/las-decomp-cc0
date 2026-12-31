#pragma once
// The parts of nn::gfx and nn::os that recording a frame needs. nn::gfx names follow what the functions do.
#include <stddef.h>
#include <stdint.h>

struct NVNcommandBuffer;
namespace nn {
class TimeSpan { public: int64_t mNanoSeconds; };
namespace os {
class Tick {
public:
    Tick operator-(Tick other) const { return Tick{mValue - other.mValue}; }
    int64_t mValue;
};
Tick GetSystemTick();
TimeSpan ConvertToTimeSpan(Tick);
}   // namespace os
namespace gfx {
struct CommandBufferInfoData { bool mOneTime; bool mUnknown1; int8_t mQueues, mUnknown3; uint32_t mUnknown4; uint64_t mReserved[3]; };
class CommandBufferInfo : public CommandBufferInfoData { public: void setDefault() noexcept; };     // 0x113deb0
class CommandBuffer {       // size 0xe8
public:
    CommandBuffer() noexcept;           // 0x113e690
    ~CommandBuffer() noexcept;          // 0x113e6d0
    void initialize(void* device, const CommandBufferInfo& info) noexcept;      // 0x113e6e0
    void copyCommands(const CommandBuffer* other) noexcept;     // 0x113fba0
    void finalize(void* device) noexcept;       // 0x113e7f0
    static size_t getMemoryAlignment(void* device) noexcept;            // 0x113e610
    static size_t getControlAlignment(void* device) noexcept;           // 0x113e650
    void reset() noexcept;              // 0x113e890
    void addCommandMemory(void* pool, ptrdiff_t offset, size_t size) noexcept;      // 0x113e850
    void addControlMemory(void* memory, size_t size) noexcept;      // 0x113e870
    void begin() noexcept;              // 0x113e8a0
    void end() noexcept;                // 0x113e900
    uint64_t mUnknown0[23];
    struct ::NVNcommandBuffer* mNvn;      // +0xb8
    uint64_t mUnknownc0[5];
};
struct GpuAddress { uintptr_t mAddress; uint64_t mUnknown; };
struct Fence { uint8_t mData[0x58]; };
struct Semaphore { uint8_t mData[0x58]; };
class SwapChain {
public:
    SwapChain() noexcept;       // 0x1146f50
    ~SwapChain() noexcept;      // 0x1146f70
    void acquireNextScanBuffer(int* index, Semaphore* semaphore, Fence* fence) noexcept;    // 0x1147380
    uint8_t mData[0x628];
};
class Buffer; class Texture;
void setDescriptorPool(CommandBuffer* commands, const void* pool) noexcept;     // 0x113fbe0
void invalidate(CommandBuffer* commands, int what) noexcept;        // 0x113fb50
void flushMemory(CommandBuffer* commands, int access) noexcept;     // 0x113fb20
void getAddress(const Buffer* buffer, GpuAddress* address) noexcept;        // 0x113e5b0
void writeTimestamp(CommandBuffer* commands, const GpuAddress& address) noexcept;   // 0x113fc30
}}  // namespace nn::gfx

// Functions of the NVN driver, looked up when the game starts.
struct NVNcommandBuffer;
extern "C" {
extern void (*nvnCommandBufferSetShaderScratchMemory)(NVNcommandBuffer* commands, const void* pool, ptrdiff_t offset, size_t size);      // at 0x1cd82b8
extern void (*nvnDeviceGetInteger)(const void* device, int what, int* value);       // at 0x1cd7448
}

namespace nn { namespace gfx {
struct MemoryRange { ptrdiff_t mOffset; size_t mSize; };
inline void setScratchMemory(NVNcommandBuffer* commands, const void* pool, ptrdiff_t offset, size_t size) noexcept {
    nvnCommandBufferSetShaderScratchMemory(commands, pool, offset, size);
}
inline void acquire(SwapChain& chain, int* index, Semaphore* semaphores, Fence* fences, int frame) {
    chain.acquireNextScanBuffer(index, &semaphores[frame], &fences[frame]);
}
inline void getInteger(const void* device, int what, int* value) noexcept { nvnDeviceGetInteger(device, what, value); }
}}  // namespace nn::gfx
