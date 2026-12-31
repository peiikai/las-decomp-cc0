// build: lto ShaderBlocks.cpp ResDic.cpp
// flags: -g
// Finds the blocks and samplers of a shader by name.
#include "engine/SceneModel.h"
#include "engine/ShaderBlocks.h"

namespace engine {


// 0x0fdf260 _ZN6engine11findSamplerEPKNS_11ShadingInfoEPKc
__attribute__((used)) int findSampler(const ShadingInfo* info, const char* name) noexcept { return findName(info->mSamplerNames, name); }

static inline const nn::gfx::Buffer* getSkeletonBuffer(const BlockOwner* skeleton, int frame) {
    const uint8_t* blocks = reinterpret_cast<const uint8_t*>(skeleton->mBlock);
    return blocks ? reinterpret_cast<const nn::gfx::Buffer*>(blocks + long(frame) * 0x48) : nullptr;
}

// 0x0fdecd0 _ZN6engine14MaterialShader12bindSkeletonEPN2nn3gfx13CommandBufferEiPKNS_11ShaderSlotsEPKNS_10BlockOwnerE
__attribute__((used)) void MaterialShader::bindSkeleton(nn::gfx::CommandBuffer* commands, int frame, const ShaderSlots* slots, const BlockOwner* skeleton) noexcept {
    int block = mInfo->mSkeletonConstants;
    if (block >= 0 && skeleton->mFlags & 1) {
        setConstantBlock(commands, slots, block, getSkeletonBuffer(skeleton, frame), skeleton->mStorageSize);
        return;
    }
    const nn::util::ResDic* names = mMaterial->mInfo->mBlockNames;
    block = findName(names, "Skeleton");
    if (block != -1 && skeleton->mFlags & 1) {
        setConstantBlock(commands, slots, block, getSkeletonBuffer(skeleton, frame), skeleton->mStorageSize);
    }
}

}  // namespace engine
