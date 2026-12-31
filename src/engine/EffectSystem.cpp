// build: lto
// Drawing of particle effects.
#include "engine/EffectPasses.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

__attribute__((always_inline)) void EffectSystem::drawAll(RenderContext& context, uint32_t kinds, int group, uint32_t path, int pass) {
    if (isHidden()) return;
    prepare();
    nn::gfx::CommandBuffer* commands = context.mCommands;
    setView(context, group);
    select(kinds, group, path);
    {
        EffectDrawParam param = {&context, uint8_t(pass), group};
        mSystem->draw(group, commands, 1, &param);
    }
}

// 0x1082400 _ZN6engine12EffectSystem10drawOpaqueERNS_13RenderContextEji
USED void EffectSystem::drawOpaque(RenderContext& context, uint32_t kinds, int group) { drawAll(context, kinds, group, 2, 0); }

static inline void copyTexture(nn::gfx::CommandBuffer* commands, GpuTexture* to, GpuTexture* from) {
    nn::gfx::Subresource place;
    place.mipLevel = 0;
    place.arrayIndex = 0;
    nn::gfx::CopyRegion region;
    region.width = from->mWidth;
    region.height = from->mHeight;
    region.subresource.setDefault();
    region.subresource.mipLevel = 0;
    region.subresource.arrayIndex = 0;
    nn::gfx::copyTexture(commands, to->mTexture, place, 0, 0, 0, from->mTexture, region);
}

// 0x1082670 _ZN6engine12EffectSystem15drawTranslucentERNS_13RenderContextEji
USED void EffectSystem::drawTranslucent(RenderContext& context, uint32_t kinds, int group) {
    if (isHidden()) return;
    prepare();
    nn::gfx::CommandBuffer* commands = context.mCommands;
    setView(context, group);
    if (group != 1) {
        nn::gfx::flushMemory(commands, 0x100);
        copyTexture(commands, mTargets.at(context.mScreen)->mTexture.mObject, context.mDepthTarget->mTexture.mObject);
        mSystem->setDepthTexture(group, mTargets.at(context.mScreen)->mTexture->mSlots[0]);
    }
    select(kinds, group, 0x40);
    {
        EffectDrawParam param = {&context, 0, group};
        mSystem->draw(group, commands, 1, &param);
    }
    select(kinds, group, 1);
    {
        EffectDrawParam param = {&context, 0, group};
        mSystem->draw(group, commands, 1, &param);
    }
    select(kinds, group, 0x10);
    {
        EffectDrawParam param = {&context, 0, group};
        mSystem->draw(group, commands, 1, &param);
    }
    if (group != 1) {
        nn::gfx::flushMemory(commands, 0x80);
        copyTexture(commands, mColors.at(context.mScreen)->mTexture.mObject, context.mColorTarget->mTexture.mObject);
        mSystem->setColorTexture(group, mColors.at(context.mScreen)->mTexture->mSlots[0]);
        select(kinds, group, 4);
        {
            EffectDrawParam param = {&context, 0, group};
            mSystem->draw(group, commands, 1, &param);
        }
    }
}

}  // namespace engine
