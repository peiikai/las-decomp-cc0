// build: lto
// The pictures that post processing works on.
#include "engine/MainPasses.h"
#include "engine/ScreenTextures.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x1008a90 _ZN6engine18PostProcessTargetsC2Eii
USED PostProcessTargets::PostProcessTargets(int width, int height) {
    int maxWidth = Graphics::instance().mResources->mWidth;
    int maxHeight = Graphics::instance().mResources->mHeight;
    int halfWidth = width / 2, halfHeight = height / 2;
    int quarterWidth = width / 4, quarterHeight = height / 4;
    uint32_t halfMaxWidth = uint32_t(maxWidth) / 2, halfMaxHeight = uint32_t(maxHeight) / 2;
    uint32_t quarterMaxWidth = uint32_t(maxWidth) / 4, quarterMaxHeight = uint32_t(maxHeight) / 4;
    mColors.push_back(createScreen<ScreenColor>(width, height, 0xf05, maxWidth, maxHeight));
    mColors.push_back(createScreen<ScreenColor>(width, height, 0xf05, maxWidth, maxHeight));
    mColors.push_back(createScreen<ScreenColor>(halfWidth, halfHeight, 0xf05, halfMaxWidth, halfMaxHeight));
    mTargets.push_back(createScreen<ScreenTarget>(halfWidth, halfHeight, 0x1307, halfMaxWidth, halfMaxHeight));
    mTargets.push_back(createScreen<ScreenTarget>(quarterWidth, quarterHeight, 0x1307, quarterMaxWidth, quarterMaxHeight));
}

// 0x1007410 _ZN6engine18PostProcessTargetsD2Ev
USED PostProcessTargets::~PostProcessTargets() {
    mTargets.clear();
    mColors.clear();
}

}  // namespace engine
