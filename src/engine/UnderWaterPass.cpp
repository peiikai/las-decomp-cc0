// build: lto Texture.cpp
// What lies under a water surface: the textures it is drawn into and the drawing.
#include <string.h>
#include "engine/RenderPass.h"
#include "engine/ScreenTextures.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x100b0b0 _ZN6engine17UnderWaterTargetsC2Ev
USED UnderWaterTargets::UnderWaterTargets() noexcept {}

// 0x100b130 _ZN6engine17UnderWaterTargets10initializeEjj
USED void UnderWaterTargets::initialize(uint32_t width, uint32_t height) {
    GraphicsResources* resources = Graphics::instance().mResources;
    float maxWidth = uint32_t(resources->mWidth), maxHeight = uint32_t(resources->mHeight);
    int colorFormat = resources->mDefaultColor->mTexture->mFormat, depthFormat = resources->mDefaultDepth->mTexture->mFormat;
    uint32_t halfWidth = width * 0.5f, halfHeight = height * 0.5f;
    size_t halfMaxWidth = int(uint32_t(maxWidth * 0.5f)), halfMaxHeight = int(uint32_t(maxHeight * 0.5f));
    mSurface = createScreen<ScreenTarget>(halfWidth, halfHeight, depthFormat, halfMaxWidth, halfMaxHeight);
    mColor = createScreen<ScreenColor>(halfWidth, halfHeight, colorFormat, halfMaxWidth, halfMaxHeight);
    mDepth = createScreen<ScreenTarget>(halfWidth, halfHeight, depthFormat, halfMaxWidth, halfMaxHeight);
    nn::gfx::SamplerInfo info;
    info.mFilter = 0x2a;
    initializeSampler(mColorSampler, info);
    info.mFilter = 0x15;
    initializeSampler(mSurfaceSampler, info);
    initializeSampler(mDepthSampler, info);
    ScreenViewport viewport(halfWidth, halfHeight);
    initializeViewport(mViewport, viewport.state);
}

// 0x100bd50 _ZN6engine17UnderWaterTargetsD2Ev
USED UnderWaterTargets::~UnderWaterTargets() {}

inline bool isUnderWaterVisible(const RenderContext& context) {
    std::shared_ptr<WaterSurfaces> water = context.mWater.lock();
    return water && water->getCount() != 0;
}

// 0x100bf00 _ZN6engine14UnderWaterPass6renderERNS_13RenderContextE
USED void UnderWaterPass::render(RenderContext& context) {
    context.setWaterSurface(mTargets.mSurface.get(), &mTargets.mSurfaceSampler);
    context.setUnderWater(mTargets.mColor.get(), mTargets.mDepth.get(), &mTargets.mColorSampler, &mTargets.mDepthSampler);
    if (!isUnderWaterVisible(context)) return;
    nn::gfx::CommandBuffer* commands = context.mCommands;
    nn::gfx::clearDepthStencil(commands, mTargets.mSurface->view(), 1.0f, 0, 1, nullptr);
    nn::gfx::clearColor(commands, mTargets.mColor->view(), nullptr, 0.0f, 0.0f, 0.0f, 0.0f);
    nn::gfx::clearDepthStencil(commands, mTargets.mDepth->view(), 1.0f, 0, 1, nullptr);
    nn::gfx::setViewportScissorState(commands, reinterpret_cast<const nn::gfx::ViewportScissorState*>(&mTargets.mViewport));
    mTargets.mOldColor = context.mColorTarget;
    mTargets.mOldDepth = context.mDepthTarget;
    const UniformBlock* view = context.mView;
    context.replaceTargets(mTargets.mColor.get(), mTargets.mDepth.get());
    mView.mData = static_cast<const ViewBlock*>(view)->mData;
    float scale = float(mTargets.mColor->mTexture->mWidth) / float(context.mWidth);
    mView.mData.mUnknown1e0[2] = scale;
    mView.mData.mUnknown1e0[3] = scale;
    UniformBlock& block = mView;
    block.update(context.mScreen);
    context.mView = &mView;
    RenderPass::render(context);
    context.mView = view;
    context.replaceTargets(mTargets.mOldColor, mTargets.mOldDepth);
    nn::gfx::setViewportScissorState(context.mCommands, context.mViewport);
}

}  // namespace engine
