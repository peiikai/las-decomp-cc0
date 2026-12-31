#pragma once
// How passes make the textures they draw into. All names are ours.
#include "engine/GraphicsResources.h"
#include "engine/RenderTargets.h"
#include "engine/Texture.h"

namespace nn { namespace gfx {
struct SamplerInfoData {
    uint8_t mAddressU, mAddressV, mAddressW, mUnknown3;
    short mUnknown4;
    short mFilter;          // +0x06
    int mUnknown8[2];
    uint64_t mReserved[2];
};
class SamplerInfo : public SamplerInfoData {        // size 0x20
public:
    SamplerInfo() : SamplerInfoData() { setDefault(); }
    void setDefault() noexcept;     // 0x113df90
};
struct ViewportInfoData { float x, y, width, height, minDepth, maxDepth; int mReserved[6]; };
struct ViewportInfo : ViewportInfoData { void setDefault() noexcept; };     // 0x113e120
struct ScissorInfoData { int x, y, width, height; int mReserved[4]; };
struct ScissorInfo : ScissorInfoData { void setDefault() noexcept; };       // 0x113e130
struct ViewportScissorStateInfoData {
    uint8_t mScissor : 1;
    short mViewportCount, mScissorCount;
    const ViewportInfo* mViewports;
    const ScissorInfo* mScissors;
    uint64_t mReserved;
};
class ViewportScissorStateInfo : public ViewportScissorStateInfoData { public: void setDefault() noexcept; };     // 0x113e140
}}  // namespace nn::gfx

namespace engine {

int64_t acquireSamplerSlot(TextureView* sampler);       // 0x107ac50
template <class T> void destroyTexture(T* texture);     // ScreenTextures.cpp
template <class T> using ScreenPtr = std::unique_ptr<T, void (*)(T*)>;

// Targets come from another part of the heap than the textures behind them.
template <class T> __attribute__((always_inline)) inline T* newScreenTarget(Graphics& graphics, const nn::gfx::TextureInfo& info, size_t maxWidth, size_t maxHeight) {
    graphics.mHeap->setGroup(1);
    T* target = new (graphics.mHeap->alloc(sizeof(T), 8)) T();
    if (target) target->initialize(info, maxWidth, maxHeight);
    return target;
}
inline nn::gfx::TextureInfo describeScreen(Graphics&, int width, int height, int format) noexcept {
    nn::gfx::TextureInfo info;
    info.setDefault();
    info.mWidth = width;
    info.mHeight = height;
    info.mUsage = 0x20;
    info.mFormat = format;
    return info;
}
// A target for a part of the screen, with the size it can grow to.
template <class T> __attribute__((always_inline)) inline ScreenPtr<T> createScreen(uint32_t width, uint32_t height, int format, size_t maxWidth, size_t maxHeight) {
    nn::gfx::TextureInfo info = describeScreen(Graphics::instance(), width, height, format);
    return ScreenPtr<T>(newScreenTarget<T>(Graphics::instance(), info, maxWidth, maxHeight), destroyTexture<T>);
}

__attribute__((always_inline)) inline void initializeSampler(TextureView& sampler, const nn::gfx::SamplerInfo& info) noexcept {
    if (sampler.mInitialized) return;
    sampler.mImpl.initialize(Graphics::instance().mResources->mDevice, info);
    sampler.mSlot = acquireSamplerSlot(&sampler);
    sampler.mInitialized = true;
}
__attribute__((always_inline)) inline void initializeViewport(Texture& state, const nn::gfx::ViewportScissorStateInfo& info) noexcept {
    if (state.mInitialized) return;
    state.mImpl.initialize(Graphics::instance().mResources->mDevice, info);
    state.mInitialized = true;
}
struct ScreenViewportData {
    nn::gfx::ViewportScissorStateInfo state;
    nn::gfx::ViewportInfo viewport;
    nn::gfx::ScissorInfo scissor;
    void set(int width, int height) noexcept {
        state.setDefault();
        state.mScissor = true;
        state.mViewportCount = 1;
        state.mScissorCount = 1;
        state.mViewports = &viewport;
        state.mScissors = &scissor;
        viewport.setDefault();
        viewport.width = width;
        viewport.height = height;
        scissor.setDefault();
        scissor.width = width;
        scissor.height = height;
    }
    ScreenViewportData* setScreen() noexcept;      // 0xfe26f0: as large as the screen
};
// One viewport and one scissor rectangle over a whole target.
struct ScreenViewport : ScreenViewportData {
    ScreenViewport(int width, int height) : ScreenViewportData() {
        state.setDefault();
        state.mScissor = true;
        state.mViewportCount = 1;
        state.mScissorCount = 1;
        state.mViewports = &viewport;
        state.mScissors = &scissor;
        viewport.setDefault();
        viewport.width = width;
        viewport.height = height;
        scissor.setDefault();
        scissor.width = width;
        scissor.height = height;
    }
};

}  // namespace engine
