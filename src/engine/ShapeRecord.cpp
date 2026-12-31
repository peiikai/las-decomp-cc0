// build: lto ShaderBlocks.cpp
// flags: -g
// Writes the state that one shape needs into a command list, for the usual pass.
#include "engine/SceneModel.h"
#include "engine/ShapeBinding.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x102f2c0 _ZN6engine13ShapeRenderer6recordEPN2nn3gfx13CommandBufferEPNS_9DrawShapeE
USED void ShapeRenderer::record(nn::gfx::CommandBuffer* commands, DrawShape* shape) {
    const ShadingInfo* const* info = shape->mMaterial->mInfo;
    const ShaderSlots* slots = getSlots(shape->mMaterial, info);
    bindProgram(slots, commands);
    bindOwnVertices(this, commands, shape->mSubMesh, shape->mShape);
    MaterialShader* shader = shape->mMaterial->mShader;
    bindMaterialBlock(commands, slots, shader);
    shader->bindSkeleton(commands, shape->mFrame, slots, shape->mSkeleton);
    shape->mMaterial->bind(commands, shape->mFrame, slots);
    const BlockOwner* skeleton = shape->mSkeleton;
    int block = (*info)->mSkeletonBlock;
    const nn::gfx::Buffer* buffer = getFrameBlock(reinterpret_cast<const uint8_t*>(skeleton->mBlock), shape->mFrame);
    if (block >= 0 && skeleton->mFlags & 1) setStorageBlock(commands, slots, block, buffer, skeleton->mStorageSize);
    const DrawTextures* textures = shape->mTextures;
    if (textures->mTexture && textures->mSampler) {
        const int64_t* sampler = textures->mSampler;
        const int64_t* texture = reinterpret_cast<const int64_t*>(textures->mTexture + 0x58);
        int environment = shape->mMaterial->mShader->getEnvironmentBlock();
        if (environment != -1) {
            setTextureBlock(commands, slots, environment, texture, sampler);
        }
    }
    bindOwn(this, commands, shape->mFrame, slots, info);
}

}  // namespace engine
