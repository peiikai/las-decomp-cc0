// build: lto
// The places that texture views have in the table of descriptors.
#include "engine/GraphicsResources.h"
#include "engine/RenderTargets.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

std::recursive_mutex sSlotMutex;        // 0x1cc8f18

// 0x10dd2b0 _ZN6engine12TextureSlots7releaseEPN2nn3gfx11TextureViewE
__attribute__((always_inline)) USED void TextureSlots::release(nn::gfx::TextureView* view) noexcept {
    std::lock_guard<std::recursive_mutex> lock(sSlotMutex);
    if (int* slot = view->mSlot) {
        int index = *slot;
        Graphics::instance().mResources->mSlots[GraphicsResources::cSlots_Texture].free(index);
        view->mSlot = nullptr;
    }
}

}  // namespace engine
