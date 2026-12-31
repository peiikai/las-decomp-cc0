// build: lto
// Small functions of the memory pools. They are part of others in the game, but only after the loops there were unrolled.
#include "engine/GraphicsResources.h"
#include "engine/NewBuffer.h"

namespace engine {

void freeBuffer(MemoryPool& pool, ptrdiff_t offset) noexcept { pool.free(offset); }

size_t getBufferAlignment(void* device, int usage) {
    nn::gfx::BufferInfo info{};
    info.setDefault();
    info.mUsage = usage;
    return nn::gfx::Buffer::getAlignment(device, info);
}

void writeBuffer(GpuBuffer* buffer, int frame, const void* data, size_t size) {
    memcpy(buffer->map<char>(frame), data, size);
    buffer->unmap();
}

}  // namespace engine
