// build: lto
// The fixed function states of all passes. What the states are for is told by PassStateKind.
#include "engine/GraphicsStatesInline.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

static inline void* allocate(int group, size_t size, size_t alignment) {
    Graphics& graphics = Graphics::instance();
    graphics.mHeap->setGroup(group);
    return graphics.mHeap->alloc(size, alignment);
}

// 0x1015780 _ZN6engine10BlendState10initializeERNS_9BlendInfoE
USED void BlendState::initialize(BlendInfo& info) noexcept {
    nn::gfx::BlendTargetStateInfo* target = &info.mTarget;
    info.mState.mTargetCount = 1;
    info.mState.mTargets = target;
    size_t size = nn::gfx::BlendStateImpl::getRequiredMemorySize(info.mState);
    void* memory = allocate(3, size, 8);
    if (!memory) return;
    mImpl.setMemory(memory, size);
    mImpl.initialize(Graphics::instance().mResources->mDevice, info.mState);
    mInfo.mState = info.mState;
    mInfo.mTarget = *target;
    mInitialized = true;
}

// 0x1011850 _ZN6engine10PassStatesC2Ev
USED PassStates::PassStates() : mStates() {}

// 0x1012420 _ZN6engine9PassStateD2Ev
USED PassState::~PassState() { finalize(); }

// 0x10126e0 _ZN6engine9PassState8finalizeEv
USED void PassState::finalize() {
    mRasterizer.finalize();
    mDepthStencil.finalize();
    mBlend.finalize();
}

// 0x1012980 _ZN6engine10PassStatesD2Ev
USED PassStates::~PassStates() { finalize(); }

// 0x1012a40 _ZN6engine10PassStates8finalizeEv
USED void PassStates::finalize() {
    mStates.m00.finalize();
    mStates.m01.finalize();
    mStates.m02.finalize();
    mStates.m03.finalize();
    mStates.m04.finalize();
    mStates.m05.finalize();
    mStates.m06.finalize();
    mStates.m07.finalize();
    mStates.m08.finalize();
    mStates.m09.finalize();
    mStates.m10.finalize();
    mStates.m11.finalize();
    mStates.m12.finalize();
    mStates.m13.finalize();
    mStates.m14.finalize();
    mStates.m15.finalize();
    mStates.m16.finalize();
}

enum Compare : uint8_t { cCompare_Equal = 2, cCompare_NotEqual = 5, cCompare_Always = 7 };
static inline void setAlpha(nn::gfx::BlendTargetStateInfo& target) {
    target.mEnabled = true;
    target.mColorSource = 6;
    target.mColorTarget = 7;
    target.mColorOp = 0;
    target.mAlphaSource = 6;
    target.mAlphaTarget = 7;
    target.mAlphaOp = 0;
}
static inline void setAdd(nn::gfx::BlendTargetStateInfo& target) {
    target.mEnabled = true;
    target.mColorSource = 6;
    target.mColorTarget = 1;
    target.mColorOp = 0;
    target.mAlphaSource = 6;
    target.mAlphaTarget = 1;
    target.mAlphaOp = 0;
}

// 0x1012b00 _ZN6engine10PassStates10initializeEv
USED void PassStates::initialize() {
    {   // ZPre
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m00.mBlend;
        blend.mTarget.setDefault();
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthWrite = true;
        mStates.m00.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m00.mRasterizer.initialize(rasterizer);
    }
    {
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m01.mBlend;
        blend.mTarget.setDefault();
        setAlpha(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthWrite = true;
        mStates.m01.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m01.mRasterizer.initialize(rasterizer);
    }
    {   // Add
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m02.mBlend;
        blend.mTarget.setDefault();
        setAdd(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        mStates.m02.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m02.mRasterizer.initialize(rasterizer);
    }
    {   // Opacity
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m03.mBlend;
        blend.mTarget.setDefault();
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthCompare = cCompare_Equal;
        mStates.m03.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m03.mRasterizer.initialize(rasterizer);
    }
    {   // Translucent
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m04.mBlend;
        blend.mTarget.setDefault();
        setAlpha(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthCompare = cCompare_Equal;
        mStates.m04.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m04.mRasterizer.initialize(rasterizer);
    }
    {   // UnderWaterAdd
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m05.mBlend;
        blend.mTarget.setDefault();
        setAdd(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthCompare = cCompare_Equal;
        mStates.m05.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m05.mRasterizer.initialize(rasterizer);
    }
    {
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m06.mBlend;
        blend.mTarget.setDefault();
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthWrite = true;
        mStates.m06.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        rasterizer.mDepthBiasSlope = 1.0f;
        rasterizer.mDepthBias = 1;
        mStates.m06.mRasterizer.initialize(rasterizer);
    }
    {
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m07.mBlend;
        blend.mTarget.setDefault();
        state.initialize(blend);
        depthStencil.setDefault();
        mStates.m07.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        rasterizer.mCull = 0;
        mStates.m07.mRasterizer.initialize(rasterizer);
    }
    {
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m08.mBlend;
        blend.mTarget.setDefault();
        setAlpha(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        mStates.m08.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        rasterizer.mCull = 0;
        mStates.m08.mRasterizer.initialize(rasterizer);
    }
    {
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m09.mBlend;
        blend.mTarget.setDefault();
        setAdd(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        mStates.m09.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        rasterizer.mCull = 0;
        mStates.m09.mRasterizer.initialize(rasterizer);
    }
    {   // DecalReceiveZPre
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m10.mBlend;
        nn::gfx::StencilStateInfo& front = depthStencil.mFront;
        blend.mTarget.setDefault();
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthWrite = true;
        depthStencil.mStencilTest = true;
        depthStencil.mStencilReadMask = 1;
        depthStencil.mStencilWriteMask = 1;
        front.setDefault();
        front.mPass = 2;
        front.mReference = 1;
        mStates.m10.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m10.mRasterizer.initialize(rasterizer);
    }
    {   // OpacityZPre
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m11.mBlend;
        nn::gfx::StencilStateInfo& front = depthStencil.mFront;
        blend.mTarget.setDefault();
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthWrite = true;
        depthStencil.mStencilTest = true;
        depthStencil.mStencilReadMask = 1;
        depthStencil.mStencilWriteMask = 1;
        front.setDefault();
        front.mPass = 1;
        mStates.m11.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m11.mRasterizer.initialize(rasterizer);
    }
    {   // Decal
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m12.mBlend;
        nn::gfx::StencilStateInfo& front = depthStencil.mFront;
        blend.mTarget.setDefault();
        setAlpha(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mStencilTest = true;
        depthStencil.mStencilReadMask = 1;
        depthStencil.mStencilWriteMask = 1;
        front.setDefault();
        front.mCompare = cCompare_Equal;
        front.mReference = 1;
        mStates.m12.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m12.mRasterizer.initialize(rasterizer);
    }
    {   // FrontIgnore
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m13.mBlend;
        nn::gfx::StencilStateInfo& front = depthStencil.mFront;
        blend.mTarget.setDefault();
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthCompare = cCompare_Equal;
        depthStencil.mStencilTest = true;
        depthStencil.mStencilReadMask = 4;
        depthStencil.mStencilWriteMask = 4;
        front.setDefault();
        front.mPass = 2;
        front.mReference = 4;
        mStates.m13.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m13.mRasterizer.initialize(rasterizer);
    }
    {   // Front3DOpacity
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m14.mBlend;
        nn::gfx::StencilStateInfo& front = depthStencil.mFront;
        blend.mTarget.setDefault();
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mDepthTest = true;
        depthStencil.mDepthWrite = true;
        depthStencil.mStencilTest = true;
        depthStencil.mStencilReadMask = 4;
        depthStencil.mStencilWriteMask = 4;
        front.setDefault();
        front.mCompare = cCompare_NotEqual;
        front.mReference = 4;
        mStates.m14.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m14.mRasterizer.initialize(rasterizer);
    }
    {   // Front3DTranslucent
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m15.mBlend;
        nn::gfx::StencilStateInfo& front = depthStencil.mFront;
        blend.mTarget.setDefault();
        setAlpha(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mStencilTest = true;
        depthStencil.mStencilReadMask = 4;
        depthStencil.mStencilWriteMask = 4;
        front.setDefault();
        front.mCompare = cCompare_NotEqual;
        front.mReference = 4;
        mStates.m15.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m15.mRasterizer.initialize(rasterizer);
    }
    {   // Front3DAdd
        BlendInfo blend{};
        nn::gfx::DepthStencilStateInfo depthStencil{};
        nn::gfx::RasterizerStateInfo rasterizer{};
        BlendState& state = mStates.m16.mBlend;
        nn::gfx::StencilStateInfo& front = depthStencil.mFront;
        blend.mTarget.setDefault();
        setAdd(blend.mTarget);
        state.initialize(blend);
        depthStencil.setDefault();
        depthStencil.mStencilTest = true;
        depthStencil.mStencilReadMask = 4;
        depthStencil.mStencilWriteMask = 4;
        front.setDefault();
        front.mCompare = cCompare_NotEqual;
        front.mReference = 4;
        mStates.m16.mDepthStencil.initialize(depthStencil);
        rasterizer.setDefault();
        rasterizer.mScissor = true;
        mStates.m16.mRasterizer.initialize(rasterizer);
    }
}

}  // namespace engine
