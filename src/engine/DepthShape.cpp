// build: lto ShaderBlocks.cpp
// flags: -g
// Writes the state of one shape for the depth pass. A source of its own, as its counts differ from those of ShapeRecord.cpp.
#include "engine/SceneModel.h"
#include "engine/ShapeBinding.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x103d570 _ZN6engine18DepthShapeRenderer6recordEPN2nn3gfx13CommandBufferEPNS_9DrawShapeE
USED void DepthShapeRenderer::record(nn::gfx::CommandBuffer* commands, DrawShape* shape) {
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

// 0x103d860 _ZN6engine18DepthShapeRenderer4bindEPN2nn3gfx13CommandBufferEPNS_9DrawShapeE
USED void DepthShapeRenderer::bind(nn::gfx::CommandBuffer* commands, DrawShape* shape) {
    const ShadingInfo* const* info = shape->mMaterial->mInfo;
    const ShaderSlots* slots = shape->mMaterial->mSlots;
    bindOther(this, commands, slots, shape->mView, info);
    bindViewBlock(commands, slots, shape->mMaterial->mShader, shape->mView, shape->mFrame);
    bindAll(this, commands, shape->mFrame, slots, info);
}

}  // namespace engine
