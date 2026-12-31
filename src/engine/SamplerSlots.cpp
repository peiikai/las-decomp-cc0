// build: lto
// The places that the views of the older texture class have in the second table of descriptors.
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"
#include "engine/Texture.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

std::recursive_mutex sSamplerSlotMutex;     // 0x1cc8f38

// 0x107aeb0 _ZN6engine19onTextureViewChangeEPNS_11TextureViewE
USED void onTextureViewChange(TextureView* view) noexcept {
    std::lock_guard<std::recursive_mutex> lock(sSamplerSlotMutex);
    int*& slot = *reinterpret_cast<int**>(&view->mImpl.mData[14]);
    if (slot) {
        int index = *slot;
        Graphics::instance().mResources->mSlots[GraphicsResources::cSlots_Sampler].free(index);
        slot = nullptr;
    }
}

}  // namespace engine
