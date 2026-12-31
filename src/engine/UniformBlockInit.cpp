// build: lto GpuObject.cpp
// Creation of the blocks of shader constants, with their first values.
#include "engine/UniformBlock.h"

namespace nn { namespace util {
struct __attribute__((visibility("default"))) Vector3f {
    static const Vector3f ConstantZero;
};
}}  // namespace nn::util

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x0ff5000 _ZN6engine30LightCullingDynamicOptionBlock10initializeEv
USED void LightCullingDynamicOptionBlock::initialize() {
    if (mInitialized) return;
    createBuffer("LightCullingDynamicOption", sizeof(mData), 2);
    mData.mValues[0] = 0;
    mInitialized = true;
}

// 0x0ffaa80 _ZN6engine11GlobalBlock10initializeEi
USED void GlobalBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("Global", sizeof(mData), frames);
    mData.reset();
    mInitialized = true;
}

// 0x102eb30 _ZN6engine19ShapeAnimParamBlock10initializeEv
USED void ShapeAnimParamBlock::initialize() {
    if (mInitialized) return;
    createBuffer("shape_anim_param_buf", sizeof(mData), 1);
    mData.mUnknown0 = 0;
    mData.mUnknown4 = 0;
    mInitialized = true;
}

// 0x1031bd0 _ZN6engine10ShapeBlock10initializeEi
USED void ShapeBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("Shape", 0x200, frames);
    mData.reset();
    mInitialized = true;
}

inline void ViewBlock::Data::reset() {
    mUnknown000.setIdentity(1.0f);
    mUnknown040.setIdentity(1.0f);
    mUnknown080 = Vector4{};
    mUnknown090.setIdentity(0.0f);
    mUnknown0d0.setIdentity(0.0f);
    mUnknown110.setIdentity(1.0f);
    mUnknown150.setIdentity(1.0f);
    mUnknown190.setIdentity(1.0f);
    mUnknown1d0 = Vector4{};
    mUnknown1e0 = Vector4{};
    mUnknown1f0.setIdentity(0.0f);
    for (float& x : mUnknown230) x = 0.0f;
    mUnknown258 = 1;
    mUnknown25c = 0;
    mUnknown260 = Vector4{};
    mUnknown270 = Vector4{1.0f / 1024, 1.0f / 1024, 0.0f, 0.0f};
    mUnknown280 = Vector4{100000.0f, 100000.0f, 100000.0f, 100000.0f};
    for (Matrix& m : mCascades) m.setIdentity(1.0f);
    mUnknown3d0 = reinterpret_cast<const Vector3&>(nn::util::Vector3f::ConstantZero);
    mUnknown3e0 = reinterpret_cast<const Vector3&>(nn::util::Vector3f::ConstantZero);
    mUnknown3f0 = 0;
    for (Vector3& v : mUnknown400) v = Vector3{{0, 0}};
    for (int i = 0; i < 4; i++) {
        mBias[i].y = 0.000001f * (1 << i);
        mBias[i].x = 0.00005f * (1 << i);
        mBias[i].z = 0.00005f * 10.0f * (1 << i);
    }
}

// 0x1040e70 _ZN6engine9ViewBlock10initializeEi
USED void ViewBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("View", 0x400, frames);
    mData.reset();
    mInitialized = true;
}

// 0x1061120 _ZN6engine19PFXSrcTexParamBlock10initializeEijj
USED void PFXSrcTexParamBlock::initialize(int frames, uint32_t width, uint32_t height) {
    if (mInitialized) return;
    createBuffer("PFXSrcTexParam", sizeof(mData), frames);
    mData.mTexelWidth = 1.0f / width;
    mData.mTexelHeight = 1.0f / height;
    mInitialized = true;
}

// 0x10613f0 _ZN6engine23PFXBrightpassParamBlock10initializeEi
USED void PFXBrightpassParamBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("PFXBrightpassParam", sizeof(Out), frames);
    mData.mUnknown0.x = 0.8f;
    mData.mUnknown0.y = 1.0f;
    mData.mUnknown8 = 100.0f;
    mInitialized = true;
}

// 0x1061c70 _ZN6engine27PFXCompositeScaleParamBlock10initializeEi
USED void PFXCompositeScaleParamBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("PFXCompositeScaleParam", sizeof(mData), frames);
    mData = Vector4{1.0f, 1.0f, 1.0f, 1.0f};
    mInitialized = true;
}

// 0x1066a60 _ZN6engine25PFXAutoExposureParamBlock10initializeEi
USED void PFXAutoExposureParamBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("PFXAutoExposureParam", sizeof(mData), frames);
    mData.mUnknown4 = 0.18f;
    mData.mUnknown8 = 0.01f;
    mData.mUnknownC = 100.1f;
    mFrames = 5.0f;
    mInitialized = true;
}

// 0x1066dc0 _ZN6engine20PFXTonemapParamBlock10initializeEi
USED void PFXTonemapParamBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("PFXTonemapParam", 0x10, frames);
    mData.mUnknown4 = 1.0f;
    mExposure = 1.0f;
    mInitialized = true;
}

// 0x1071810 _ZN6engine20PFXBlurDirParamBlock10initializeEiff
USED void PFXBlurDirParamBlock::initialize(int frames, float x, float y) {
    if (mInitialized) return;
    createBuffer("PFXBlurDirParam", sizeof(mDirection), frames);
    mDirection = Vector2{x, y};
    mScale = 1.0f;
    mInitialized = true;
}

// 0x1070ed0 _ZN6engine16PFXDoFParamBlock10initializeEi
USED void PFXDoFParamBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("PFXDoFParam", sizeof(mData), frames);
    calculate(0.2f, 1000.0f);
    mInitialized = true;
}

// 0x10712f0 _ZN6engine22PFXTiltShiftParamBlock10initializeEi
USED void PFXTiltShiftParamBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("PFXTiltShiftParam", sizeof(Out), frames);
    mPlane = Vector4{0.5f, 0.5f, 0.0f, 1.0f};
    mUnknown20.a.x = 0.3f;
    mUnknown20.a.y = 2.0f;
    mUnknown20.z = 1.0f;
    mUnknown20.w = 1.0f;
    calculate();
    mInitialized = true;
}

// 0x1073d00 _ZN6engine18FastSSAOParamBlock10initializeEijj
USED void FastSSAOParamBlock::initialize(int frames, uint32_t width, uint32_t height) {
    if (mInitialized) return;
    createBuffer("FastSSAOParam", sizeof(Out), frames);
    mData.reset(width, height);
    mInitialized = true;
}

// 0x10749b0 _ZN6engine15PFXAAParamBlock10initializeEijj
USED void PFXAAParamBlock::initialize(int frames, uint32_t width, uint32_t height) {
    if (mInitialized) return;
    createBuffer("PFXAAParam", sizeof(Out), frames);
    mData.mSize = Vector2{float(width), float(height)};
    mData.mUnknown8 = 8.0f;
    mData.mUnknownC = 0.15f;
    mData.mUnknown10 = 3.0f;
    mData.mUnknown14 = 8.0f;
    mData.mUnknown18 = 256.0f;
    mInitialized = true;
}

// 0x10720e0 _ZN6engine14FadeParamBlock10initializeEi
USED void FadeParamBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("FadeParam", sizeof(mColor), frames);
    mColor = Vector4{1.0f, 1.0f, 1.0f, 0.0f};
    mInitialized = true;
}

// 0x1077f20 _ZN6engine17PFXSSAOParamBlock10initializeEijj
USED void PFXSSAOParamBlock::initialize(int frames, uint32_t width, uint32_t height) {
    if (mInitialized) return;
    createBuffer("PFXSSAOParam", 0x140, frames);
    mData.reset(width, height);
    mInitialized = true;
}

// 0x107a5d0 _ZN6engine17PFXQuadParamBlock10initializeEi
USED void PFXQuadParamBlock::initialize(int frames) {
    if (mInitialized) return;
    createBuffer("PFXQuadParam", sizeof(mData), frames);
    mData = Vector4{0.0f, 0.0f, 1.0f, 1.0f};
    mInitialized = true;
}

}  // namespace engine
