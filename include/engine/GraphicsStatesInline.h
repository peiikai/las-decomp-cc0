#pragma once
// The parts of the fixed function states that need the graphics system.
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"

namespace engine {

__attribute__((always_inline)) inline void BlendState::finalize() noexcept {
    if (!mInitialized) return;
    void* memory = mImpl.getMemory();
    mImpl.finalize(Graphics::instance().mResources->mDevice);
    if (memory) deallocate(memory);
    mInitialized = false;
}
__attribute__((always_inline)) inline BlendState::~BlendState() { finalize(); }

inline void DepthStencilState::initialize(const nn::gfx::DepthStencilStateInfo& info) noexcept {
    void* device = Graphics::instance().mResources->mDevice;
    mImpl.initialize(device, info);
    mInfo.mInfo = info;
    mInitialized = true;
}
inline void DepthStencilState::finalize() noexcept {
    if (!mInitialized) return;
    mImpl.finalize(Graphics::instance().mResources->mDevice);
    mInitialized = false;
}
__attribute__((always_inline)) inline DepthStencilState::~DepthStencilState() { finalize(); }

inline void RasterizerState::initialize(const nn::gfx::RasterizerStateInfo& info) noexcept {
    void* device = Graphics::instance().mResources->mDevice;
    mImpl.initialize(device, info);
    mInfo = info;
    mInitialized = true;
}
inline void RasterizerState::finalize() noexcept {
    if (!mInitialized) return;
    mImpl.finalize(Graphics::instance().mResources->mDevice);
    mInitialized = false;
}
__attribute__((always_inline)) inline RasterizerState::~RasterizerState() { finalize(); }

}  // namespace engine
