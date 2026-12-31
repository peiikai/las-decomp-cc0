// build: lto
// The shader factories, and the shading models and selectors with blocks of constants of their own.
#include "engine/GraphicsResources.h"
#include "engine/ShaderObjects.h"
#include "util/StringView.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

bool updateShadingModel(void* object, void* device);     // 0x113d8e0, something of nn::g3d::ShadingModelObj

// 0x0ff3790 _ZN6engine12ShadingModelD2Ev
USED ShadingModel::~ShadingModel() {
    if (mInitialized) {
        if (mObjectMemory) deallocate(mObjectMemory);
        mInitialized = false;
    }
}

// 0x0ff3d10 _ZN6engine12ShadingModel6updateEi
USED bool ShadingModel::update(int frame) { return updateShadingModel(&mObject, Graphics::instance().mResources->mDevice); }

// 0x0ff4930 _ZN6engine17LightCullingModel6updateEi
USED bool LightCullingModel::update(int frame) {
    int* choices = mChoices.get();
    LightCullingDynamicOptionBlock* block = mBlock.get();
    block->mData.mValues[0] = choices[0];
    bool result = updateShadingModel(&mObject, Graphics::instance().mResources->mDevice);
    mBlock->update(frame);
    return result;
}

// 0x0ff2a00 _ZN6engine18DynamicOptionModelD2Ev
// 0x0ff2a50 _ZN6engine18DynamicOptionModelD0Ev
USED DynamicOptionModel::~DynamicOptionModel() {}

// 0x0ff1c70 _ZN6engine17PerObjectSelectorD2Ev
// 0x0ff1cc0 _ZN6engine17PerObjectSelectorD0Ev
USED PerObjectSelector::~PerObjectSelector() {}

// 0x0ff0d30 _ZN6engine16PerObjectFactory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x0ff0e60 _ZN6engine16PerObjectFactory15destroySelectorEPNS_14ShaderSelectorE
// 0x0ff0e90 _ZN6engine16PerObjectFactory11createModelEPNS_13ShaderArchiveE
// 0x0ff0fd0 _ZN6engine16PerObjectFactory12destroyModelEPNS_12ShadingModelE
// 0x0ff1000 _ZN6engine16PerObjectFactoryD2Ev
// 0x0ff1010 _ZN6engine16PerObjectFactoryD0Ev
USED PerObjectFactory::~PerObjectFactory() {}

// 0x0ff0a50 _ZN6engine12PlainFactory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x0ff0b80 _ZN6engine12PlainFactory15destroySelectorEPNS_14ShaderSelectorE
// 0x0ff0bb0 _ZN6engine12PlainFactory11createModelEPNS_13ShaderArchiveE
// 0x0ff0ce0 _ZN6engine12PlainFactory12destroyModelEPNS_12ShadingModelE
// 0x0ff0d10 _ZN6engine12PlainFactoryD2Ev
// 0x0ff0d20 _ZN6engine12PlainFactoryD0Ev
USED PlainFactory::~PlainFactory() {}

// 0x0ff0760 _ZN6engine16ShapeAnimFactory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x0ff0890 _ZN6engine16ShapeAnimFactory15destroySelectorEPNS_14ShaderSelectorE
// 0x0ff08c0 _ZN6engine16ShapeAnimFactory11createModelEPNS_13ShaderArchiveE
// 0x0ff0a00 _ZN6engine16ShapeAnimFactory12destroyModelEPNS_12ShadingModelE
// 0x0ff0a30 _ZN6engine16ShapeAnimFactoryD2Ev
// 0x0ff0a40 _ZN6engine16ShapeAnimFactoryD0Ev
USED ShapeAnimFactory::~ShapeAnimFactory() {}

// 0x0ff0480 _ZN6engine19LightCullingFactory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x0ff05b0 _ZN6engine19LightCullingFactory15destroySelectorEPNS_14ShaderSelectorE
// 0x0ff05e0 _ZN6engine19LightCullingFactory11createModelEPNS_13ShaderArchiveE
// 0x0ff0710 _ZN6engine19LightCullingFactory12destroyModelEPNS_12ShadingModelE
// 0x0ff0740 _ZN6engine19LightCullingFactoryD2Ev
// 0x0ff0750 _ZN6engine19LightCullingFactoryD0Ev
USED LightCullingFactory::~LightCullingFactory() {}

// 0x0ff0190 _ZN6engine12WaterFactory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x0ff02c0 _ZN6engine12WaterFactory15destroySelectorEPNS_14ShaderSelectorE
// 0x0ff02f0 _ZN6engine12WaterFactory11createModelEPNS_13ShaderArchiveE
// 0x0ff0430 _ZN6engine12WaterFactory12destroyModelEPNS_12ShadingModelE
// 0x0ff0460 _ZN6engine12WaterFactoryD2Ev
// 0x0ff0470 _ZN6engine12WaterFactoryD0Ev
USED WaterFactory::~WaterFactory() {}

// 0x0fefea0 _ZN6engine12ModelFactory14createSelectorEPNS_12ShadingModelEPNS_11ShaderShapeE
// 0x0feffd0 _ZN6engine12ModelFactory15destroySelectorEPNS_14ShaderSelectorE
// 0x0ff0000 _ZN6engine12ModelFactory11createModelEPNS_13ShaderArchiveE
// 0x0ff0140 _ZN6engine12ModelFactory12destroyModelEPNS_12ShadingModelE
// 0x0ff0170 _ZN6engine12ModelFactoryD2Ev
// 0x0ff0180 _ZN6engine12ModelFactoryD0Ev
USED ModelFactory::~ModelFactory() {}

// One entry of the list of shader files.
void addShader(const ore::StringView& path, const char* name, ShaderFactory* factory);      // 0xfef480

// Every shader file of the game with the kind of factory it needs.
// 0x0fef0f0 _ZN6engine13addAllShadersEv
USED void addAllShaders() {
    const ore::StringView path1 = "shader/bezel_pbr.bfsha";
    addShader(path1, "bezel_pbr", new PerObjectFactory);
    const ore::StringView path2 = "shader/bezel_pbr_noncombiner.bfsha";
    addShader(path2, "bezel_pbr_noncombiner", new PerObjectFactory);
    const ore::StringView path3 = "shader/demo.bfsha";
    addShader(path3, "demo", new PlainFactory);
    const ore::StringView path4 = "shader/shadowmap_pbr.bfsha";
    addShader(path4, "shadowmap_pbr", new ShapeAnimFactory);
    const ore::StringView path5 = "shader/shadowmap_pbr_uber.bfsha";
    addShader(path5, "shadowmap_pbr_uber", new ShapeAnimFactory);
    const ore::StringView path6 = "shader/postprocess.bfsha";
    addShader(path6, "postprocess", new PlainFactory);
    const ore::StringView path7 = "shader/shape_anim_compute.bfsha";
    addShader(path7, "shape_anim_compute", new PlainFactory);
    const ore::StringView path8 = "shader/light_culling_compute.bfsha";
    addShader(path8, "light_culling_compute", new LightCullingFactory);
    const ore::StringView path9 = "shader/bezel_pbr_uber.bfsha";
    addShader(path9, "bezel_pbr_uber", new PerObjectFactory);
    const ore::StringView path10 = "shader/bezel_pbr_noncombiner_uber.bfsha";
    addShader(path10, "bezel_pbr_noncombiner_uber", new PerObjectFactory);
    const ore::StringView path11 = "shader/transition.bfsha";
    addShader(path11, "transition", new PlainFactory);
    const ore::StringView path12 = "shader/water.bfsha";
    addShader(path12, "water", new WaterFactory);
    const ore::StringView path13 = "shader/water_uber.bfsha";
    addShader(path13, "water_uber", new WaterFactory);
    const ore::StringView path14 = "shader/decal.bfsha";
    addShader(path14, "decal", new ModelFactory);
    const ore::StringView path15 = "shader/decal_uber.bfsha";
    addShader(path15, "decal_uber", new ModelFactory);
    const ore::StringView path16 = "shader/primitive.bfsha";
    addShader(path16, "primitive", new ModelFactory);
    const ore::StringView path17 = "shader/primitive_uber.bfsha";
    addShader(path17, "primitive_uber", new ModelFactory);
}

}  // namespace engine
