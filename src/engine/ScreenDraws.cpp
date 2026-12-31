// build: lto Blit.cpp
// One draw per screen shader. The names of the shaders are ours.
#include "engine/ScreenQuad.h"

#define INLINE __attribute__((always_inline)) inline
#define USED __attribute__((used))      // called from other files

namespace engine {
extern const float cStep;       // 0x16aff8c

using DepthOfField = PostProcessDepthOfField;
using AutoExposure = PostProcessColorFilter::AutoExposure;

// 0x106a8c0 _ZN6engine23PostProcessDepthOfField7ShaderA4drawERNS_13RenderContextERNS_13RenderTextureERNS_12UniformBlockERNS_16PFXDoFParamBlockEPNS_10GpuTextureE
USED void DepthOfField::ShaderA::draw(RenderContext& context, RenderTexture& target, UniformBlock& block, PFXDoFParamBlock& param, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    setScreenBlock(commands, frame, mShader, block);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106ac80 _ZN6engine23PostProcessDepthOfField7ShaderB4drawERNS_13RenderContextERNS_13RenderTextureERNS_12UniformBlockERNS_16PFXDoFParamBlockEPNS_10GpuTextureE
USED void DepthOfField::ShaderB::draw(RenderContext& context, RenderTexture& target, UniformBlock& block, PFXDoFParamBlock& param, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    setScreenBlock(commands, frame, mShader, block);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106b040 _ZN6engine23PostProcessDepthOfField7ShaderC4drawERNS_13RenderContextERNS_16PFXDoFParamBlockEPNS_10GpuTextureES7_S7_S7_
USED void DepthOfField::ShaderC::draw(RenderContext& context, PFXDoFParamBlock& param, GpuTexture* texture0, GpuTexture* texture1, GpuTexture* texture2, GpuTexture* texture3) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenOutput(context);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture0);
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, texture1);
        setLinearTexture(commands, mShader.get(), mSlots.c.mValue, texture2);
        setPointTexture(commands, mShader.get(), mSlots.d.mValue, texture3);
        drawScreenQuad(context, mShader);
    });
}

// 0x106dfe0 _ZN6engine23PostProcessDepthOfField7Factors7Shader04drawERNS_13RenderContextERNS_13RenderTextureERNS_16PFXDoFParamBlockEPNS_10GpuTextureE
USED void DepthOfField::Factors::Shader0::draw(RenderContext& context, RenderTexture& target, PFXDoFParamBlock& param, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] { setLinearTexture(commands, mShader.get(), mSlots.a.mValue, texture); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106e380 _ZN6engine23PostProcessDepthOfField7Factors7Shader14drawERNS_13RenderContextEPNS_13RenderTextureERNS_12UniformBlockERNS_16PFXDoFParamBlockE
USED void DepthOfField::Factors::Shader1::draw(RenderContext& context, RenderTexture* textures, UniformBlock& block, PFXDoFParamBlock& param) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, textures[2]);
    setScreenBlock(commands, frame, mShader, block);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(textures[0], frame)); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106e770 _ZN6engine23PostProcessDepthOfField7Factors7Shader24drawERNS_13RenderContextEPNS_13RenderTextureERNS_12UniformBlockERNS_16PFXDoFParamBlockE
USED void DepthOfField::Factors::Shader2::draw(RenderContext& context, RenderTexture* textures, UniformBlock& block, PFXDoFParamBlock& param) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, textures[1]);
    setScreenBlock(commands, frame, mShader, block);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(textures[2], frame)); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106eb60 _ZN6engine23PostProcessDepthOfField7Factors7Shader34drawERNS_13RenderContextEPNS_13RenderTextureE
USED void DepthOfField::Factors::Shader3::draw(RenderContext& context, RenderTexture* textures) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, textures[2]);
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(textures[0], frame));
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, getTexture(textures[1], frame));
    });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106f090 _ZN6engine23PostProcessDepthOfField7Factors7Shader44drawERNS_13RenderContextEPNS_13RenderTextureERNS_12UniformBlockERNS_16PFXDoFParamBlockE
USED void DepthOfField::Factors::Shader4::draw(RenderContext& context, RenderTexture* textures, UniformBlock& block, PFXDoFParamBlock& param) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, textures[1]);
    setScreenBlock(commands, frame, mShader, block);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(textures[2], frame)); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106b810 _ZN6engine23PostProcessDepthOfField7Factors7Shader54drawERNS_13RenderContextEPNS_13RenderTextureES6_RNS_16PFXDoFParamBlockEPNS_10GpuTextureESA_
USED void DepthOfField::Factors::Shader5::draw(RenderContext& context, RenderTexture* textures, RenderTexture* others, PFXDoFParamBlock& param, GpuTexture* texture3, GpuTexture* texture4) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenOutput(context);
    setCamera(param, context.mCamera);
    guard([&] {
        setScreenBlock(commands, frame, mShader, param);
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(textures[3], frame));
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, getTexture(textures[2], frame));
        setPointTexture(commands, mShader.get(), mSlots.c.mValue, getTexture(others[1], frame));
        setLinearTexture(commands, mShader.get(), mSlots.d.mValue, texture3);
        setPointTexture(commands, mShader.get(), mSlots.e.mValue, texture4);
        drawScreenQuad(context, mShader);
    });
}

// 0x106c150 _ZN6engine23PostProcessDepthOfField7ShaderD4drawERNS_13RenderContextERNS_13RenderTextureERNS_12UniformBlockES7_PNS_10GpuTextureE
USED void DepthOfField::ShaderD::draw(RenderContext& context, RenderTexture& target, UniformBlock& block, UniformBlock& direction, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    setScreenBlock(commands, frame, mShader, block);
    setScreenBlock(commands, frame, mShader, direction);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106dc50 _ZN6engine23PostProcessDepthOfField7ShaderE4drawERNS_13RenderContextERNS_13RenderTextureERNS_12UniformBlockEPNS_10GpuTextureE
USED void DepthOfField::ShaderE::draw(RenderContext& context, RenderTexture& target, UniformBlock& block, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    setScreenBlock(commands, frame, mShader, block);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106c510 _ZN6engine23PostProcessDepthOfField7ShaderF4drawERNS_13RenderContextERNS_12UniformBlockEPNS_10GpuTextureES7_S7_
USED void DepthOfField::ShaderF::draw(RenderContext& context, UniformBlock& block, GpuTexture* texture0, GpuTexture* texture1, GpuTexture* texture2) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenOutput(context);
    setScreenBlock(commands, frame, mShader, block);
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture0);
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, texture1);
        setPointTexture(commands, mShader.get(), mSlots.c.mValue, texture2);
        drawScreenQuad(context, mShader);
    });
}

// 0x106caf0 _ZN6engine23PostProcessDepthOfField7ShaderG4drawERNS_13RenderContextERNS_22PFXTiltShiftParamBlockEPNS_10GpuTextureES7_S7_S7_
USED void DepthOfField::ShaderG::draw(RenderContext& context, PFXTiltShiftParamBlock& param, GpuTexture* texture0, GpuTexture* texture1, GpuTexture* texture2, GpuTexture* texture3) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenOutput(context);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture0);
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, texture1);
        setLinearTexture(commands, mShader.get(), mSlots.c.mValue, texture2);
        setPointTexture(commands, mShader.get(), mSlots.d.mValue, texture3);
        drawScreenQuad(context, mShader);
    });
}

// 0x106d220 _ZN6engine23PostProcessDepthOfField7ShaderH4drawERNS_13RenderContextERNS_12UniformBlockERNS_16PFXDoFParamBlockERNS_13RenderTextureEPNS_10GpuTextureESB_
USED void DepthOfField::ShaderH::draw(RenderContext& context, UniformBlock& block, PFXDoFParamBlock& param, RenderTexture& target, GpuTexture* texture0, GpuTexture* texture1) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    setScreenBlock(commands, frame, mShader, block);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] {
        setLinearTexture(commands, mShader.get(), mSlots.a.mValue, texture0);
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, texture1);
    });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x106d730 _ZN6engine23PostProcessDepthOfField7ShaderI4drawERNS_13RenderContextERNS_12UniformBlockERNS_22PFXTiltShiftParamBlockERNS_13RenderTextureEPNS_10GpuTextureESB_
USED void DepthOfField::ShaderI::draw(RenderContext& context, UniformBlock& block, PFXTiltShiftParamBlock& param, RenderTexture& target, GpuTexture* texture0, GpuTexture* texture1) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    setScreenBlock(commands, frame, mShader, block);
    setCamera(param, context.mCamera);
    setScreenBlock(commands, frame, mShader, param);
    guard([&] { setLinearTexture(commands, mShader.get(), mSlots.a.mValue, texture0); });
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.b.mValue, texture1); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x10725e0 _ZN6engine19PostProcessFastSsao7ShaderA4drawERNS_13RenderContextERNS_13RenderTextureERNS_12UniformBlockEPNS_10GpuTextureE
USED void PostProcessFastSsao::ShaderA::draw(RenderContext& context, RenderTexture& target, UniformBlock& param, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader2(context, commands, mShader);
    setScreenTarget(context, target);
    mShader->setBlock(commands, frame, *context.mView);
    mShader->setParam(commands, frame, param);
    guard([&] { setLinearTexture(commands, mShader.get(), mSlots.a.mValue, texture); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x1072970 _ZN6engine19PostProcessFastSsao7ShaderB4drawERNS_13RenderContextERNS_13RenderTextureERNS_12UniformBlockEPNS_10GpuTextureES9_
USED void PostProcessFastSsao::ShaderB::draw(RenderContext& context, RenderTexture& target, UniformBlock& param, GpuTexture* texture0, GpuTexture* texture1) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader2(context, commands, mShader);
    setScreenTarget(context, target);
    mShader->setBlock(commands, frame, *context.mView);
    mShader->setParam(commands, frame, param);
    guard([&] {
        setLinearTexture(commands, mShader.get(), mSlots.a.mValue, texture0);
        setLinearTexture(commands, mShader.get(), mSlots.b.mValue, texture1);
    });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x1072e40 _ZN6engine19PostProcessFastSsao7ShaderC4drawERNS_13RenderContextERNS_12UniformBlockEPNS_10GpuTextureES7_
USED void PostProcessFastSsao::ShaderC::draw(RenderContext& context, UniformBlock& param, GpuTexture* texture0, GpuTexture* texture1) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenOutput(context);
    mShader->setParam(commands, frame, param);
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture0);
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, texture1);
        drawScreenQuad(context, mShader);
    });
}

// 0x1064db0 _ZN6engine22PostProcessColorFilter12AutoExposure7Shader04drawERNS_13RenderContextERNS_13RenderTextureEPNS_10GpuTextureE
USED void AutoExposure::Shader0::draw(RenderContext& context, RenderTexture& target, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x1065120 _ZN6engine22PostProcessColorFilter12AutoExposure7Shader14drawERNS_13RenderContextERNS_13RenderTextureEPNS_10GpuTextureE
USED void AutoExposure::Shader1::draw(RenderContext& context, RenderTexture& target, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, texture); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x1065490 _ZN6engine22PostProcessColorFilter12AutoExposure7Shader24drawERNS_13RenderContextERNS_13RenderTextureES6_
USED void AutoExposure::Shader2::draw(RenderContext& context, RenderTexture& target, RenderTexture& texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenTarget(context, target);
    guard([&] { setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(texture, frame)); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x1065830 _ZN6engine22PostProcessColorFilter12AutoExposure7Shader34drawERNS_13RenderContextEPNS_13RenderTextureERS5_RNS_12UniformBlockE
USED void AutoExposure::Shader3::draw(RenderContext& context, RenderTexture* textures, RenderTexture& texture, UniformBlock& param) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    guard([&] {
        setScreenTarget(context, textures[0]);
        setScreenBlock(commands, frame, mShader, param);
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(textures[0], frame));
    });
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, getTexture(texture, frame));
        drawScreenQuad(context, mShader);
    });
}

// 0x106b770 _ZN6engine23PostProcessDepthOfField7Factors4drawERNS_13RenderContextEPNS_13RenderTextureERNS_12UniformBlockERNS_16PFXDoFParamBlockEPNS_10GpuTextureE
USED void DepthOfField::Factors::draw(RenderContext& context, RenderTexture* textures, UniformBlock& block, PFXDoFParamBlock& param, GpuTexture* texture) {
    mShader0.draw(context, *textures, param, texture);
    mShader1.draw(context, textures, block, param);
    mShader2.draw(context, textures, block, param);
    mShader3.draw(context, textures);
    mShader4.draw(context, textures, block, param);
}

// 0x1074040 _ZN6engine15PostProcessFxaa9Smoothing4drawERNS_13RenderContextEPNS_10GpuTextureE
USED void PostProcessFxaa::Smoothing::draw(RenderContext& context, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader2(context, commands, mShaders[mUnknown70]);
    setScreenOutput(context);
    guard([&] {
        UniformBlock& param = mParam;
        param.update(frame);
        mShaders[mUnknown70]->setBlock(commands, frame, mParam);
        setLinearTexture(commands, mShaders[mUnknown70].get(), mSlot.a.mValue, texture);
        ScreenQuad& quad = ScreenQuad::instance();
        quad.draw(context, mShaders[mUnknown70].get());
    });
}

// 0x1074030 _ZN6engine15PostProcessFxaa6renderERNS_13RenderContextE
USED void PostProcessFxaa::render(RenderContext& context) { mSmoothing.draw(context, context.mSource->mTexture.mObject); }

// The game takes the width for the height as well.
// 0x1074020 _ZN6engine15PostProcessFxaa6resizeEiii
USED void PostProcessFxaa::resize(int, int width, int height) {
    float size = unsigned(width);
    mSmoothing.mParam.mData.mSize = {size, size};
}

// 0x1074c70 _ZN6engine20PostProcessGrayScale6renderERNS_13RenderContextE
USED void PostProcessGrayScale::render(RenderContext& context) {
    mShader->set(context.mCommands);
    setScreenOutput(context);
    mShader->setPointTexture(context.mCommands, mSlot.a.mValue, context.mSource->mTexture.mObject);
    ScreenQuad& quad = ScreenQuad::instance();
    quad.draw(context, mShader.get());
}

inline float clamp(float value, float low, float high) {
    if (value < low) value = low;
    else if (value > high) value = high;
    return value;
}

// 0x1071ae0 _ZN6engine15PostProcessFade6renderERNS_13RenderContextE
USED void PostProcessFade::render(RenderContext& context) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    mTime = mTime < 0.0f ? 0.0f : mTime + cStep;
    float rate = mTime / mDuration;
    rate = clamp(rate, 0.0f, 1.0f);
    mValue = mOut == 0 ? 1.0f - rate : rate;
    if (mValue > 0.0f) {
        nn::gfx::CommandBuffer* barrier = context.mCommands;
        nn::gfx::flushMemory(barrier, 0x180);
        nn::gfx::invalidate(barrier, 0x20);
        nn::gfx::setShader(mShader->binding()->code(), commands);
        mParam.mColor = vld1q_lane_f32(&mValue, mParam.mColor, 3);
        guard([&] {
            setScreenBlock(commands, frame, mShader, mParam);
            drawScreenQuad(context, mShader);
        });
    }
}

// 0x10724d0 _ZN6engine19PostProcessFastSsao6renderERNS_13RenderContextE
USED void PostProcessFastSsao::render(RenderContext& context) {
    int frame = context.mScreen;
    updateBlock(mParam, frame);
    GpuTexture* depth = context.mDepth->mTexture.mObject;
    GpuTexture* source = context.mSource->mTexture.mObject;
    mShaderA.draw(context, mTextures[0], mParam, depth);
    mShaderB.draw(context, mTextures[1], mParam, depth, getTexture(mTextures[0], frame));
    mShaderC.draw(context, mParam, source, getTexture(mTextures[1], frame));
}

// 0x1076880 _ZN6engine15PostProcessSsao7ShaderA4drawERNS_13RenderContextERNS_13RenderTextureEPNS_10GpuTextureE
USED void PostProcessSsao::ShaderA::draw(RenderContext& context, RenderTexture& occlusion, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenOutput(context);
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(occlusion, frame));
        setLinearTexture(commands, mShader.get(), mSlots.b.mValue, texture);
        drawScreenQuad(context, mShader);
    });
}

inline void PostProcessSsao::ShaderB::draw(RenderContext& context, RenderTexture& occlusion0, RenderTexture& occlusion1, GpuTexture* texture) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenOutput(context);
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(occlusion0, frame));
        setPointTexture(commands, mShader.get(), mSlots.b.mValue, getTexture(occlusion1, frame));
        setLinearTexture(commands, mShader.get(), mSlots.c.mValue, texture);
        drawScreenQuad(context, mShader);
    });
}


// 0x1075c80 _ZN6engine15PostProcessSsao9Occlusion4drawERNS_13RenderContextERNS_13RenderTextureE
USED void PostProcessSsao::Occlusion::draw(RenderContext& context, RenderTexture& target) {
    const ScreenShader* shader = mShaders[mUnknown198].get();
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    DepthTarget* depth = context.mSceneDepth;
    guard([&] {
        context.setDepthStencilState(&ScreenQuad::instance().mStencilNotEqual);
    });
    nn::gfx::clearColor(context.mCommands, target.mViews.at(context.mScreen)->view(), nullptr, 1.0f, 0.0f, 0.0f, 1.0f);
    shader->set(commands);
    wait(context);
    guard([&] {
        setScreenTarget(context, target, depth->view());
        mCamera = context.mCamera;
        drawBlock(commands, frame, shader, mParam);
        setLinearTexture(commands, shader, mSlot.a.mValue, depth->mTexture.mObject);
        ScreenQuad::instance().draw(context, shader);
    });
    guard([&] {
        context.setDepthStencilState(&ScreenQuad::instance().mNoDepth);
    });
}

// 0x1076150 _ZN6engine15PostProcessSsao4Blur4drawERNS_13RenderContextERNS_13RenderTextureES5_S5_
USED void PostProcessSsao::Blur::draw(RenderContext& context, RenderTexture& source, RenderTexture& between, RenderTexture& target) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    nn::gfx::setShader(mShader->binding()->code(), commands);
    wait(context);
    setScreenTarget(context, between);
    guard([&] { drawBlock(commands, frame, mShader.get(), mBlocks.mHorizontal); });
    guard([&] {
        setPointTexture(commands, mShader.get(), mSlot.a.mValue, getTexture(source, frame));
        drawScreenQuad(context, mShader);
    });

    wait(context);
    setScreenTarget(context, target);
    guard([&] { drawBlock(commands, frame, mShader.get(), mBlocks.mVertical); });
    guard([&] { setPointTexture(commands, mShader.get(), mSlot.a.mValue, getTexture(between, frame)); });
    guard([&] { drawScreenQuad(context, mShader); });
}

// 0x1075500 _ZN6engine15PostProcessSsao6renderERNS_13RenderContextE
USED void PostProcessSsao::render(RenderContext& context) {
    switch (mUnknown648) {
    case 0:
        mOcclusion.draw(context, mTextures[0]);
        mBlur.draw(context, mTextures[0], mTextures[1], mTextures[2]);
        mShaderA.draw(context, mTextures[2], context.mSource->mTexture.mObject);
        break;
    case 1:
        mOcclusion.draw(context, mTextures[0]);
        mBlur.draw(context, mTextures[0], mTextures[1], mTextures[2]);
        mBlur.draw(context, mTextures[2], mTextures[1], mTextures[3]);
        mShaderA.draw(context, mTextures[3], context.mSource->mTexture.mObject);
        break;
    case 2:
        mOcclusion.draw(context, mTextures[0]);
        mBlur.draw(context, mTextures[0], mTextures[1], mTextures[2]);
        mBlur.draw(context, mTextures[2], mTextures[4], mTextures[5]);
        mShaderB.draw(context, mTextures[2], mTextures[5], context.mSource->mTexture.mObject);
        break;
    }
}

// 0x1064ab0 _ZN6engine22PostProcessColorFilter12AutoExposure4drawERNS_13RenderContextE
USED void AutoExposure::draw(RenderContext& context) {
    GpuTexture* source = context.mSource->mTexture.mObject;
    int sourceWidth = source->mWidth, sourceHeight = source->mHeight;
    int frame = context.mScreen;
    float width = int(mPart * float(sourceWidth));
    width = width > 1.0f ? width : 1.0f;
    float height = int(mPart * float(sourceHeight));
    height = height > 1.0f ? height : 1.0f;
    wait(context);
    {
        int h = height, w = width;
        int x = (sourceWidth - w) / 2, y = (sourceHeight - h) / 2;
        blit(context.mCommands, getTexture(mTextures[0], frame)->mTexture, {0, 0, 81, 81}, source->mTexture,
             {x, y, w, h});
    }
    mShader0.draw(context, mTextures[1], getTexture(mTextures[0], frame));
    mShader1.draw(context, mTextures[2], getTexture(mTextures[1], frame));
    mShader1.draw(context, mTextures[3], getTexture(mTextures[2], frame));
    mShader1.draw(context, mTextures[4], getTexture(mTextures[3], frame));
    if (mStarted) {
        mShader3.draw(context, &mTextures[5], mTextures[4], mParam);
    } else {
        mStarted = true;
        mShader2.draw(context, mTextures[5], mTextures[4]);
    }
}

INLINE void drawTonemap(RenderContext& context, nn::gfx::CommandBuffer* commands, int frame, PostProcessColorFilter& filter,
                        PostProcessColorFilter::TonemapShader* shader) noexcept {
    setPointTexture(commands, shader->mShader.get(), shader->mSlots.a.mValue, context.mSource->mTexture.mObject);
    if (shader->usesAutoExposure())
        setPointTexture(commands, shader->mShader.get(), shader->mSlots.b.mValue, getTexture(filter.mAutoExposure.mTextures[5], frame));
    drawScreenQuad(context, shader->mShader);
}

// 0x1064490 _ZN6engine22PostProcessColorFilter6renderERNS_13RenderContextE
USED void PostProcessColorFilter::render(RenderContext& context) {
    if (mEnabled) {
        if (mTonemap.mShaders[mTonemap.mMode]->usesAutoExposure()) mAutoExposure.draw(context);
        TonemapShader* shader = mTonemap.mShaders[mTonemap.mMode];
        nn::gfx::CommandBuffer* commands = context.mCommands;
        int frame = context.mScreen;
        beginScreenShader(context, commands, shader->mShader);
        setScreenOutput(context);
        guard([&] { setScreenBlock(commands, frame, shader->mShader, mTonemap.mParam); });
        drawTonemap(context, commands, frame, *this, shader);
    } else {
        wait(context);
        GpuTexture *to = context.mOutput->mTexture.mObject, *from = context.mSource->mTexture.mObject;
        blit(context.mCommands, to->mTexture, {0, 0, to->mWidth, to->mHeight}, from->mTexture, {0, 0, from->mWidth, from->mHeight});
    }
}

}  // namespace engine
