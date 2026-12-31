// build: lto GpuObject.cpp Texture.cpp
// The post processing effects follow a new size of the picture.
#include "engine/PostProcess.h"
#include "engine/ScreenTextures.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x0fe26f0 _ZN6engine18ScreenViewportData9setScreenEv
USED ScreenViewportData* ScreenViewportData::setScreen() noexcept {
    uint32_t screenWidth = Graphics::instance().mResources->mScreenWidth;
    uint32_t screenHeight = Graphics::instance().mResources->mScreenHeight;
    float w = screenWidth, h = screenHeight;
    int width = w, height = h;
    state.setDefault();
    state.mScissor = true;
    state.mViewportCount = 1;
    state.mScissorCount = 1;
    state.mViewports = &viewport;
    state.mScissors = &scissor;
    viewport.setDefault();
    viewport.width = width;
    viewport.height = height;
    scissor.setDefault();
    scissor.width = width;
    scissor.height = height;
    return this;
}

// The same as Texture::finalize, only that the game has no counts for it.
__attribute__((always_inline)) inline void finalizeState(Texture& state) noexcept {
    if (state.mInitialized) {
        state.mImpl.finalize(Graphics::instance().mResources->mDevice);
        state.mInitialized = false;
    }
}

// 0x1079350 _ZN6engine13RenderTexture10initializeEiiiiii
USED void RenderTexture::initialize(int frames, int width, int height, int format, int maxWidth, int maxHeight) noexcept {
    auto& views = mViews;
    for (uint32_t i = 0; i < uint32_t(frames); i++) {
        ScreenPtr<ScreenColor> target = createScreen<ScreenColor>(width, height, format, maxWidth, maxHeight);
        views.push_back(std::move(reinterpret_cast<RenderTargetViewPtr&>(target)));
    }
    ScreenViewportData info{};
    info.setScreen();
    info.viewport.width = uint32_t(width);
    info.viewport.height = uint32_t(height);
    info.scissor.width = width;
    info.scissor.height = height;
    initializeViewport(mTexture, info.state);
}

// 0x1079760 _ZN6engine13RenderTexture6resizeEiii
USED void RenderTexture::resize(int index, int width, int height) {
    reinterpret_cast<ScreenColor*>(mViews.at(index).get())->resize(uint32_t(width), uint32_t(height));
    finalizeState(mTexture);
    ScreenViewportData info{};
    info.setScreen();
    info.viewport.width = uint32_t(width);
    info.viewport.height = uint32_t(height);
    info.scissor.width = width;
    info.scissor.height = height;
    initializeViewport(mTexture, info.state);
}

inline void setTexelSize(PFXSrcTexParamBlock& block, uint32_t width, uint32_t height) {
    block.mData.mTexelWidth = 1.0f / width;
    block.mData.mTexelHeight = 1.0f / height;
}
inline void resizeBlur(PFXBlurParamBlockBase& block, float width, float height) {
    block.mWidth = width;
    block.mHeight = height;
    block.calculate(block.mValues, block.mWidth, block.mHeight, block.mScale, block.mOffset, block.mStrength);
}

// 0x1072440 _ZN6engine19PostProcessFastSsao6resizeEiii
USED void PostProcessFastSsao::resize(int index, int width, int height) {
    uint32_t w = width, h = height;
    mTextures[0].resize(index, w / 2, h / 2);
    mTextures[1].resize(index, w / 2, h / 2);
    mParam.mData.mSize = Vector4{0.0f, 0.0f, float(w), float(h)};
    mParam.mData.mUnknown10 = Vector2{float(w), float(h)};
}

// 0x10753a0 _ZN6engine15PostProcessSsao6resizeEiii
USED void PostProcessSsao::resize(int index, int width, int height) {
    int w4 = float(uint32_t(width)) * 0.25f, h4 = float(uint32_t(height)) * 0.25f;
    int w8 = w4 / 2, h8 = h4 / 2;
    mTextures[0].resize(index, w4, h4);
    mTextures[1].resize(index, w4, h4);
    mTextures[2].resize(index, w4, h4);
    mTextures[3].resize(index, w4, h4);
    mTextures[4].resize(index, w8, h8);
    mTextures[5].resize(index, w8, h8);
    float w = w4, h = h4;
    reinterpret_cast<float*>(mOcclusion.mParam.mData.mValues)[0x4c] = 1.0f / w;
    reinterpret_cast<float*>(mOcclusion.mParam.mData.mValues)[0x4d] = 1.0f / h;
    resizeBlur(mBlur.mBlocks.mHorizontal, w, h);
    resizeBlur(mBlur.mBlocks.mVertical, w, h);
}

// Half or a quarter of a length, but at least one.
inline uint32_t part(uint32_t length, uint32_t shift) {
    length >>= shift;
    return length ? length : 1;
}

// 0x1068970 _ZN6engine23PostProcessDepthOfField6resizeEiii
USED void PostProcessDepthOfField::resize(int index, int width, int height) {
    uint32_t w2 = part(width, 1), h2 = part(height, 1), w4 = part(width, 2), h4 = part(height, 2);
    mTextures[0].resize(index, width, height);
    mTextures[1].resize(index, width, height);
    mTextures[2].resize(index, w2, h2);
    mTextures[3].resize(index, w2, h2);
    mTextures[4].resize(index, w4, h4);
    mTextures[5].resize(index, w4, h4);
    mTextures2[0].resize(index, w4, h4);
    mTextures2[1].resize(index, w4, h4);
    mTextures2[2].resize(index, w4, h4);
    setTexelSize(mSources[0], width, height);
    setTexelSize(mSources[1], w2, h2);
    setTexelSize(mSources[2], w4, h4);
}

inline void resizeLevel(PostProcessBloom::Blur::Level& level, float width, float height) {
    resizeBlur(level.mHorizontal, width, height);
    resizeBlur(level.mVertical, width, height);
}

// 0x105e2d0 _ZN6engine16PostProcessBloom6resizeEiii
USED void PostProcessBloom::resize(int index, int width, int height) {
    Graphics::instance();
    Graphics::instance();
    float w = float(width);
    float w4 = w * 0.25f;
    float h = float(height);
    float h4 = h * 0.25f;
    Size sizes[5];
    sizes[0] = {int(w * 0.5f), int(h * 0.5f)};
    sizes[1] = {int(w4), int(h4)};
    sizes[2] = {int(w4 * 0.5f), int(h4 * 0.5f)};
    sizes[3] = {int(w4 * 0.25f), int(h4 * 0.25f)};
    sizes[4] = {int(w4 * 0.125f), int(h4 * 0.125f)};
    for (int i = 0; i < 4; i++) {
        mTargets.mTextures[i * 2].resize(index, sizes[i + 1].width, sizes[i + 1].height);
        mTargets.mTextures[i * 2 + 1].resize(index, sizes[i + 1].width, sizes[i + 1].height);
    }
    setTexelSize(mBrightpass.mSource, sizes[0].width, sizes[0].height);
    resizeLevel(mBlur.mLevels[0], sizes[1].width, sizes[1].height);
    resizeLevel(mBlur.mLevels[1], sizes[2].width, sizes[2].height);
    resizeLevel(mBlur.mLevels[2], sizes[3].width, sizes[3].height);
    resizeLevel(mBlur.mLevels[3], sizes[4].width, sizes[4].height);
    for (int i = 0; i < 3; i++) setTexelSize(mReduce.mSources[i], sizes[i + 1].width, sizes[i + 1].height);
}

}  // namespace engine
