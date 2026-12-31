// build: lto GpuObject.cpp Texture.cpp
// What two of the passes for particle effects need before they are used.
#include "engine/EffectPasses.h"
#include "engine/ScreenTextures.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x10856f0 _ZN6engine15EffectFrontPass10initializeEjj
USED void EffectFrontPass::initialize(uint32_t width, uint32_t height) {
    int maxWidth = Graphics::instance().mResources->mWidth, maxHeight = Graphics::instance().mResources->mHeight;
    int format = Graphics::instance().mResources->mDefaultDepth->mTexture->mFormat;
    mTarget = createScreen<ScreenTarget>(width, height, format, maxWidth, maxHeight);
}

// The shadow map is square.
// 0x1086e60 _ZN6engine16EffectShadowPass10initializeEv
USED void EffectShadowPass::initialize() {
    ScreenViewportData info{};
    info.setScreen();
    info.viewport.width = 2048.0f;
    info.viewport.height = 2048.0f;
    info.scissor.width = 2048;
    info.scissor.height = 2048;
    initializeViewport(mTexture, info.state);
}

}  // namespace engine
