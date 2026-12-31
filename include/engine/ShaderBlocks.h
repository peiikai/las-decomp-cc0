#pragma once
// Blocks of a shader program (names are ours).
#include "engine/SceneModel.h"

namespace engine {
void setConstantBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int block, const nn::gfx::Buffer* buffer, size_t size);
void setStorageBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int block, const nn::gfx::Buffer* buffer, size_t size);
void setStorageBlockWide(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int8_t block, const nn::gfx::Buffer* buffer, size_t size);
void setTextureBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, int block, const int64_t* texture, const int64_t* sampler);
}
