// build: lto Texture.cpp EffectSystem.cpp RenderContext.cpp
// The passes that draw particle effects.
#include "engine/EffectPasses.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x1084610 _ZN6engine16EffectOpaquePassC2Ev
USED EffectOpaquePass::EffectOpaquePass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x1b;
    setName("EffectOpaquePass");
    mColor = Color{0x00, 0x68, 0x00, 0xff};
}

// 0x1084990 _ZN6engine21EffectTranslucentPassC2Ev
USED EffectTranslucentPass::EffectTranslucentPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x1c;
    setName("EffectTranslucentPass");
    mColor = Color{0x00, 0xd0, 0x00, 0xff};
}

// 0x1084c10 _ZN6engine17EffectStencilPassC2Ev
USED EffectStencilPass::EffectStencilPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x1d;
    setName("EffectStencilPass");
    mColor = Color{0x00, 0x68, 0x00, 0xff};
}

// 0x1085c60 _ZN6engine15EffectDepthPassC2Ev
USED EffectDepthPass::EffectDepthPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x1f;
    setName("EffectDepthPass");
    mColor = Color{0x00, 0x68, 0x00, 0xff};
}

// 0x1085110 _ZN6engine15EffectFrontPassC2Ev
USED EffectFrontPass::EffectFrontPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x1e;
    setName("EffectFrontPass");
    mColor = Color{0x00, 0x68, 0x00, 0xff};
}
// 0x1085230 _ZN6engine15EffectFrontPassD2Ev
// 0x10852e0 _ZN6engine15EffectFrontPassD0Ev
EffectFrontPass::~EffectFrontPass() { mTarget.reset(); }

// 0x1086170 _ZN6engine16EffectShadowPassC2Ev
USED EffectShadowPass::EffectShadowPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x18;
    setName("EffectShadowPass");
    mColor = Color{0x00, 0x20, 0x00, 0xff};
}
// 0x10862a0 _ZN6engine16EffectShadowPassD2Ev
// 0x10862e0 _ZN6engine16EffectShadowPassD0Ev
EffectShadowPass::~EffectShadowPass() {}

// 0x1084770 _ZN6engine16EffectOpaquePass6resizeEiii
void EffectOpaquePass::resize(int index, int width, int height) {
    EffectSystem& effects = EffectSystem::instance();
    effects.mColors.at(index)->resize(uint32_t(width), uint32_t(height));
    effects.mTargets.at(index)->resize(uint32_t(width), uint32_t(height));
}

// 0x1084870 _ZN6engine16EffectOpaquePass6renderERNS_13RenderContextE
void EffectOpaquePass::render(RenderContext& context) {
    drawQueue(context);
    EffectSystem::instance().drawOpaque(context, 1, 2);
}

// 0x1084af0 _ZN6engine21EffectTranslucentPass6renderERNS_13RenderContextE
void EffectTranslucentPass::render(RenderContext& context) {
    drawQueue(context);
    EffectSystem::instance().drawTranslucent(context, 1, 2);
}

// 0x1084d70 _ZN6engine17EffectStencilPass6renderERNS_13RenderContextE
void EffectStencilPass::render(RenderContext& context) {
    const DepthStencilState* depthStencil = context.mDepthStencilState;
    context.setDepthTargetOnly();
    drawQueue(context);
    EffectSystem& effects = EffectSystem::instance();
    effects.drawAll(context, 8, 2, 1, 2);
    context.setColorAndDepthTarget();
    context.setDepthStencilState(depthStencil);
}

// 0x1085320 _ZN6engine15EffectFrontPass6renderERNS_13RenderContextE
void EffectFrontPass::render(RenderContext& context) {
    ScreenTarget* target = mTarget.get();
    ColorTarget* color = context.mColorTarget;
    DepthTarget* depth = context.mDepthTarget;
    nn::gfx::clearDepthStencil(context.mCommands, target->view(), 1.0f, 0, 1, nullptr);
    context.setTargets(color, mTarget.get());
    drawQueue(context);
    EffectSystem::instance().drawAll(context, 1, 3, 8, 0);
    context.setTargets(color, depth);
}

// 0x1085dc0 _ZN6engine15EffectDepthPass6renderERNS_13RenderContextE
void EffectDepthPass::render(RenderContext& context) {
    const DepthStencilState* depthStencil = context.mDepthStencilState;
    context.setDepthTargetOnly();
    drawQueue(context);
    EffectSystem& effects = EffectSystem::instance();
    effects.drawAll(context, 1, 2, 0x20, 3);
    context.setColorAndDepthTarget();
    context.setDepthStencilState(depthStencil);
}

// 0x1085310 _ZN6engine15EffectFrontPass6resizeEiii
void EffectFrontPass::resize(int, int width, int height) {
    mTarget->resize(uint32_t(width), uint32_t(height));
}

// 0x1086fa0 _ZN6engine20EffectUnderWaterPassD2Ev
EffectUnderWaterPass::~EffectUnderWaterPass() {}

// 0x1087050 _ZN6engine20EffectUnderWaterPass6renderERNS_13RenderContextE
void EffectUnderWaterPass::render(RenderContext& context) {
    ColorTarget* color = context.mUnderWaterColor;
    DepthTarget* depth = context.mUnderWaterDepth;
    if (!color || !depth) return;
    const nn::gfx::ColorTargetView* colors[] = {color->view()};
    nn::gfx::setRenderTargets(context.mCommands, 1, colors, depth->view());
    nn::gfx::setViewportScissorState(context.mCommands, mViewport.get());
    drawQueue(context);
    drawEffects(context);
    context.setColorAndDepthTarget();
    nn::gfx::setViewportScissorState(context.mCommands, context.mViewport);
}

// 0x1087310 _ZN6engine26EffectUnderWaterOpaquePassC2Ev
USED EffectUnderWaterOpaquePass::EffectUnderWaterOpaquePass() noexcept {
    mId = 0x19;
    setName("EffectUnderWaterOpaquePass");
    mColor = Color{0x00, 0x80, 0xff, 0xff};
}
// 0x1087400 _ZN6engine26EffectUnderWaterOpaquePassD0Ev
EffectUnderWaterOpaquePass::~EffectUnderWaterOpaquePass() {}
// 0x1087440 _ZN6engine26EffectUnderWaterOpaquePass11drawEffectsERNS_13RenderContextE
void EffectUnderWaterOpaquePass::drawEffects(RenderContext& context) { EffectSystem::instance().drawOpaque(context, 4, 1); }

// 0x10875e0 _ZN6engine31EffectUnderWaterTranslucentPassC2Ev
USED EffectUnderWaterTranslucentPass::EffectUnderWaterTranslucentPass() noexcept {
    mId = 0x1a;
    setName("EffectUnderWaterTranslucentPass");
    mColor = Color{0x00, 0xc8, 0xff, 0xff};
}
// 0x10876d0 _ZN6engine31EffectUnderWaterTranslucentPassD0Ev
EffectUnderWaterTranslucentPass::~EffectUnderWaterTranslucentPass() {}
// 0x1087710 _ZN6engine31EffectUnderWaterTranslucentPass11drawEffectsERNS_13RenderContextE
void EffectUnderWaterTranslucentPass::drawEffects(RenderContext& context) { EffectSystem::instance().drawTranslucent(context, 4, 1); }

// 0x107e2a0 _ZN6engine16ManagedSingletonINS_12EffectSystemEE7destroyEPS1_
// 0x107e2b0 _ZN6engine16ManagedSingletonINS_12EffectSystemEE6removeEPS1_

// Type information.
// 0x10846c0 _ZNK6engine16EffectOpaquePass8isKindOfEPK8TypeInfo
// 0x1084710 _ZNK6engine16EffectOpaquePass7getTypeEv
// 0x1084940 _ZN6engine16EffectOpaquePass4typeEv
// 0x1084a40 _ZNK6engine21EffectTranslucentPass8isKindOfEPK8TypeInfo
// 0x1084a90 _ZNK6engine21EffectTranslucentPass7getTypeEv
// 0x1084bc0 _ZN6engine21EffectTranslucentPass4typeEv
// 0x1084cc0 _ZNK6engine17EffectStencilPass8isKindOfEPK8TypeInfo
// 0x1084d10 _ZNK6engine17EffectStencilPass7getTypeEv
// 0x10850c0 _ZN6engine17EffectStencilPass4typeEv
// 0x1085d10 _ZNK6engine15EffectDepthPass8isKindOfEPK8TypeInfo
// 0x1085d60 _ZNK6engine15EffectDepthPass7getTypeEv
// 0x1086120 _ZN6engine15EffectDepthPass4typeEv
// 0x10851c0 _ZNK6engine15EffectFrontPass8isKindOfEPK8TypeInfo
// 0x1085210 _ZNK6engine15EffectFrontPass7getTypeEv
// 0x10856a0 _ZN6engine15EffectFrontPass4typeEv
// 0x1086230 _ZNK6engine16EffectShadowPass8isKindOfEPK8TypeInfo
// 0x1086280 _ZNK6engine16EffectShadowPass7getTypeEv
// 0x1086e10 _ZN6engine16EffectShadowPass4typeEv
// 0x1086fd0 _ZNK6engine20EffectUnderWaterPass8isKindOfEPK8TypeInfo
// 0x1087020 _ZNK6engine20EffectUnderWaterPass7getTypeEv
// 0x1087140 _ZN6engine20EffectUnderWaterPass4typeEv
// 0x10873d0 _ZNK6engine26EffectUnderWaterOpaquePass8isKindOfEPK8TypeInfo
// 0x10873e0 _ZNK6engine26EffectUnderWaterOpaquePass7getTypeEv
// 0x10874e0 _ZN6engine26EffectUnderWaterOpaquePass4typeEv
// 0x10876a0 _ZNK6engine31EffectUnderWaterTranslucentPass8isKindOfEPK8TypeInfo
// 0x10876b0 _ZNK6engine31EffectUnderWaterTranslucentPass7getTypeEv
// 0x10877b0 _ZN6engine31EffectUnderWaterTranslucentPass4typeEv

// 0x1087580 _ZN6engine26EffectUnderWaterOpaquePass5checkEPK8TypeInfo
// 0x1087800 _ZN6engine31EffectUnderWaterTranslucentPass5checkEPK8TypeInfo
}  // namespace engine
