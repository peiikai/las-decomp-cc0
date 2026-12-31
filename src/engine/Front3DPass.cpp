// build: lto Blit.cpp RenderContext.cpp
// Draws the models over the user interface with a depth texture of their own.
#include <vector>
#include "engine/ScreenQuad.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x1003c50 _ZN6engine11Front3DPass6renderERNS_13RenderContextE
USED void Front3DPass::render(RenderContext& context) {
    size_t count = mChildren.size();
    std::vector<RenderPass*> passes;
    passes.reserve(count);
    void* zPrePass = nullptr;     // without its type: only this gives the order the game has
    size_t i = 0;
    while (count > i) {
        RenderPass* pass = getChild(i++);
        if (!pass->isEnabled()) continue;
        if (pass->getId() == 0x12)
            zPrePass = pass;
        else
            passes.push_back(pass);
    }
    nn::gfx::CommandBuffer* commands = context.mCommands;
    nn::gfx::flushMemory(commands, 0x180);
    nn::gfx::invalidate(commands, 0x20);
    ColorTarget* color = context.mColorTarget;
    DepthTarget* depth = context.mDepthTarget;
    GpuTexture *to = mTarget->mTexture.mObject, *from = depth->mTexture.mObject;
    blit(context.mCommands, to->mTexture, {0, 0, to->mWidth, to->mHeight}, from->mTexture, {0, 0, from->mWidth, from->mHeight}, 0);
    nn::gfx::clearDepthStencil(commands, mTarget->view(), 1.0f, 0, 1, nullptr);
    context.replaceTargets(color, mTarget.get());
    sortQueue();
    for (RenderPass* pass : passes) pass->draw(context);
    context.replaceTargets(color, depth);
    static_cast<RenderPass*>(zPrePass)->draw(context);
    context.setColorAndDepthTarget();
}

}  // namespace engine
