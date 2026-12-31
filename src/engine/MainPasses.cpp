// build: lto Texture.cpp
// Creation and destruction of the large passes.
#include "engine/MainPasses.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x1005910 _ZN6engine16LightCullingPassC2Ev
USED LightCullingPass::LightCullingPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 2;
    setName("LightCullingPass");
    mColor = Color{0x80, 0x80, 0x80, 0xff};
}
static_assert(sizeof(LightCullingPass) == 0xd8, "");

// 0x1005a80 _ZN6engine16LightCullingPassD2Ev
// 0x1005ad0 _ZN6engine16LightCullingPassD0Ev
LightCullingPass::~LightCullingPass() {}

// 0x1005b00 _ZN6engine16LightCullingPass6resizeEiii
void LightCullingPass::resize(int, int width, int height) {
    mWidth = width;
    mHeight = height;
    mCountX = ceilf(float(width) / float(mTileSize));
    mCountY = ceilf(float(height) / float(mTileSize));
}

inline Color scaled(Color c, float f) {
    return Color{uint8_t(float(c.r) * f), uint8_t(float(c.g) * f), uint8_t(float(c.b) * f), c.a};
}

// 0x10062f0 _ZN6engine15PostProcessPassC2Ev
USED PostProcessPass::PostProcessPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 7;
    setName("PostProcessPass");
    mColor = scaled(Color::ConstantCyan, 0.6f);
}
static_assert(sizeof(PostProcessPass) == 0x88, "");

// 0x1007310 _ZN6engine15PostProcessPass8finalizeEv
void finalizePostProcess() noexcept;    // 0x1079060
USED void PostProcessPass::finalize() noexcept {
    clearChildren();
    mTargets.clear();
    finalizePostProcess();
}

// 0x10064e0 _ZN6engine15PostProcessPassD2Ev
// 0x1006520 _ZN6engine15PostProcessPassD0Ev
PostProcessPass::~PostProcessPass() { finalize(); }

// 0x1006550 _ZN6engine15PostProcessPass6resizeEiii
void PostProcessPass::resize(int index, int width, int height) {
    PostProcessTargets* targets = mTargets[index].get();
    int halfWidth = width / 2, halfHeight = height / 2;
    int quarterWidth = width / 4, quarterHeight = height / 4;
    targets->mColors[0]->resize(width, height);
    targets->mColors[1]->resize(width, height);
    targets->mColors[2]->resize(halfWidth, halfHeight);
    targets->mTargets[0]->resize(halfWidth, halfHeight);
    targets->mTargets[1]->resize(quarterWidth, quarterHeight);
    for (size_t i = 0; mChildren.size() > i; ++i) mChildren[int(i)]->resize(index, width, height);
}

// 0x1009c90 _ZN6engine13ShadowMapPassC2Ev
USED ShadowMapPass::ShadowMapPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 1;
    setName("ShadowMapPass");
    mColor = Color::ConstantCyan;
}
static_assert(sizeof(ShadowMapPass) == 0x8b0, "");

// 0x1009e10 _ZN6engine13ShadowMapPassD2Ev
// 0x1009f00 _ZN6engine13ShadowMapPassD0Ev
ShadowMapPass::~ShadowMapPass() { mSource.reset(); }

// 0x100cca0 _ZN6engine19WaterReflectionPass7TargetsC2Ev
USED WaterReflectionPass::Targets::Targets() noexcept {}
// 0x100d670 _ZN6engine19WaterReflectionPass7TargetsD2Ev
WaterReflectionPass::Targets::~Targets() {}

// 0x100d580 _ZN6engine19WaterReflectionPassC2Ev
USED WaterReflectionPass::WaterReflectionPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 4;
    setName("WaterReflectionPass");
    mColor = Color{0x2e, 0x57, 0x57, 0xff};
}
static_assert(sizeof(WaterReflectionPass) == 0x8d0, "");

// 0x100d780 _ZN6engine19WaterReflectionPassD2Ev
// 0x100d7d0 _ZN6engine19WaterReflectionPassD0Ev
WaterReflectionPass::~WaterReflectionPass() {}

// 0x10003f0 _ZN6engine11CapturePassC2Ev
USED CapturePass::CapturePass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 8;
    setName("CapturePass");
    mColor = Color{0xcc, 0x33, 0x1b, 0xff};
}
static_assert(sizeof(CapturePass) == 0x170, "");

// 0x10005d0 _ZN6engine11CapturePassD2Ev
// 0x10006a0 _ZN6engine11CapturePassD0Ev
CapturePass::~CapturePass() {}

// Type information.
// 0x1005a10 _ZNK6engine16LightCullingPass8isKindOfEPK8TypeInfo
// 0x1005a60 _ZNK6engine16LightCullingPass7getTypeEv
// 0x0fdb0f0 _ZN6engine16LightCullingPass4typeEv
// 0x10063e0 _ZNK6engine15PostProcessPass8isKindOfEPK8TypeInfo
// 0x1006480 _ZNK6engine15PostProcessPass7getTypeEv
// 0x1009da0 _ZNK6engine13ShadowMapPass8isKindOfEPK8TypeInfo
// 0x1009df0 _ZNK6engine13ShadowMapPass7getTypeEv
// 0x0fdb7f0 _ZN6engine13ShadowMapPass4typeEv
// 0x100d710 _ZNK6engine19WaterReflectionPass8isKindOfEPK8TypeInfo
// 0x100d760 _ZNK6engine19WaterReflectionPass7getTypeEv
// 0x0fdb890 _ZN6engine19WaterReflectionPass4typeEv
// 0x10004e0 _ZNK6engine11CapturePass8isKindOfEPK8TypeInfo
// 0x1000570 _ZNK6engine11CapturePass7getTypeEv

}  // namespace engine
