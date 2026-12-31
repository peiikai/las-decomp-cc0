// build: lto ShaderBlocks.cpp
// flags: -g
// Writes the state of one shape for the pass that reads the depth picture. Its counts differ from those of ShapeRecord.cpp, so it is a source of its own.
#include "engine/SceneModel.h"
#include "engine/ShapeBinding.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x103db30 _ZN6engine18OtherShapeRenderer6recordEPN2nn3gfx13CommandBufferEPNS_9DrawShapeE
USED void OtherShapeRenderer::record(nn::gfx::CommandBuffer* commands, DrawShape* shape) {
    const ShadingInfo* const* info = shape->mMaterial->mInfo;
    const ShaderSlots* slots = getSlots(shape->mMaterial, info);
    bindProgram(slots, commands);
    bindOwnVertices(this, commands, shape->mSubMesh, shape->mShape);
    MaterialShader* shader = shape->mMaterial->mShader;
    bindMaterialBlock(commands, slots, shader);
    shader->bindSkeleton(commands, shape->mFrame, slots, shape->mSkeleton);
    bindShapeBlock(commands, slots, shader, shape->mShape, shape->mFrame);
    shape->mMaterial->bind(commands, shape->mFrame, slots);
    bindSkeleton(commands, shape->mFrame, slots, (*info)->mSkeletonBlock, shape->mSkeleton);
    bindOwn(this, commands, shape->mFrame, slots, info);
}

// 0x103de20 _ZN6engine18OtherShapeRenderer4bindEPN2nn3gfx13CommandBufferEPNS_9DrawShapeE
USED void OtherShapeRenderer::bind(nn::gfx::CommandBuffer* commands, DrawShape* shape) {
    const ShadingInfo* const* info = shape->mMaterial->mInfo;
    const ShaderSlots* slots = shape->mMaterial->mSlots;
    bindOther(this, commands, slots, shape->mView, info);
    bindViewBlock(commands, slots, shape->mMaterial->mShader, shape->mView, shape->mFrame);
    bindAll(this, commands, shape->mFrame, slots, info);
    const DrawTextures* textures = shape->mTextures;
    if (textures->mDepth && textures->mDepth->mTexture) {
        const uint8_t* texture = textures->mDepth->mTexture;
        const uint8_t* sampler = textures->mDepthSampler;
        int slot = findSampler(shape->mMaterial->mShader->mMaterial->mInfo, "_depth");
        if (slot != -1) {
            const int64_t* own = reinterpret_cast<const int64_t*>(sampler + 0x78);
            setTextureBlock(commands, slots, slot, reinterpret_cast<const int64_t*>(texture + 0x58), own);
        }
    }
}

}  // namespace engine
