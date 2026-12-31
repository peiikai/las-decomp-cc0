// build: lto Texture.cpp Blur.cpp GpuObject.cpp
// Creation and destruction of the post processing passes and of the shader factories they use.
#include "engine/GraphicsResources.h"
#include "engine/PostProcess.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x1c4a508
static const char* const kBrightpass0Options[][2] = {
    {"brightpass_mode", "0"},
};
// 0x105e1f0 _ZN6engine19Brightpass0SelectorD0Ev
// 0x105e220 _ZNK6engine19Brightpass0Selector10getOptionsEPi
const char* const (*Brightpass0Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kBrightpass0Options;
}

// 0x1c4a4a0
static const char* const kBrightpass1Options[][2] = {
    {"brightpass_mode", "1"},
};
// 0x105dec0 _ZN6engine19Brightpass1SelectorD0Ev
// 0x105def0 _ZNK6engine19Brightpass1Selector10getOptionsEPi
const char* const (*Brightpass1Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kBrightpass1Options;
}

// 0x1c4acc8
static const char* const kTonemap0Options[][2] = {
    {"tonemap_mode", "0"},
    {"use_auto_exposure", "0"},
    {"use_vignette", "0"},
    {"use_color_transform", "0"},
    {"chromatic_aberration_mode", "0"},
    {"radial_blur_mode", "0"},
};
// 0x1063550 _ZN6engine16Tonemap0SelectorD0Ev
// 0x1063580 _ZNK6engine16Tonemap0Selector10getOptionsEPi
const char* const (*Tonemap0Selector::getOptions(int* count) const)[2] {
    *count = 6;
    return kTonemap0Options;
}

// 0x1c4ac10
static const char* const kTonemap1Options[][2] = {
    {"tonemap_mode", "1"},
    {"use_auto_exposure", "0"},
    {"use_vignette", "0"},
    {"use_color_transform", "0"},
    {"chromatic_aberration_mode", "0"},
    {"radial_blur_mode", "0"},
};
// 0x1063210 _ZN6engine16Tonemap1SelectorD0Ev
// 0x1063240 _ZNK6engine16Tonemap1Selector10getOptionsEPi
const char* const (*Tonemap1Selector::getOptions(int* count) const)[2] {
    *count = 6;
    return kTonemap1Options;
}

// 0x1c4ab58
static const char* const kTonemap1AutoExposureOptions[][2] = {
    {"tonemap_mode", "1"},
    {"use_auto_exposure", "1"},
    {"use_vignette", "0"},
    {"use_color_transform", "0"},
    {"chromatic_aberration_mode", "0"},
    {"radial_blur_mode", "0"},
};
// 0x1062ec0 _ZN6engine28Tonemap1AutoExposureSelectorD0Ev
// 0x1062ef0 _ZNK6engine28Tonemap1AutoExposureSelector10getOptionsEPi
const char* const (*Tonemap1AutoExposureSelector::getOptions(int* count) const)[2] {
    *count = 6;
    return kTonemap1AutoExposureOptions;
}

// 0x1c4aaa0
static const char* const kTonemap2Options[][2] = {
    {"tonemap_mode", "2"},
    {"use_auto_exposure", "0"},
    {"use_vignette", "0"},
    {"use_color_transform", "0"},
    {"chromatic_aberration_mode", "0"},
    {"radial_blur_mode", "0"},
};
// 0x1062b80 _ZN6engine16Tonemap2SelectorD0Ev
// 0x1062bb0 _ZNK6engine16Tonemap2Selector10getOptionsEPi
const char* const (*Tonemap2Selector::getOptions(int* count) const)[2] {
    *count = 6;
    return kTonemap2Options;
}

// 0x1c4a9e8
static const char* const kTonemap2AutoExposureOptions[][2] = {
    {"tonemap_mode", "2"},
    {"use_auto_exposure", "1"},
    {"use_vignette", "0"},
    {"use_color_transform", "0"},
    {"chromatic_aberration_mode", "0"},
    {"radial_blur_mode", "0"},
};
// 0x1062830 _ZN6engine28Tonemap2AutoExposureSelectorD0Ev
// 0x1062860 _ZNK6engine28Tonemap2AutoExposureSelector10getOptionsEPi
const char* const (*Tonemap2AutoExposureSelector::getOptions(int* count) const)[2] {
    *count = 6;
    return kTonemap2AutoExposureOptions;
}

// 0x1c4afb8
static const char* const kShaderPass0Options[][2] = {
    {"shader_pass", "0"},
};
// 0x1064220 _ZN6engine19ShaderPass0SelectorD0Ev
// 0x1064250 _ZNK6engine19ShaderPass0Selector10getOptionsEPi
const char* const (*ShaderPass0Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kShaderPass0Options;
}

// 0x1c4af50
static const char* const kShaderPass1Options[][2] = {
    {"shader_pass", "1"},
};
// 0x1063ef0 _ZN6engine19ShaderPass1SelectorD0Ev
// 0x1063f20 _ZNK6engine19ShaderPass1Selector10getOptionsEPi
const char* const (*ShaderPass1Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kShaderPass1Options;
}

// 0x1c4aee8
static const char* const kShaderPass2Options[][2] = {
    {"shader_pass", "2"},
};
// 0x1063bc0 _ZN6engine19ShaderPass2SelectorD0Ev
// 0x1063bf0 _ZNK6engine19ShaderPass2Selector10getOptionsEPi
const char* const (*ShaderPass2Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kShaderPass2Options;
}

// 0x1c4ae80
static const char* const kShaderPass3Options[][2] = {
    {"shader_pass", "3"},
};
// 0x1063890 _ZN6engine19ShaderPass3SelectorD0Ev
// 0x10638c0 _ZNK6engine19ShaderPass3Selector10getOptionsEPi
const char* const (*ShaderPass3Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kShaderPass3Options;
}

// 0x1c4b4a8
static const char* const kDofFactor0Options[][2] = {
    {"dof_factor_pass", "0"},
};
// 0x1068730 _ZN6engine18DofFactor0SelectorD0Ev
// 0x1068760 _ZNK6engine18DofFactor0Selector10getOptionsEPi
const char* const (*DofFactor0Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kDofFactor0Options;
}

// 0x1c4b440
static const char* const kDofFactor1Options[][2] = {
    {"dof_factor_pass", "1"},
};
// 0x1068400 _ZN6engine18DofFactor1SelectorD0Ev
// 0x1068430 _ZNK6engine18DofFactor1Selector10getOptionsEPi
const char* const (*DofFactor1Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kDofFactor1Options;
}

// 0x1c4b3d8
static const char* const kDofFactor2Options[][2] = {
    {"dof_factor_pass", "2"},
};
// 0x10680d0 _ZN6engine18DofFactor2SelectorD0Ev
// 0x1068100 _ZNK6engine18DofFactor2Selector10getOptionsEPi
const char* const (*DofFactor2Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kDofFactor2Options;
}

// 0x1c4b370
static const char* const kDofFactor3Options[][2] = {
    {"dof_factor_pass", "3"},
};
// 0x1067da0 _ZN6engine18DofFactor3SelectorD0Ev
// 0x1067dd0 _ZNK6engine18DofFactor3Selector10getOptionsEPi
const char* const (*DofFactor3Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kDofFactor3Options;
}

// 0x1c4b308
static const char* const kDofFactor4Options[][2] = {
    {"dof_factor_pass", "4"},
};
// 0x1067a70 _ZN6engine18DofFactor4SelectorD0Ev
// 0x1067aa0 _ZNK6engine18DofFactor4Selector10getOptionsEPi
const char* const (*DofFactor4Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kDofFactor4Options;
}

// 0x1c4b2a0
static const char* const kDofFactor5Options[][2] = {
    {"dof_factor_pass", "5"},
};
// 0x1067740 _ZN6engine18DofFactor5SelectorD0Ev
// 0x1067770 _ZNK6engine18DofFactor5Selector10getOptionsEPi
const char* const (*DofFactor5Selector::getOptions(int* count) const)[2] {
    *count = 1;
    return kDofFactor5Options;
}


// 0x105df10 _ZN6engine18Brightpass0Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x105e040 _ZN6engine18Brightpass0Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x105e070 _ZN6engine18Brightpass0Factory11createModelEPNS_13ShaderArchiveE
// 0x105e1a0 _ZN6engine18Brightpass0Factory12destroyModelEPNS_12ShadingModelE
// 0x105e1d0 _ZN6engine18Brightpass0FactoryD2Ev
// 0x105e1e0 _ZN6engine18Brightpass0FactoryD0Ev
Brightpass0Factory::~Brightpass0Factory() {}

// 0x105dbe0 _ZN6engine18Brightpass1Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x105dd10 _ZN6engine18Brightpass1Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x105dd40 _ZN6engine18Brightpass1Factory11createModelEPNS_13ShaderArchiveE
// 0x105de70 _ZN6engine18Brightpass1Factory12destroyModelEPNS_12ShadingModelE
// 0x105dea0 _ZN6engine18Brightpass1FactoryD2Ev
// 0x105deb0 _ZN6engine18Brightpass1FactoryD0Ev
Brightpass1Factory::~Brightpass1Factory() {}

// 0x1063270 _ZN6engine15Tonemap0Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x10633a0 _ZN6engine15Tonemap0Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x10633d0 _ZN6engine15Tonemap0Factory11createModelEPNS_13ShaderArchiveE
// 0x1063500 _ZN6engine15Tonemap0Factory12destroyModelEPNS_12ShadingModelE
// 0x1063530 _ZN6engine15Tonemap0FactoryD2Ev
// 0x1063540 _ZN6engine15Tonemap0FactoryD0Ev
Tonemap0Factory::~Tonemap0Factory() {}

// 0x1062f30 _ZN6engine15Tonemap1Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1063060 _ZN6engine15Tonemap1Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x1063090 _ZN6engine15Tonemap1Factory11createModelEPNS_13ShaderArchiveE
// 0x10631c0 _ZN6engine15Tonemap1Factory12destroyModelEPNS_12ShadingModelE
// 0x10631f0 _ZN6engine15Tonemap1FactoryD2Ev
// 0x1063200 _ZN6engine15Tonemap1FactoryD0Ev
Tonemap1Factory::~Tonemap1Factory() {}

// 0x1062be0 _ZN6engine27Tonemap1AutoExposureFactory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1062d10 _ZN6engine27Tonemap1AutoExposureFactory15destroySelectorEPNS_14ShaderSelectorE
// 0x1062d40 _ZN6engine27Tonemap1AutoExposureFactory11createModelEPNS_13ShaderArchiveE
// 0x1062e70 _ZN6engine27Tonemap1AutoExposureFactory12destroyModelEPNS_12ShadingModelE
// 0x1062ea0 _ZN6engine27Tonemap1AutoExposureFactoryD2Ev
// 0x1062eb0 _ZN6engine27Tonemap1AutoExposureFactoryD0Ev
Tonemap1AutoExposureFactory::~Tonemap1AutoExposureFactory() {}

// 0x10628a0 _ZN6engine15Tonemap2Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x10629d0 _ZN6engine15Tonemap2Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x1062a00 _ZN6engine15Tonemap2Factory11createModelEPNS_13ShaderArchiveE
// 0x1062b30 _ZN6engine15Tonemap2Factory12destroyModelEPNS_12ShadingModelE
// 0x1062b60 _ZN6engine15Tonemap2FactoryD2Ev
// 0x1062b70 _ZN6engine15Tonemap2FactoryD0Ev
Tonemap2Factory::~Tonemap2Factory() {}

// 0x1062550 _ZN6engine27Tonemap2AutoExposureFactory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1062680 _ZN6engine27Tonemap2AutoExposureFactory15destroySelectorEPNS_14ShaderSelectorE
// 0x10626b0 _ZN6engine27Tonemap2AutoExposureFactory11createModelEPNS_13ShaderArchiveE
// 0x10627e0 _ZN6engine27Tonemap2AutoExposureFactory12destroyModelEPNS_12ShadingModelE
// 0x1062810 _ZN6engine27Tonemap2AutoExposureFactoryD2Ev
// 0x1062820 _ZN6engine27Tonemap2AutoExposureFactoryD0Ev
Tonemap2AutoExposureFactory::~Tonemap2AutoExposureFactory() {}

// 0x1063f40 _ZN6engine18ShaderPass0Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1064070 _ZN6engine18ShaderPass0Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x10640a0 _ZN6engine18ShaderPass0Factory11createModelEPNS_13ShaderArchiveE
// 0x10641d0 _ZN6engine18ShaderPass0Factory12destroyModelEPNS_12ShadingModelE
// 0x1064200 _ZN6engine18ShaderPass0FactoryD2Ev
// 0x1064210 _ZN6engine18ShaderPass0FactoryD0Ev
ShaderPass0Factory::~ShaderPass0Factory() {}

// 0x1063c10 _ZN6engine18ShaderPass1Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1063d40 _ZN6engine18ShaderPass1Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x1063d70 _ZN6engine18ShaderPass1Factory11createModelEPNS_13ShaderArchiveE
// 0x1063ea0 _ZN6engine18ShaderPass1Factory12destroyModelEPNS_12ShadingModelE
// 0x1063ed0 _ZN6engine18ShaderPass1FactoryD2Ev
// 0x1063ee0 _ZN6engine18ShaderPass1FactoryD0Ev
ShaderPass1Factory::~ShaderPass1Factory() {}

// 0x10638e0 _ZN6engine18ShaderPass2Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1063a10 _ZN6engine18ShaderPass2Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x1063a40 _ZN6engine18ShaderPass2Factory11createModelEPNS_13ShaderArchiveE
// 0x1063b70 _ZN6engine18ShaderPass2Factory12destroyModelEPNS_12ShadingModelE
// 0x1063ba0 _ZN6engine18ShaderPass2FactoryD2Ev
// 0x1063bb0 _ZN6engine18ShaderPass2FactoryD0Ev
ShaderPass2Factory::~ShaderPass2Factory() {}

// 0x10635b0 _ZN6engine18ShaderPass3Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x10636e0 _ZN6engine18ShaderPass3Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x1063710 _ZN6engine18ShaderPass3Factory11createModelEPNS_13ShaderArchiveE
// 0x1063840 _ZN6engine18ShaderPass3Factory12destroyModelEPNS_12ShadingModelE
// 0x1063870 _ZN6engine18ShaderPass3FactoryD2Ev
// 0x1063880 _ZN6engine18ShaderPass3FactoryD0Ev
ShaderPass3Factory::~ShaderPass3Factory() {}

// 0x1068450 _ZN6engine17DofFactor0Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1068580 _ZN6engine17DofFactor0Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x10685b0 _ZN6engine17DofFactor0Factory11createModelEPNS_13ShaderArchiveE
// 0x10686e0 _ZN6engine17DofFactor0Factory12destroyModelEPNS_12ShadingModelE
// 0x1068710 _ZN6engine17DofFactor0FactoryD2Ev
// 0x1068720 _ZN6engine17DofFactor0FactoryD0Ev
DofFactor0Factory::~DofFactor0Factory() {}

// 0x1068120 _ZN6engine17DofFactor1Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1068250 _ZN6engine17DofFactor1Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x1068280 _ZN6engine17DofFactor1Factory11createModelEPNS_13ShaderArchiveE
// 0x10683b0 _ZN6engine17DofFactor1Factory12destroyModelEPNS_12ShadingModelE
// 0x10683e0 _ZN6engine17DofFactor1FactoryD2Ev
// 0x10683f0 _ZN6engine17DofFactor1FactoryD0Ev
DofFactor1Factory::~DofFactor1Factory() {}

// 0x1067df0 _ZN6engine17DofFactor2Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1067f20 _ZN6engine17DofFactor2Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x1067f50 _ZN6engine17DofFactor2Factory11createModelEPNS_13ShaderArchiveE
// 0x1068080 _ZN6engine17DofFactor2Factory12destroyModelEPNS_12ShadingModelE
// 0x10680b0 _ZN6engine17DofFactor2FactoryD2Ev
// 0x10680c0 _ZN6engine17DofFactor2FactoryD0Ev
DofFactor2Factory::~DofFactor2Factory() {}

// 0x1067ac0 _ZN6engine17DofFactor3Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1067bf0 _ZN6engine17DofFactor3Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x1067c20 _ZN6engine17DofFactor3Factory11createModelEPNS_13ShaderArchiveE
// 0x1067d50 _ZN6engine17DofFactor3Factory12destroyModelEPNS_12ShadingModelE
// 0x1067d80 _ZN6engine17DofFactor3FactoryD2Ev
// 0x1067d90 _ZN6engine17DofFactor3FactoryD0Ev
DofFactor3Factory::~DofFactor3Factory() {}

// 0x1067790 _ZN6engine17DofFactor4Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x10678c0 _ZN6engine17DofFactor4Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x10678f0 _ZN6engine17DofFactor4Factory11createModelEPNS_13ShaderArchiveE
// 0x1067a20 _ZN6engine17DofFactor4Factory12destroyModelEPNS_12ShadingModelE
// 0x1067a50 _ZN6engine17DofFactor4FactoryD2Ev
// 0x1067a60 _ZN6engine17DofFactor4FactoryD0Ev
DofFactor4Factory::~DofFactor4Factory() {}

// 0x1067460 _ZN6engine17DofFactor5Factory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x1067590 _ZN6engine17DofFactor5Factory15destroySelectorEPNS_14ShaderSelectorE
// 0x10675c0 _ZN6engine17DofFactor5Factory11createModelEPNS_13ShaderArchiveE
// 0x10676f0 _ZN6engine17DofFactor5Factory12destroyModelEPNS_12ShadingModelE
// 0x1067720 _ZN6engine17DofFactor5FactoryD2Ev
// 0x1067730 _ZN6engine17DofFactor5FactoryD0Ev
DofFactor5Factory::~DofFactor5Factory() {}


// 0x105d8e0 _ZN6engine13RenderTextureD2Ev
// 0x105d920 _ZN6engine13RenderTextureD0Ev
RenderTexture::~RenderTexture() {}

// 0x1075240 _ZN6engine10BlurBlocksC2Ev
BlurBlocks::BlurBlocks() {}
// 0x105d540 _ZN6engine16PostProcessBloom4BlurC2Ev
PostProcessBloom::Blur::Blur() : mLevels() {}
// 0x105d290 _ZN6engine16PostProcessBloomC2Ev
USED PostProcessBloom::PostProcessBloom() : RenderPass(0xff, "RenderPass") {
    mId = 0x22;
    setName("PostProcessBloom");
    mColor = Color{0xcc, 0x00, 0xcc, 0xff};
}
static_assert(sizeof(PostProcessBloom) == 0xb30, "");

// 0x105fd30 _ZN6engine16PostProcessBloom9CompositeD2Ev
PostProcessBloom::Composite::~Composite() {}
// 0x105d6c0 _ZN6engine16PostProcessBloom3AddD2Ev
PostProcessBloom::Add::~Add() {}
// 0x105d6f0 _ZN6engine16PostProcessBloom6ReduceD2Ev
PostProcessBloom::Reduce::~Reduce() {}
// 0x105d750 _ZN6engine16PostProcessBloom4BlurD2Ev
PostProcessBloom::Blur::~Blur() {}
// 0x105d960 _ZN6engine16PostProcessBloom10Brightpass5clearEv
void PostProcessBloom::Brightpass::clear() { mShaders.clear(); }
// 0x105d7e0 _ZN6engine16PostProcessBloom10BrightpassD2Ev
PostProcessBloom::Brightpass::~Brightpass() { clear(); }
// 0x105d820 _ZN6engine16PostProcessBloom7TargetsD2Ev
PostProcessBloom::Targets::~Targets() {}

// 0x105e240 _ZN6engine16PostProcessBloomD2Ev
// 0x105e2a0 _ZN6engine16PostProcessBloomD0Ev
PostProcessBloom::~PostProcessBloom() {}

// 0x1062330 _ZN6engine22PostProcessColorFilter12AutoExposureC2Ev
PostProcessColorFilter::AutoExposure::AutoExposure() : mTextures() {}
// 0x1062480 _ZN6engine22PostProcessColorFilter7TonemapC2Ev
PostProcessColorFilter::Tonemap::Tonemap() {}
// 0x1062270 _ZN6engine22PostProcessColorFilterC2Ev
USED PostProcessColorFilter::PostProcessColorFilter() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x26;
    setName("PostProcessColorFilter");
    mColor = Color{0xcc, 0x00, 0xcc, 0xff};
}
static_assert(sizeof(PostProcessColorFilter) == 0x518, "");

// 0x1064270 _ZN6engine22PostProcessColorFilterD2Ev
// 0x1064460 _ZN6engine22PostProcessColorFilterD0Ev
PostProcessColorFilter::~PostProcessColorFilter() {}

// 0x1067350 _ZN6engine23PostProcessDepthOfField7FactorsC2Ev
PostProcessDepthOfField::Factors::Factors() {}
// 0x1066f20 _ZN6engine23PostProcessDepthOfFieldC2Ev
USED PostProcessDepthOfField::PostProcessDepthOfField() noexcept : RenderPass(0xff, "RenderPass"), mTextures(), mTextures2() {
    mId = 0x25;
    setName("PostProcessDepthOfField");
    mColor = Color{0xcc, 0x00, 0xcc, 0xff};
}
static_assert(sizeof(PostProcessDepthOfField) == 0x960, "");

// 0x106f480 _ZN6engine23PostProcessDepthOfField7ShaderID2Ev
PostProcessDepthOfField::ShaderI::~ShaderI() {}
// 0x106f4b0 _ZN6engine23PostProcessDepthOfField7ShaderHD2Ev
PostProcessDepthOfField::ShaderH::~ShaderH() {}
// 0x106f4e0 _ZN6engine23PostProcessDepthOfField7ShaderGD2Ev
PostProcessDepthOfField::ShaderG::~ShaderG() {}
// 0x106f510 _ZN6engine23PostProcessDepthOfField7ShaderFD2Ev
PostProcessDepthOfField::ShaderF::~ShaderF() {}
// 0x106f540 _ZN6engine23PostProcessDepthOfField7ShaderED2Ev
PostProcessDepthOfField::ShaderE::~ShaderE() {}
// 0x106f570 _ZN6engine23PostProcessDepthOfField7ShaderDD2Ev
PostProcessDepthOfField::ShaderD::~ShaderD() {}
// 0x106f7f0 _ZN6engine23PostProcessDepthOfField7Factors7Shader0D2Ev
PostProcessDepthOfField::Factors::Shader0::~Shader0() {}
// 0x106f7c0 _ZN6engine23PostProcessDepthOfField7Factors7Shader1D2Ev
PostProcessDepthOfField::Factors::Shader1::~Shader1() {}
// 0x106f790 _ZN6engine23PostProcessDepthOfField7Factors7Shader2D2Ev
PostProcessDepthOfField::Factors::Shader2::~Shader2() {}
// 0x106f760 _ZN6engine23PostProcessDepthOfField7Factors7Shader3D2Ev
PostProcessDepthOfField::Factors::Shader3::~Shader3() {}
// 0x106f730 _ZN6engine23PostProcessDepthOfField7Factors7Shader4D2Ev
PostProcessDepthOfField::Factors::Shader4::~Shader4() {}
// 0x106f700 _ZN6engine23PostProcessDepthOfField7Factors7Shader5D2Ev
PostProcessDepthOfField::Factors::Shader5::~Shader5() {}
// 0x106f5a0 _ZN6engine23PostProcessDepthOfField7FactorsD2Ev
PostProcessDepthOfField::Factors::~Factors() {}
// 0x106f5f0 _ZN6engine23PostProcessDepthOfField7ShaderCD2Ev
PostProcessDepthOfField::ShaderC::~ShaderC() {}
// 0x106f620 _ZN6engine23PostProcessDepthOfField7ShaderBD2Ev
PostProcessDepthOfField::ShaderB::~ShaderB() {}
// 0x106f650 _ZN6engine23PostProcessDepthOfField7ShaderAD2Ev
PostProcessDepthOfField::ShaderA::~ShaderA() {}

// 0x1068780 _ZN6engine23PostProcessDepthOfFieldD2Ev
// 0x1068940 _ZN6engine23PostProcessDepthOfFieldD0Ev
PostProcessDepthOfField::~PostProcessDepthOfField() {}

// 0x1072240 _ZN6engine19PostProcessFastSsaoC2Ev
USED PostProcessFastSsao::PostProcessFastSsao() noexcept : RenderPass(0xff, "RenderPass"), mTextures() {
    mId = 0x24;
    setName("PostProcessFastSsao");
    mColor = Color{0xcc, 0x00, 0xcc, 0xff};
}
static_assert(sizeof(PostProcessFastSsao) == 0x260, "");

// 0x10732e0 _ZN6engine19PostProcessFastSsao7ShaderCD2Ev
PostProcessFastSsao::ShaderC::~ShaderC() {}
// 0x1073310 _ZN6engine19PostProcessFastSsao7ShaderBD2Ev
PostProcessFastSsao::ShaderB::~ShaderB() {}
// 0x1073340 _ZN6engine19PostProcessFastSsao7ShaderAD2Ev
PostProcessFastSsao::ShaderA::~ShaderA() {}

// 0x1072390 _ZN6engine19PostProcessFastSsaoD2Ev
// 0x1072410 _ZN6engine19PostProcessFastSsaoD0Ev
PostProcessFastSsao::~PostProcessFastSsao() {}

// 0x1075070 _ZN6engine15PostProcessSsaoC2Ev
USED PostProcessSsao::PostProcessSsao() noexcept : RenderPass(0xff, "RenderPass"), mTextures() {
    mId = 0x23;
    setName("PostProcessSsao");
    mColor = Color{0xcc, 0x00, 0xcc, 0xff};
}
static_assert(sizeof(PostProcessSsao) == 0x650, "");

// 0x1076d40 _ZN6engine15PostProcessSsao7ShaderBD2Ev
PostProcessSsao::ShaderB::~ShaderB() {}
// 0x1076d70 _ZN6engine15PostProcessSsao7ShaderAD2Ev
PostProcessSsao::ShaderA::~ShaderA() {}
// 0x1076da0 _ZN6engine15PostProcessSsao4BlurD2Ev
PostProcessSsao::Blur::~Blur() {}

// 0x1075290 _ZN6engine15PostProcessSsaoD2Ev
// 0x1075370 _ZN6engine15PostProcessSsaoD0Ev
PostProcessSsao::~PostProcessSsao() {}

// 0x1073ee0 _ZN6engine15PostProcessFxaaC2Ev
USED PostProcessFxaa::PostProcessFxaa() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x28;
    setName("PostProcessFxaa");
    mColor = Color{0xcc, 0x00, 0xcc, 0xff};
}
static_assert(sizeof(PostProcessFxaa) == 0xe8, "");

// 0x1073fb0 _ZN6engine15PostProcessFxaaD2Ev
// 0x1073ff0 _ZN6engine15PostProcessFxaaD0Ev
PostProcessFxaa::~PostProcessFxaa() {}

// 0x1074460 _ZN6engine15PostProcessFxaa10initializeEii
USED void PostProcessFxaa::initialize(int width, int height) noexcept {
    mSmoothing.initialize(Graphics::instance().mResources->mFrameCount, width, height);
}

// 0x1074b40 _ZN6engine20PostProcessGrayScaleC2Ev
USED PostProcessGrayScale::PostProcessGrayScale() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x20;
    setName("PostProcessGrayScale");
    mColor = Color{0xcc, 0x00, 0xcc, 0xff};
}
static_assert(sizeof(PostProcessGrayScale) == 0x88, "");

// 0x1074bf0 _ZN6engine20PostProcessGrayScaleD2Ev
// 0x1074c40 _ZN6engine20PostProcessGrayScaleD0Ev
PostProcessGrayScale::~PostProcessGrayScale() {}

// 0x1071990 _ZN6engine15PostProcessFadeC2Ev
USED PostProcessFade::PostProcessFade() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 0x27;
    setName("PostProcessFade");
    mColor = Color{0xcc, 0x00, 0xcc, 0xff};
}
static_assert(sizeof(PostProcessFade) == 0xd0, "");

// 0x1071a60 _ZN6engine15PostProcessFadeD2Ev
// 0x1071ab0 _ZN6engine15PostProcessFadeD0Ev
PostProcessFade::~PostProcessFade() {}

}  // namespace engine
