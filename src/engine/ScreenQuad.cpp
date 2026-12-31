// build: lto GpuObject.cpp Texture.cpp
// What every quad over a screen needs: its vertices, and states for depth, blending and sampling.
#include "engine/GraphicsStatesInline.h"
#include "engine/ScreenQuad.h"
#include "engine/ScreenTextures.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x1079d40 _ZN6engine6GpuPtrINS_12VertexBufferEED2Ev
// 0x1079d80 _ZN6engine6GpuPtrINS_11IndexBufferEED2Ev

// 0x10782f0 _ZN6engine10ScreenQuadC2Ev
USED ScreenQuad::ScreenQuad() noexcept : mSamplers() {}

// 0x1078b20 _ZN6engine10ScreenQuadD2Ev
USED ScreenQuad::~ScreenQuad() {}

enum Filter : short { cFilter_Point = 0x2a, cFilter_Linear = 0x15 };
__attribute__((always_inline)) static inline void initializeSampler(TextureView& sampler, Filter filter) {
    nn::gfx::SamplerInfoData info{};
    info.mAddressU = 2;
    info.mAddressV = 2;
    info.mAddressW = 2;
    info.mFilter = filter;
    initializeSampler(sampler, static_cast<nn::gfx::SamplerInfo&>(info));
}

// 0x1078450 _ZN6engine10ScreenQuad10initializeEv
USED void ScreenQuad::initialize() {
    initializeSampler(mSamplers.mPoint, cFilter_Point);
    initializeSampler(mSamplers.mLinear, cFilter_Linear);
    nn::gfx::DepthStencilStateInfo depth{};
    depth.setDefault();
    depth.mDepthTest = true;
    depth.mDepthWrite = false;
    depth.mDepthCompare = 7;
    mNoDepth.initialize(depth);
    depth.mStencilTest = true;
    depth.mStencilReadMask = 2;
    depth.mStencilWriteMask = 2;
    depth.mFront.setDefault();
    depth.mFront.mCompare = 5;
    depth.mFront.mReference = 2;
    mStencilNotEqual.initialize(depth);
    nn::gfx::RasterizerStateInfo rasterizer{};
    rasterizer.setDefault();
    rasterizer.mUnknown4 = false;
    rasterizer.mDepthClip = true;
    rasterizer.mScissor = true;
    rasterizer.mCull = 2;
    rasterizer.mTopology = 3;
    mRasterizer.initialize(rasterizer);
    BlendInfo blend{};
    blend.mState.setDefault();
    blend.mTarget.setDefault();
    mOpaque.initialize(blend);
    blend.mTarget.mEnabled = true;
    blend.mTarget.mColorSource = 6;
    blend.mTarget.mColorTarget = 7;
    blend.mTarget.mColorOp = 0;
    blend.mTarget.mAlphaSource = 6;
    blend.mTarget.mAlphaTarget = 7;
    blend.mTarget.mAlphaOp = 0;
    mTranslucent.initialize(blend);
    mParam.initialize(Graphics::instance().mResources->mFrameCount);
    mVertexState.initialize();
    mBuffers.initialize();
}

}  // namespace engine
