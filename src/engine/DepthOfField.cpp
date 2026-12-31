// build: lto Blit.cpp
// Depth of field: thirteen ways to blur what is out of focus, one of them chosen by a number.
#include "engine/ScreenQuad.h"

#define INLINE __attribute__((always_inline)) inline
#define USED __attribute__((used))      // called from other files

namespace engine {

INLINE void copy(RenderContext& context, const RenderTexture& target, const GpuTexture* from) {
    wait(context);
    const GpuTexture* to = getTexture(target, context.mScreen);
    blit(context.mCommands, to->mTexture, {0, 0, to->mWidth, to->mHeight}, from->mTexture, {0, 0, from->mWidth, from->mHeight});
}

// 0x1068b00 _ZN6engine23PostProcessDepthOfField6renderERNS_13RenderContextE
USED void PostProcessDepthOfField::render(RenderContext& context) {
    GpuTexture* depth = context.mDepth->mTexture.mObject;
    GpuTexture* source = context.mSource->mTexture.mObject;
    GpuTexture* newDepth = context.mDepthTarget->mTexture.mObject;
    int frame = context.mScreen;
    switch (mUnknown950) {
    case 0:
        copy(context, mTextures[3], source);
        mShaderA0.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        mShaderB.draw(context, mTextures[2], mSources[2], mParam, getTexture(mTextures[4], frame));
        mShaderC0.draw(context, mParam, getTexture(mTextures[3], frame), getTexture(mTextures[2], frame), depth, source);
        break;
    case 1:
        mFactors.draw(context, mTextures2, mSources[2], mParam, depth);
        copy(context, mTextures[3], source);
        mShaderA0.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        mShaderB.draw(context, mTextures[2], mSources[2], mParam, getTexture(mTextures[4], frame));
        mFactors.mShader5.draw(context, mTextures, mTextures2, mParam, depth, source);
        break;
    case 2:
        copy(context, mTextures[3], source);
        mShaderA3.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        mShaderB.draw(context, mTextures[2], mSources[2], mParam, getTexture(mTextures[4], frame));
        mShaderC0.draw(context, mParam, getTexture(mTextures[3], frame), getTexture(mTextures[2], frame), depth, source);
        break;
    case 3:
        mFactors.draw(context, mTextures2, mSources[2], mParam, depth);
        copy(context, mTextures[3], source);
        mShaderA3.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        mShaderB.draw(context, mTextures[2], mSources[2], mParam, getTexture(mTextures[4], frame));
        mFactors.mShader5.draw(context, mTextures, mTextures2, mParam, depth, source);
        break;
    case 4:
        copy(context, mTextures[2], source);
        mShaderD.draw(context, mTextures[3], mSources[1], mBlurDirections[0], getTexture(mTextures[2], frame));
        mShaderD.draw(context, mTextures[2], mSources[1], mBlurDirections[1], getTexture(mTextures[3], frame));
        copy(context, mTextures[4], getTexture(mTextures[2], frame));
        mShaderD.draw(context, mTextures[5], mSources[2], mBlurDirections[0], getTexture(mTextures[4], frame));
        mShaderD.draw(context, mTextures[4], mSources[2], mBlurDirections[1], getTexture(mTextures[5], frame));
        mShaderF.draw(context, mTiltShift, getTexture(mTextures[2], frame), getTexture(mTextures[4], frame), source);
        break;
    case 5:
        mShaderD.draw(context, mTextures[1], mSources[0], mBlurDirections[0], source);
        mShaderD.draw(context, mTextures[0], mSources[0], mBlurDirections[1], getTexture(mTextures[1], frame));
        copy(context, mTextures[2], getTexture(mTextures[0], frame));
        mShaderD.draw(context, mTextures[3], mSources[1], mBlurDirections[0], getTexture(mTextures[2], frame));
        mShaderD.draw(context, mTextures[2], mSources[1], mBlurDirections[1], getTexture(mTextures[3], frame));
        mShaderF.draw(context, mTiltShift, getTexture(mTextures[0], frame), getTexture(mTextures[2], frame), source);
        break;
    case 6:
        mShaderD.draw(context, mTextures[3], mSources[0], mBlurDirections[0], source);
        mShaderD.draw(context, mTextures[2], mSources[0], mBlurDirections[1], getTexture(mTextures[3], frame));
        mShaderD.draw(context, mTextures[5], mSources[1], mBlurDirections[0], getTexture(mTextures[2], frame));
        mShaderD.draw(context, mTextures[4], mSources[1], mBlurDirections[1], getTexture(mTextures[5], frame));
        mShaderF.draw(context, mTiltShift, getTexture(mTextures[2], frame), getTexture(mTextures[4], frame), source);
        break;
    case 7:
        mShaderD.draw(context, mTextures[3], mSources[0], mBlurDirections[0], source);
        mShaderD.draw(context, mTextures[2], mSources[0], mBlurDirections[1], getTexture(mTextures[3], frame));
        mShaderD.draw(context, mTextures[5], mSources[1], mBlurDirections[0], getTexture(mTextures[2], frame));
        mShaderD.draw(context, mTextures[4], mSources[1], mBlurDirections[1], getTexture(mTextures[5], frame));
        mShaderG0.draw(context, mTiltShift, getTexture(mTextures[2], frame), getTexture(mTextures[4], frame), depth, source);
        break;
    case 8:
        copy(context, mTextures[3], source);
        mShaderA0.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        copy(context, mTextures[2], getTexture(mTextures[4], frame));
        mShaderC0.draw(context, mParam, getTexture(mTextures[3], frame), getTexture(mTextures[2], frame), depth, source);
        break;
    case 9:
        copy(context, mTextures[3], source);
        mShaderA0.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        copy(context, mTextures[2], getTexture(mTextures[4], frame));
        mShaderC1.draw(context, mParam, getTexture(mTextures[3], frame), getTexture(mTextures[2], frame), depth, source);
        break;
    case 10:
        copy(context, mTextures[3], source);
        mShaderA3.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        copy(context, mTextures[2], getTexture(mTextures[4], frame));
        mShaderC0.draw(context, mParam, getTexture(mTextures[3], frame), getTexture(mTextures[2], frame), depth, source);
        break;
    case 11:
        copy(context, mTextures[3], source);
        mShaderA3.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        copy(context, mTextures[2], getTexture(mTextures[4], frame));
        mShaderC1.draw(context, mParam, getTexture(mTextures[3], frame), getTexture(mTextures[2], frame), depth, source);
        break;
    case 12:
        mShaderH.draw(context, mSources[0], mParam, mTextures[3], depth, source);
        mShaderA4.draw(context, mTextures[4], mSources[1], mParam, getTexture(mTextures[3], frame));
        mShaderC2.draw(context, mParam, getTexture(mTextures[3], frame), getTexture(mTextures[4], frame), newDepth, source);
        break;
    case 13:
        mShaderI.draw(context, mSources[0], mTiltShift, mTextures[2], depth, source);
        mShaderE0.draw(context, mTextures[3], mSources[0], getTexture(mTextures[2], frame));
        mShaderE1.draw(context, mTextures[2], mSources[0], getTexture(mTextures[3], frame));
        mShaderE0.draw(context, mTextures[5], mSources[1], getTexture(mTextures[2], frame));
        mShaderE1.draw(context, mTextures[4], mSources[1], getTexture(mTextures[5], frame));
        mShaderG1.draw(context, mTiltShift, getTexture(mTextures[3], frame), getTexture(mTextures[4], frame), newDepth, source);
        break;
    }
}

}  // namespace engine
