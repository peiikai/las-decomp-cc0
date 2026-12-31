#pragma once
// What the shape renderers share when they write their state (names are ours). Each source has its own copy, as the counts differ.
#include "engine/SceneModel.h"
#include "engine/ShaderBlocks.h"

namespace engine {

void bindProgram(const ShaderSlots* slots, nn::gfx::CommandBuffer* commands) noexcept;      // 0x113c000
void bindVertices(void* resource, nn::gfx::CommandBuffer* commands, int subMesh, const BlockOwner* shape) noexcept;      // 0x1030cb0
void bindSkeleton(nn::gfx::CommandBuffer* commands, int frame, const ShaderSlots* slots, int8_t block, const BlockOwner* skeleton) noexcept;     // 0x1031770
void bindOwn(ShapeRenderer* renderer, nn::gfx::CommandBuffer* commands, int frame, const ShaderSlots* slots, const ShadingInfo* const* info);    // 0x1030eb0

static inline const ShaderSlots* getSlots(const DrawMaterial* material, const ShadingInfo* const* info) {
    if (material->mSlots) return material->mSlots;
    return (*info)->mProgram == -1 ? nullptr : &(*info)->mPrograms[(*info)->mProgram];
}
static inline size_t getMaterialBlockSize(const ShadingInfo* info) {
    return info->mMaterialBlock < 0 ? 0 : info->mBlocks[info->mMaterialBlock].mSize;
}
static inline const nn::gfx::Buffer* getFrameBlock(const uint8_t* blocks, long frame) {
    return blocks ? reinterpret_cast<const nn::gfx::Buffer*>(blocks + frame * 0x48) : nullptr;
}
// Both ways give the same block; the game still reads the count of views, as the two are only merged at the very end.
static inline const nn::gfx::Buffer* getShapeBlock(const BlockOwner* shape, int frame) {
    if (shape->mViewCount) return shape->mShapeBlocks ? reinterpret_cast<const nn::gfx::Buffer*>(shape->mShapeBlocks) + frame : nullptr;
    return getFrameBlock(shape->mShapeBlocks, frame);
}
static inline void bindMaterialBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, const MaterialShader* shader) {
    int block = shader->mInfo->mMaterialBlock;
    if (block >= 0 && shader->mMaterial->mFlags & 1) {
        const BlockOwner* material = shader->mMaterial;
        setConstantBlock(commands, slots, block, material->mBlock, getMaterialBlockSize(material->mInfo));
    }
}
static inline void bindShapeBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, const MaterialShader* shader, const BlockOwner* const& shape, int frame) {
    int block = shader->mInfo->mShapeBlock;
    if (block >= 0 && shape->mFlags & 1) setConstantBlock(commands, slots, block, getShapeBlock(shape, frame), 0x100);
}
static inline void bindOwnVertices(const ShapeRenderer* renderer, nn::gfx::CommandBuffer* commands, int subMesh, const BlockOwner* shape) {
    bindVertices(renderer->mResource, commands, subMesh, shape);
}

void bindOther(ShapeRenderer* renderer, nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, const BlockOwner* view, const ShadingInfo* const* info);     // 0x102fd20
void bindOne(ShapeRenderer* renderer, nn::gfx::CommandBuffer* commands, int frame, uint64_t block, const ShaderSlots* slots, const ShadingInfo* info);     // 0x1030670
int findSampler(const ShadingInfo* info, const char* name) noexcept;        // 0xfdf260

static inline void bindViewBlock(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, const MaterialShader* shader, const BlockOwner* const& view, int frame) {
    int block = shader->mInfo->mViewBlock;
    if (block >= 0 && view->mFlags & 1) {
        setConstantBlock(commands, slots, block, getFrameBlock(reinterpret_cast<const uint8_t*>(view->mBlock), frame), view->mViewSize);
    }
}
static inline void bindAll(ShapeRenderer* renderer, nn::gfx::CommandBuffer* commands, int frame, const ShaderSlots* slots, const ShadingInfo* const* info) {
    const ShadingInfo* own = *info;
    for (ShaderBlockSource* block : renderer->mUnknown8) bindOne(renderer, commands, frame, reinterpret_cast<uint64_t>(block), slots, own);
}

}  // namespace engine
