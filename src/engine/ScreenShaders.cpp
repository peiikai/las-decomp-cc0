// build: lto Texture.cpp Blur.cpp GpuObject.cpp UniformBlockInit.cpp PostProcess.cpp ScreenShader.cpp
// Post processing effects look up their shaders.
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"
#include "engine/PostProcess.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x1066740 _ZN6engine22PostProcessColorFilter12AutoExposure7Shader310initializeEv
USED void PostProcessColorFilter::AutoExposure::Shader3::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_auto_exposure", &mFactory);
    mSlots.a.find(mShader.get(), "AdaptedTexture");
    mSlots.b.find(mShader.get(), "CurrentTexture");
}
// 0x10664a0 _ZN6engine22PostProcessColorFilter12AutoExposure7Shader010initializeEv
USED void PostProcessColorFilter::AutoExposure::Shader0::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_auto_exposure", &mFactory);
    mSlots.a.find(mShader.get(), "SrcTexture");
}
// 0x1066580 _ZN6engine22PostProcessColorFilter12AutoExposure7Shader110initializeEv
USED void PostProcessColorFilter::AutoExposure::Shader1::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_auto_exposure", &mFactory);
    mSlots.a.find(mShader.get(), "SrcTexture");
}
// 0x1066660 _ZN6engine22PostProcessColorFilter12AutoExposure7Shader210initializeEv
USED void PostProcessColorFilter::AutoExposure::Shader2::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_auto_exposure", &mFactory);
    mSlots.a.find(mShader.get(), "SrcTexture");
}
// 0x1070710 _ZN6engine23PostProcessDepthOfField7Factors7Shader010initializeEv
USED void PostProcessDepthOfField::Factors::Shader0::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_dof_factor", &mFactory);
    mSlots.a.find(mShader.get(), "DepthTexture");
}
// 0x10707f0 _ZN6engine23PostProcessDepthOfField7Factors7Shader110initializeEv
USED void PostProcessDepthOfField::Factors::Shader1::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_dof_factor", &mFactory);
    mSlots.a.find(mShader.get(), "ColorTexture1");
}
// 0x10708d0 _ZN6engine23PostProcessDepthOfField7Factors7Shader210initializeEv
USED void PostProcessDepthOfField::Factors::Shader2::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_dof_factor", &mFactory);
    mSlots.a.find(mShader.get(), "ColorTexture1");
}
// 0x10709b0 _ZN6engine23PostProcessDepthOfField7Factors7Shader310initializeEv
USED void PostProcessDepthOfField::Factors::Shader3::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_dof_factor", &mFactory);
    mSlots.a.find(mShader.get(), "ColorTexture1");
    mSlots.b.find(mShader.get(), "ColorTexture2");
}
// 0x1070aa0 _ZN6engine23PostProcessDepthOfField7Factors7Shader410initializeEv
USED void PostProcessDepthOfField::Factors::Shader4::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_dof_factor", &mFactory);
    mSlots.a.find(mShader.get(), "ColorTexture1");
}
// 0x1070b80 _ZN6engine23PostProcessDepthOfField7Factors7Shader510initializeEv
USED void PostProcessDepthOfField::Factors::Shader5::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_dof_factor", &mFactory);
    mSlots.a.find(mShader.get(), "ColorTexture1");
    mSlots.b.find(mShader.get(), "ColorTexture2");
    mSlots.c.find(mShader.get(), "FactorTexture");
    mSlots.d.find(mShader.get(), "DepthTexture");
    mSlots.e.find(mShader.get(), "MainColorTexture");
}
// 0x106fe20 _ZN6engine23PostProcessDepthOfField7ShaderA10initializeEPKc
USED void PostProcessDepthOfField::ShaderA::initialize(const char* name) noexcept {
    mShader = createScreenShader("postprocess", name, nullptr);
    mSlots.a.find(mShader.get(), "ColorTexture");
}
// 0x106ff00 _ZN6engine23PostProcessDepthOfField7ShaderB10initializeEv
USED void PostProcessDepthOfField::ShaderB::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_predof", nullptr);
    mSlots.a.find(mShader.get(), "ColorTexture");
}
// 0x106ffe0 _ZN6engine23PostProcessDepthOfField7ShaderC10initializeEPKc
USED void PostProcessDepthOfField::ShaderC::initialize(const char* name) noexcept {
    mShader = createScreenShader("postprocess", name, nullptr);
    mSlots.a.find(mShader.get(), "ColorTexture1");
    mSlots.b.find(mShader.get(), "ColorTexture2");
    mSlots.c.find(mShader.get(), "DepthTexture");
    mSlots.d.find(mShader.get(), "MainColorTexture");
}
// 0x1070150 _ZN6engine23PostProcessDepthOfField7ShaderD10initializeEv
USED void PostProcessDepthOfField::ShaderD::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_tiltshift_blur", nullptr);
    mSlots.a.find(mShader.get(), "SrcTexture");
}
// 0x1070230 _ZN6engine23PostProcessDepthOfField7ShaderE10initializeEPKc
USED void PostProcessDepthOfField::ShaderE::initialize(const char* name) noexcept {
    mShader = createScreenShader("postprocess", name, nullptr);
    mSlots.a.find(mShader.get(), "SrcTexture");
}
// 0x1070310 _ZN6engine23PostProcessDepthOfField7ShaderF10initializeEv
USED void PostProcessDepthOfField::ShaderF::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_tiltshift_transform", nullptr);
    mSlots.a.find(mShader.get(), "BlurTexture");
    mSlots.b.find(mShader.get(), "BlurTexture2");
    mSlots.c.find(mShader.get(), "MainColorTexture");
}
// 0x1070410 _ZN6engine23PostProcessDepthOfField7ShaderG10initializeEPKc
USED void PostProcessDepthOfField::ShaderG::initialize(const char* name) noexcept {
    mShader = createScreenShader("postprocess", name, nullptr);
    mSlots.a.find(mShader.get(), "BlurTexture");
    mSlots.b.find(mShader.get(), "BlurTexture2");
    mSlots.c.find(mShader.get(), "DepthTexture");
    mSlots.d.find(mShader.get(), "MainColorTexture");
}
// 0x1070530 _ZN6engine23PostProcessDepthOfField7ShaderH10initializeEv
USED void PostProcessDepthOfField::ShaderH::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_dof_downsample", nullptr);
    mSlots.a.find(mShader.get(), "DepthTexture");
    mSlots.b.find(mShader.get(), "SrcTexture");
}
// 0x1070620 _ZN6engine23PostProcessDepthOfField7ShaderI10initializeEv
USED void PostProcessDepthOfField::ShaderI::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_tiltshift_dof_downsample", nullptr);
    mSlots.a.find(mShader.get(), "DepthTexture");
    mSlots.b.find(mShader.get(), "SrcTexture");
}
// 0x1060820 _ZN6engine16PostProcessBloom3Add10initializeEv
USED void PostProcessBloom::Add::initialize() {
    mShader = createScreenShader("postprocess", "pfx_composite", nullptr);
    mSlots.a.find(mShader.get(), "SrcTexture1");
    mSlots.b.find(mShader.get(), "SrcTexture2");
}

// 0x1070100 _ZN6engine23PostProcessDepthOfField7Factors10initializeEv
USED void PostProcessDepthOfField::Factors::initialize() noexcept {
    mShader0.initialize();
    mShader1.initialize();
    mShader2.initialize();
    mShader3.initialize();
    mShader4.initialize();
    mShader5.initialize();
}

// 0x10663a0 _ZN6engine22PostProcessColorFilter13TonemapShader10initializeEv
USED void PostProcessColorFilter::TonemapShader::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_color_filter", getFactory());
    mSlots.a.find(mShader.get(), "SrcTexture");
    mSlots.b.find(mShader.get(), "ExposureTexture");
}

// 0x1060510 _ZN6engine16PostProcessBloom4Blur10initializeEiRKNS0_5SizesE
USED void PostProcessBloom::Blur::initialize(int frames, const Sizes& sizes) {
    mShader = createScreenShader("postprocess", "pfx_blur", nullptr);
    mSlot.a.find(mShader.get(), "SrcTexture");
    for (int i = 0; i < 4; i++) {
        Level& level = mLevels[i];
        float scale = mUnknown520;
        Size size = sizes.mPicture[i + 1];
        level.mHorizontal.initialize(frames, size.width, size.height, scale, 0.5f);
        level.mVertical.initialize(frames, size.width, size.height, scale, 0.5f);
    }
}

// 0x1060710 _ZN6engine16PostProcessBloom6Reduce10initializeEiRKNS0_5SizesE
USED void PostProcessBloom::Reduce::initialize(int frames, const Sizes& sizes) {
    mShader = createScreenShader("postprocess", "pfx_downsample", nullptr);
    mSlot.a.find(mShader.get(), "SrcTexture");
    mSources[0].initialize(frames, sizes.mPicture[1].width, sizes.mPicture[1].height);
    mSources[1].initialize(frames, sizes.mPicture[2].width, sizes.mPicture[2].height);
    mSources[2].initialize(frames, sizes.mPicture[3].width, sizes.mPicture[3].height);
}

// 0x1060910 _ZN6engine16PostProcessBloom9Composite10initializeEi
USED void PostProcessBloom::Composite::initialize(int frames) {
    mShader = createScreenShader("postprocess", "pfx_composite_scale", nullptr);
    mSlots.a.find(mShader.get(), "SrcTexture1");
    mSlots.b.find(mShader.get(), "SrcTexture2");
    mScale.initialize(frames);
}

// 0x10736e0 _ZN6engine19PostProcessFastSsao7ShaderA10initializeEv
USED void PostProcessFastSsao::ShaderA::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_fastssao_downsample", nullptr);
    mSlots.a.find(mShader.get(), "DepthTexture");
}

// 0x10737c0 _ZN6engine19PostProcessFastSsao7ShaderB10initializeEv
USED void PostProcessFastSsao::ShaderB::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_fastssao_calc", nullptr);
    mSlots.a.find(mShader.get(), "DepthTexture");
    mSlots.b.find(mShader.get(), "DepthCompareTexture");
}

// 0x10738b0 _ZN6engine19PostProcessFastSsao7ShaderC10initializeEv
USED void PostProcessFastSsao::ShaderC::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_fastssao_draw", nullptr);
    mSlots.a.find(mShader.get(), "ColorTexture");
    mSlots.b.find(mShader.get(), "SSAOTexture");
}

// 0x1077700 _ZN6engine15PostProcessSsao7ShaderA10initializeEv
USED void PostProcessSsao::ShaderA::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_ssao_composite", nullptr);
    mSlots.a.find(mShader.get(), "OcclusionTex");
    mSlots.b.find(mShader.get(), "SourceTex");
}

// 0x10777f0 _ZN6engine15PostProcessSsao7ShaderB10initializeEv
USED void PostProcessSsao::ShaderB::initialize() noexcept {
    mShader = createScreenShader("postprocess", "pfx_ssao_composite_2_occlusion", nullptr);
    mSlots.a.find(mShader.get(), "OcclusionTex1");
    mSlots.b.find(mShader.get(), "OcclusionTex2");
    mSlots.c.find(mShader.get(), "SourceTex");
}

// 0x10778f0 _ZN6engine10BlurBlocks10initializeEiii
USED void BlurBlocks::initialize(int frames, int width, int height) noexcept {
    mHorizontal.initialize(frames, width, height, 1.0f, 1.0f);
    mVertical.initialize(frames, width, height, 1.0f, 1.0f);
}

// 0x1077600 _ZN6engine15PostProcessSsao4Blur10initializeEiii
USED void PostProcessSsao::Blur::initialize(int frames, int width, int height) noexcept {
    mShader = createScreenShader("postprocess", "pfx_blur", nullptr);
    mSlot.a.find(mShader.get(), "SrcTexture");
    mBlocks.initialize(frames, width, height);
}

// 0x10771c0 _ZN6engine15PostProcessSsao9Occlusion10initializeEiii
USED void PostProcessSsao::Occlusion::initialize(int frames, int width, int height) noexcept {
    mShaders.push_back(createScreenShader("postprocess", "pfx_ssao", nullptr));
    mShaders.push_back(createScreenShader("postprocess", "pfx_ssao_4_samples", nullptr));
    mShaders.push_back(createScreenShader("postprocess", "pfx_ssao_3_samples", nullptr));
    mShaders.push_back(createScreenShader("postprocess", "pfx_ssao_2_samples", nullptr));
    mSlot.a.find(mShaders[mUnknown198].get(), "DepthTex");
    mParam.initialize(frames, width, height);
}

// 0x1074560 _ZN6engine15PostProcessFxaa9Smoothing10initializeEiii
USED void PostProcessFxaa::Smoothing::initialize(int frames, int width, int height) noexcept {
    mShaders.push_back(createScreenShader("postprocess", "pfx_fxaa", nullptr));
    mShaders.push_back(createScreenShader("postprocess", "pfx_fxaa_debug", nullptr));
    mSlot.a.find(mShaders[mUnknown70].get(), "SrcTexture");
    mParam.initialize(frames, width, height);
}

// 0x10602a0 _ZN6engine16PostProcessBloom10Brightpass10initializeEiRKNS0_5SizesE
USED void PostProcessBloom::Brightpass::initialize(int frames, const Sizes& sizes) {
    mShaders.push_back(createScreenShader("postprocess", "pfx_brightpass", &mFactory0));
    mShaders.push_back(createScreenShader("postprocess", "pfx_brightpass", &mFactory1));
    mSlot.a.find(mShaders[mMode].get(), "SrcTexture");
    mSource.initialize(frames, sizes.mPicture[0].width, sizes.mPicture[0].height);
    mParam.initialize(frames);
    mParam.mData.mUnknown0.y = 1.0f;
}

// 0x1065fe0 _ZN6engine22PostProcessColorFilter7Tonemap10initializeEv
USED void PostProcessColorFilter::Tonemap::initialize() noexcept {
    mParam.initialize(Graphics::instance().mResources->mFrameCount);
    mShaders.push_back(&mShader0);
    mShaders.push_back(&mShader1);
    mShaders.push_back(&mShader1Auto);
    mShaders.push_back(&mShader2);
    mShaders.push_back(&mShader2Auto);
    for (TonemapShader* shader : mShaders) shader->initialize();
}

// 0x1065d80 _ZN6engine22PostProcessColorFilter12AutoExposure10initializeEv
USED void PostProcessColorFilter::AutoExposure::initialize() noexcept {
    int frames = Graphics::instance().mResources->mFrameCount;
    mTextures[0].initialize(frames, 81, 81, 0x1905, 81, 81);
    mTextures[1].initialize(frames, 27, 27, 0x1405, 27, 27);
    mTextures[2].initialize(frames, 9, 9, 0x1405, 9, 9);
    mTextures[3].initialize(frames, 3, 3, 0x1405, 3, 3);
    mTextures[4].initialize(frames, 1, 1, 0x1405, 1, 1);
    mTextures[5].initialize(frames, 1, 1, 0x1905, 1, 1);
    mParam.initialize(Graphics::instance().mResources->mFrameCount);
    mShader0.initialize();
    mShader1.initialize();
    mShader2.initialize();
    mShader3.initialize();
}

inline void PostProcessBloom::Targets::initialize(int frames, const Sizes& sizes) {
    for (int i = 0; i < 4; i++) {
        const Size& picture = sizes.mPicture[i + 1];
        const Size& texture = sizes.mTexture[i];
        mTextures[i * 2].initialize(frames, picture.width, picture.height, 0xf05, texture.width, texture.height);
        mTextures[i * 2 + 1].initialize(frames, picture.width, picture.height, 0xf05, texture.width, texture.height);
    }
}

// 0x105fdf0 _ZN6engine16PostProcessBloom10initializeEii
USED void PostProcessBloom::initialize(int width, int height) noexcept {
    int frames = Graphics::instance().mResources->mFrameCount;
    float w = float(width), h = float(height);
    int maxWidth = Graphics::instance().mResources->mWidth, maxHeight = Graphics::instance().mResources->mHeight;
    Sizes sizes;
    float w4 = w * 0.25f, h4 = h * 0.25f;
    sizes.mPicture[0] = {int(w * 0.5f), int(h * 0.5f)};
    sizes.mPicture[1] = {int(w4), int(h4)};
    sizes.mPicture[2] = {int(w4 * 0.5f), int(h4 * 0.5f)};
    sizes.mPicture[3] = {int(w4 * 0.25f), int(h4 * 0.25f)};
    sizes.mPicture[4] = {int(w4 * 0.125f), int(h4 * 0.125f)};
    float mw4 = float(maxWidth) * 0.25f, mh4 = float(maxHeight) * 0.25f;
    sizes.mTexture[0] = {int(mw4), int(mh4)};
    sizes.mTexture[1] = {int(mw4 * 0.5f), int(mh4 * 0.5f)};
    sizes.mTexture[2] = {int(mw4 * 0.25f), int(mh4 * 0.25f)};
    sizes.mTexture[3] = {int(mw4 * 0.125f), int(mh4 * 0.125f)};
    mTargets.initialize(frames, sizes);
    mBrightpass.initialize(frames, sizes);
    mBlur.initialize(frames, sizes);
    mReduce.initialize(frames, sizes);
    mAdd.initialize();
    mComposite.initialize(frames);
}

// 0x10733f0 _ZN6engine19PostProcessFastSsao10initializeEii
USED void PostProcessFastSsao::initialize(int width, int height) noexcept {
    int frames = Graphics::instance().mResources->mFrameCount;
    int halfWidth = width / 2, halfHeight = height / 2;
    uint32_t w = Graphics::instance().mResources->mWidth, h = Graphics::instance().mResources->mHeight;
    mTextures[0].initialize(frames, halfWidth, halfHeight, 0x1405, w / 2, h / 2);
    mTextures[1].initialize(frames, halfWidth, halfHeight, 0x201, w / 2, h / 2);
    mParam.initialize(frames, width, height);
    mShaderA.initialize();
    mShaderB.initialize();
    mShaderC.initialize();
}

// 0x1076df0 _ZN6engine15PostProcessSsao10initializeEii
USED void PostProcessSsao::initialize(int width, int height) noexcept {
    int frames = Graphics::instance().mResources->mFrameCount;
    int w4 = float(width) * 0.25f, h4 = float(height) * 0.25f;
    int w8 = w4 / 2, h8 = h4 / 2;
    int mw4 = float(uint32_t(Graphics::instance().mResources->mWidth)) * 0.25f, mh4 = float(uint32_t(Graphics::instance().mResources->mHeight)) * 0.25f;
    int mw8 = mw4 / 2, mh8 = mh4 / 2;
    mTextures[0].initialize(frames, w4, h4, 0x201, mw4, mh4);
    mTextures[1].initialize(frames, w4, h4, 0x201, mw4, mh4);
    mTextures[2].initialize(frames, w4, h4, 0x201, mw4, mh4);
    mTextures[3].initialize(frames, w4, h4, 0x201, mw4, mh4);
    mTextures[4].initialize(frames, w8, h8, 0x201, mw8, mh8);
    mTextures[5].initialize(frames, w8, h8, 0x201, mw8, mh8);
    mOcclusion.initialize(frames, w4, h4);
    mBlur.initialize(frames, w4, h4);
    mShaderA.initialize();
    mShaderB.initialize();
}

// Part of a length, but at least one.
inline int part(int length, int divisor) {
    length /= divisor;
    return length ? length : 1;
}
// The same, only that the game has no counts for it.
inline int partOfTexture(int length, int divisor) {
    length /= divisor;
    return length ? length : 1;
}

// 0x106f820 _ZN6engine23PostProcessDepthOfField10initializeEii
USED void PostProcessDepthOfField::initialize(int width, int height) noexcept {
    int frames = Graphics::instance().mResources->mFrameCount;
    int w2 = part(width, 2), h2 = part(height, 2), w4 = part(width, 4), h4 = part(height, 4);
    int mw = Graphics::instance().mResources->mWidth, mh = Graphics::instance().mResources->mHeight;
    int mw2 = partOfTexture(mw, 2), mh2 = partOfTexture(mh, 2), mw4 = partOfTexture(mw, 4), mh4 = partOfTexture(mh, 4);
    mTextures[0].initialize(frames, width, height, 0xb01, mw, mh);
    mTextures[1].initialize(frames, width, height, 0xb01, mw, mh);
    mTextures[2].initialize(frames, w2, h2, 0xb01, mw2, mh2);
    mTextures[3].initialize(frames, w2, h2, 0xb01, mw2, mh2);
    mTextures[4].initialize(frames, w4, h4, 0xb01, mw4, mh4);
    mTextures[5].initialize(frames, w4, h4, 0xb01, mw4, mh4);
    mTextures2[0].initialize(frames, w4, h4, 0x201, mw4, mh4);
    mTextures2[1].initialize(frames, w4, h4, 0x201, mw4, mh4);
    mTextures2[2].initialize(frames, w4, h4, 0x201, mw4, mh4);
    mSources[0].initialize(frames, width, height);
    mSources[1].initialize(frames, w2, h2);
    mSources[2].initialize(frames, w4, h4);
    mParam.initialize(frames);
    mBlurDirections[0].initialize(frames, 1.0f, 0.0f);
    mBlurDirections[1].initialize(frames, 0.0f, 1.0f);
    mTiltShift.initialize(frames);
    mShaderA0.initialize("pfx_dofblurlow");
    mShaderA1.initialize("pfx_dofblurlow_alpha");
    mShaderA2.initialize("pfx_dofblurmid_alpha");
    mShaderA3.initialize("pfx_dofblur");
    mShaderA4.initialize("pfx_dofblur_alpha");
    mShaderB.initialize();
    mShaderC0.initialize("pfx_dof_composite");
    mShaderC1.initialize("pfx_dof_composite_back");
    mShaderC2.initialize("pfx_dof_composite_back_alpha");
    mFactors.initialize();
    mShaderD.initialize();
    mShaderE0.initialize("pfx_tiltshift_blur_h");
    mShaderE1.initialize("pfx_tiltshift_blur_v");
    mShaderF.initialize();
    mShaderG0.initialize("pfx_tiltshift_dof_transform");
    mShaderG1.initialize("pfx_tiltshift_dof_back_alpha_transform");
    mShaderH.initialize();
    mShaderI.initialize();
}

// 0x1074fa0 _ZN6engine20PostProcessGrayScale10initializeEv
USED void PostProcessGrayScale::initialize() {
    mShader = createScreenShader("postprocess", "grayscale", nullptr);
    mSlot.a.find(mShader.get(), "SrcTexture");
}

__attribute__((always_inline)) inline void initializeFade(FadeParamBlock& param, int frames) noexcept { param.initialize(frames); }

// 0x1071d40 _ZN6engine15PostProcessFade10initializeEv
USED void PostProcessFade::initialize() noexcept {
    initializeFade(mParam, Graphics::instance().mResources->mFrameCount);
    mOut = 0;
    mDuration = 1.0f;
    mTime = 1.0f;
    mShader = createScreenShader("transition", "fade", nullptr);
}

// 0x1060a10 _ZNSt3__16vectorINS_10unique_ptrIN6engine12ScreenShaderEPFvPS3_EEENS_9allocatorIS7_EEE21__push_back_slow_pathIS7_EEvOT_
// 0x1066250 _ZNSt3__16vectorIPN6engine22PostProcessColorFilter13TonemapShaderENS_9allocatorIS4_EEE21__push_back_slow_pathIS4_EEvOT_

}  // namespace engine
