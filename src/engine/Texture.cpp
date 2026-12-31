// build: lto GpuObject.cpp
// Pictures on the GPU.
#include "engine/Heap.h"
#include "engine/RenderPass.h"
#include "engine/Texture.h"

namespace engine {

void onTextureViewChange(TextureView* view) noexcept;   // 0x107aeb0

// Always inlined, but only when the game was linked: the callers were compiled without knowing that these cannot throw.
Texture::Texture() : mInitialized(false) {}
TextureView::TextureView() : mSlot(-1), mInitialized(false) {}

void Texture::finalize() noexcept {
    if (mInitialized) {
        mImpl.finalize(Graphics::instance().mResources->mDevice);
        mInitialized = false;
    }
}

// 0x0fe25f0 _ZN6engine7TextureD2Ev
__attribute__((used)) Texture::~Texture() noexcept { finalize(); }

// 0x0fe1000 _ZN6engine11TextureView8finalizeEv
__attribute__((used)) void TextureView::finalize() noexcept {
    if (mInitialized) {
        onTextureViewChange(this);
        mImpl.finalize(Graphics::instance().mResources->mDevice);
        mInitialized = false;
    }
}

}  // namespace engine
