// build: lto
// Sets the blocks of a shader program for each stage that uses them. Has no copy of its own in the game: it is always inlined.
#include "engine/SceneModel.h"
#include "engine/ShaderBlocks.h"

namespace nn { namespace gfx {
void setConstants(CommandBuffer* commands, int slot, int stage, const GpuAddress* address, size_t size) noexcept;      // 0x113fe40
void setStorage(CommandBuffer* commands, int slot, int stage, const GpuAddress* address, size_t size) noexcept;        // 0x113feb0
void setTexture(CommandBuffer* commands, int slot, int stage, const int64_t* texture, const int64_t* sampler) noexcept;         // 0x113fdc0
}}  // namespace nn::gfx

namespace engine {

// Sets one block for each shader stage that uses it.
template <class F> static inline void forStages(const int* const& slots, int block, const F& set) {
    if (slots[block * 6] != -1) set(slots[block * 6], 0);
    if (slots[block * 6 + 1] != -1) set(slots[block * 6 + 1], 3);
    if (slots[block * 6 + 2] != -1) set(slots[block * 6 + 2], 4);
    if (slots[block * 6 + 3] != -1) set(slots[block * 6 + 3], 5);
}
void setConstantBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int block, const nn::gfx::Buffer* buffer, size_t size) {
    nn::gfx::GpuAddress address{};
    nn::gfx::getAddress(buffer, &address);
    forStages(slots->mConstants, block, [&](int slot, int stage) { nn::gfx::setConstants(commands, slot, stage, &address, size); });
}
void setStorageBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int block, const nn::gfx::Buffer* buffer, size_t size) {
    nn::gfx::GpuAddress address{};
    nn::gfx::getAddress(buffer, &address);
    forStages(slots->mStorage, block, [&](int slot, int stage) { nn::gfx::setStorage(commands, slot, stage, &address, size); });
}
void setTextureBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int block, const int64_t* texture, const int64_t* sampler) {
    forStages(slots->mTextures, block, [&](int slot, int stage) { nn::gfx::setTexture(commands, slot, stage, texture, sampler); });
}

// The same with the small type that the shader description has.
template <class F> static inline void forStagesWide(const int* const& slots, int8_t block, const F& set) {
    if (slots[long(block) * 6] != -1) set(slots[long(block) * 6], 0);
    if (slots[long(block) * 6 + 1] != -1) set(slots[long(block) * 6 + 1], 3);
    if (slots[long(block) * 6 + 2] != -1) set(slots[long(block) * 6 + 2], 4);
    if (slots[long(block) * 6 + 3] != -1) set(slots[long(block) * 6 + 3], 5);
}
void setStorageBlockWide(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int8_t block, const nn::gfx::Buffer* buffer, size_t size) {
    nn::gfx::GpuAddress address{};
    nn::gfx::getAddress(buffer, &address);
    forStagesWide(slots->mStorage, block, [&](int slot, int stage) { nn::gfx::setStorage(commands, slot, stage, &address, size); });
}

}  // namespace engine
