// build: lto
// Bloom: keep what is bright, make it smaller and blur it three times, add it up and put it over the picture.
#include "engine/ScreenQuad.h"

#define INLINE __attribute__((always_inline)) inline
#define USED __attribute__((used))      // called from other files

namespace engine {

INLINE const nn::gfx::ColorTargetView* getView(RenderContext& context, const RenderTexture& target) noexcept { return target.mViews.at(context.mScreen)->view(); }
INLINE void setTarget(RenderContext& context, const RenderTexture& target) {
    const nn::gfx::ColorTargetView* views[] = {getView(context, target)};
    nn::gfx::setRenderTargets(context.mCommands, 1, views, nullptr);
    nn::gfx::setViewportScissorState(context.mCommands, reinterpret_cast<const nn::gfx::ViewportScissorState*>(&target.mTexture));
}
INLINE void update(UniformBlock& block, int frame) { block.update(frame); }

// 0x105f110 _ZN6engine16PostProcessBloom4Blur4drawERNS_13RenderContextEiRNS_13RenderTextureES5_S5_
USED void PostProcessBloom::Blur::draw(RenderContext& context, int level, RenderTexture& source, RenderTexture& between, RenderTexture& target) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    Level& pair = mLevels[level];
    nn::gfx::setShader(mShader->binding()->code(), commands);

    wait(context);
    setTarget(context, between);
    drawBlock(commands, frame, mShader.get(), pair.mHorizontal);
    setPointTexture(commands, mShader.get(), mSlot.a.mValue, getTexture(source, frame));
    drawScreenQuad(context, mShader);

    wait(context);
    setTarget(context, target);
    drawBlock(commands, frame, mShader.get(), pair.mVertical);
    setPointTexture(commands, mShader.get(), mSlot.a.mValue, getTexture(between, frame));
    drawScreenQuad(context, mShader);
}

// 0x105f850 _ZN6engine16PostProcessBloom3Add4drawERNS_13RenderContextERNS_13RenderTextureES5_S5_
USED void PostProcessBloom::Add::draw(RenderContext& context, RenderTexture& texture0, RenderTexture& texture1, RenderTexture& target) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    nn::gfx::flushMemory(commands, 0x180);
    nn::gfx::invalidate(commands, 0x20);
    setTarget(context, target);
    setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(texture0, frame));
    setPointTexture(commands, mShader.get(), mSlots.b.mValue, getTexture(texture1, frame));
    drawScreenQuad(context, mShader);
}

INLINE void PostProcessBloom::Brightpass::draw(RenderContext& context, RenderTexture& target) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    nn::gfx::setShader(mShaders[mMode]->binding()->code(), commands);
    wait(context);
    setTarget(context, target);
    update(mSource, frame);
    mShaders[mMode]->setBlock(commands, frame, mSource);
    update(mParam, frame);
    mShaders[mMode]->setBlock(commands, frame, mParam);
    setPointTexture(commands, mShaders[mMode].get(), mSlot.a.mValue, context.mBright->mTexture.mObject);
    ScreenQuad& quad = ScreenQuad::instance();
    quad.draw(context, mShaders[mMode].get());
}
INLINE void PostProcessBloom::Composite::draw(RenderContext& context, GpuTexture* texture0, RenderTexture& texture1) {
    nn::gfx::CommandBuffer* commands = context.mCommands;
    int frame = context.mScreen;
    beginScreenShader(context, commands, mShader);
    setScreenOutput(context);
    setScreenBlock(commands, frame, mShader, mScale);
    setPointTexture(commands, mShader.get(), mSlots.a.mValue, getTexture(texture1, frame));
    setLinearTexture(commands, mShader.get(), mSlots.b.mValue, texture0);
    drawScreenQuad(context, mShader);
}

// 0x105e790 _ZN6engine16PostProcessBloom6renderERNS_13RenderContextE
USED void PostProcessBloom::render(RenderContext& context) {
    RenderTexture* textures = mTargets.mTextures;
    mBrightpass.draw(context, textures[0]);
    mBlur.draw(context, 1, textures[0], textures[3], textures[2]);
    mBlur.draw(context, 2, textures[2], textures[5], textures[4]);
    mBlur.draw(context, 3, textures[4], textures[7], textures[6]);
    mAdd.mShader->set(context.mCommands);
    mAdd.draw(context, textures[6], textures[4], textures[5]);
    mAdd.draw(context, textures[5], textures[2], textures[3]);
    mComposite.draw(context, context.mSource->mTexture.mObject, textures[3]);
}

}  // namespace engine
