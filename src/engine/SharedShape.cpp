// build: lto SharedShapeBlocks.cpp GpuObject.cpp
// flags: -g
// Writes the state of one shape for models that share one renderer, and for water.
#include "engine/SceneModel.h"
#include "engine/ShapeBinding.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

static inline int findSampler(const DrawShape* shape, const char* name) {
    return findSampler(shape->mMaterial->mShader->mMaterial->mInfo, name);
}
static inline void bindWaterTexture(nn::gfx::CommandBuffer* commands, const ShaderSlots* slots, const DrawShape* shape, const WaterTexture* water, const uint8_t* const& sampler, const char* name) {
    if (const uint8_t* texture = water->mTexture) {
        const uint8_t* picture = sampler;
        int slot = findSampler(shape, name);
        if (slot != -1) {
            const int64_t* own = reinterpret_cast<const int64_t*>(picture + 0x78);
            setTextureBlock(commands, slots, slot, reinterpret_cast<const int64_t*>(texture + 0x58), own);
        }
    }
}

// 0x10425b0 _ZN6engine19SharedShapeRenderer6recordEPN2nn3gfx13CommandBufferEPNS_9DrawShapeE
USED void SharedShapeRenderer::record(nn::gfx::CommandBuffer* commands, DrawShape* shape) {
    const ShadingInfo* const* info = shape->mMaterial->mInfo;
    const ShaderSlots* slots = getSlots(shape->mMaterial, info);
    bindProgram(slots, commands);
    bindOwnVertices(this, commands, shape->mSubMesh, shape->mShape);
    bindWaterTexture(commands, slots, shape, shape->mTextures->mWaterColor, shape->mTextures->mWaterColorSampler, "_waterColor");
    bindWaterTexture(commands, slots, shape, shape->mTextures->mWaterDepth, shape->mTextures->mWaterDepthSampler, "_waterDepth");
    bindWaterTexture(commands, slots, shape, shape->mTextures->mReflection, shape->mTextures->mReflectionSampler, "_reflectionColor");
    const DrawTextures* textures = shape->mTextures;
    if (textures->mTexture && textures->mSampler) {
        const int64_t* sampler = textures->mSampler;
        const int64_t* texture = reinterpret_cast<const int64_t*>(textures->mTexture + 0x58);
        int environment = shape->mMaterial->mShader->getEnvironmentBlock();
        if (environment != -1) setTextureBlock(commands, slots, environment, texture, sampler);
    }
    MaterialShader* shader = shape->mMaterial->mShader;
    bindMaterialBlock(commands, slots, shader);
    shader->bindSkeleton(commands, shape->mFrame, slots, shape->mSkeleton);
    bindShapeBlock(commands, slots, shader, shape->mShape, shape->mFrame);
    shape->mMaterial->bind(commands, shape->mFrame, slots);
    bindSkeleton(commands, shape->mFrame, slots, (*info)->mSkeletonBlock, shape->mSkeleton);
    bindOwn(this, commands, shape->mFrame, slots, info);
}

// 0x1042c90 _ZN6engine19SharedShapeRenderer4bindEPN2nn3gfx13CommandBufferEPNS_9DrawShapeE
USED void SharedShapeRenderer::bind(nn::gfx::CommandBuffer* commands, DrawShape* shape) {
    const ShadingInfo* const* info = shape->mMaterial->mInfo;
    const ShaderSlots* slots = shape->mMaterial->mSlots;
    bindOther(this, commands, slots, shape->mView, info);
    bindViewBlock(commands, slots, shape->mMaterial->mShader, shape->mView, shape->mFrame);
    bindAll(this, commands, shape->mFrame, slots, info);
{ GpuPtr<GpuObject> texture = shape->mTextures->mEnvironment->mSpecular.getTexture();
const EnvironmentTextures* environment = shape->mTextures->mEnvironment;
 if (mUnknown80 == -1) mUnknown80 = findSampler(shape, "_envSpec0");
bool has = texture.mObject != nullptr, hasSlot = mUnknown80 != -1; if (has && hasSlot) { const int64_t* sampler = environment->mSpecular.mSampler; setTextureBlock(commands, slots, mUnknown80, reinterpret_cast<const int64_t*>(reinterpret_cast<const uint8_t*>(texture.mObject) + 0x58), sampler); } }
    if (const GpuObject* texture = shape->mTextures->mEnvironment->mLocalSpecular.getTexture().mObject) {
        const EnvironmentTextures* environment = shape->mTextures->mEnvironment;
        if (mUnknown84 == -1) mUnknown84 = findSampler(shape, "_envLocalSpec0");
        if (mUnknown84 != -1) {
            const int64_t* sampler = environment->mLocalSpecular.mSampler;
            setTextureBlock(commands, slots, mUnknown84, reinterpret_cast<const int64_t*>(reinterpret_cast<const uint8_t*>(texture) + 0x58), sampler);
        }
    }
}

}  // namespace engine
