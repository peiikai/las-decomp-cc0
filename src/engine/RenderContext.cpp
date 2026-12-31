// build: lto
// Setting of targets in the frame that is being recorded.
#include "engine/RenderPass.h"

namespace engine {

void RenderContext::setColorAndDepthTarget() noexcept {
    const nn::gfx::ColorTargetView* colors[] = {mColorTarget->view(mColorIndex)};
    nn::gfx::setRenderTargets(mCommands, 1, colors, mDepthTarget->view());
}

}  // namespace engine
