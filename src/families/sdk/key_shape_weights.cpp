// flags: -g
// Used by key_shapes.cpp, in a file of its own as in the game: the count of the weights is read again in every loop of the
// caller, so this was not inlined there before the link.
#include "sdk/key_shapes.h"

namespace engine {
void KeyShapes::Shape::writeWeights(const float* weights) const {
    float* to = static_cast<float*>(mWeights->get(Graphics::instance().mResources->mFrame)->map());
    for (int k = 0; k < mKeyCount; ++k) to[k] = weights[k];
    mWeights->get(Graphics::instance().mResources->mFrame)->unmap();
}
}  // namespace engine
