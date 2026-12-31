// build: lto GpuObject.cpp
// The blocks of the blur shaders (vtables 0x1c4a680 and 0x1c4a6e0).
#include "engine/PostProcess.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// Inlined only when the game was linked: the passes were compiled without seeing them.
PFXBlurHParamBlock::PFXBlurHParamBlock() {}
PFXBlurVParamBlock::PFXBlurVParamBlock() {}

// 0x1061720 _ZN6engine21PFXBlurParamBlockBase10initializeEiiiff
USED void PFXBlurParamBlockBase::initialize(int frames, int width, int height, float scale, float strength) {
    if (mInitialized) return;
    createBuffer("PFXBlurParam", sizeof(mValues), frames);
    mWidth = width;
    mHeight = height;
    mScale = scale;
    mOffset = 0.0f;
    mStrength = strength;
    calculate(mValues, width, height, mScale, mOffset, mStrength);
    mInitialized = true;
}

// Two neighbours are read with one sample between them.
static const float kOffsets[] = {-3.2307f, -1.3846f, 0.0f, 1.3846f, 3.2307f};
static const float kWeights[] = {0.07027f, 0.3162f, 0.227f, 0.3162f, 0.07027f};

// 0x10618d0 _ZN6engine18PFXBlurHParamBlock9calculateEPDv4_fiifff
USED void PFXBlurHParamBlock::calculate(Vector4* out, int width, int height, float scale, float offset, float strength) {
    for (int i = 0; i < 5; i++) out[i] = Vector4{(offset + kOffsets[i]) / width * strength, offset / height, scale * kWeights[i], 0.0f};
}
// 0x10619c0 _ZN6engine18PFXBlurVParamBlock9calculateEPDv4_fiifff
USED void PFXBlurVParamBlock::calculate(Vector4* out, int width, int height, float scale, float offset, float strength) {
    for (int i = 0; i < 5; i++) {
        Vector4 v{};
        v[1] = (offset + kOffsets[i]) / height * strength;
        v[0] = offset / width;
        v[2] = scale * kWeights[i];
        out[i] = v;
    }
}

}  // namespace engine
