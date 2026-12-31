// build: lto
// What is mirrored in a water surface: the textures it is drawn into.
#include "engine/MainPasses.h"
#include "engine/ScreenTextures.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x100cd10 _ZN6engine19WaterReflectionPass7Targets10initializeEjj
USED void WaterReflectionPass::Targets::initialize(uint32_t width, uint32_t height) {
    GraphicsResources* resources = Graphics::instance().mResources;
    float maxWidth = uint32_t(resources->mWidth), maxHeight = uint32_t(resources->mHeight);
    int depthFormat = resources->mDefaultDepth->mTexture->mFormat;
    uint32_t halfWidth = width * 0.5f, halfHeight = height * 0.5f;
    size_t halfMaxWidth = int(uint32_t(maxWidth * 0.5f)), halfMaxHeight = int(uint32_t(maxHeight * 0.5f));
    mColor = createScreen<ScreenColor>(halfWidth, halfHeight, 0xb01, halfMaxWidth, halfMaxHeight);
    mTarget = createScreen<ScreenTarget>(halfWidth, halfHeight, depthFormat, halfMaxWidth, halfMaxHeight);
    nn::gfx::SamplerInfo info;
    info.mFilter = 0x2a;
    initializeSampler(mView0, info);
    info.mFilter = 0x15;
    initializeSampler(mView1, info);
    ScreenViewport viewport(halfWidth, halfHeight);
    initializeViewport(mTexture, viewport.state);
}

}  // namespace engine
