// build: lto GpuObject.cpp
// The functions of the blocks of shader constants. The ones without an update here do more than a copy.
#include "engine/UniformBlock.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x0fd7800 _ZN6engine13MaterialBlockD2Ev
// 0x0fd7880 _ZN6engine13MaterialBlockD0Ev
USED MaterialBlock::~MaterialBlock() {}
// 0x0fd7900 _ZNK6engine13MaterialBlock13isInitializedEv
bool MaterialBlock::isInitialized() const { return mInitialized; }
// 0x0fd7910 _ZN6engine13MaterialBlock8unknown3Ev
void MaterialBlock::unknown3() {}
// 0x0fd7920 _ZN6engine13MaterialBlock8unknown4Ev
void MaterialBlock::unknown4() {}
// 0x0fd7930 _ZN6engine13MaterialBlock6updateEi
void MaterialBlock::update(int frame) {
    Data* data = mBuffer->map<Data>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x0fd79a0 _ZNK6engine13MaterialBlock9getBufferEi
const nn::gfx::Buffer* MaterialBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x0fd79c0 _ZNK6engine13MaterialBlock7getSizeEv
ptrdiff_t MaterialBlock::getSize() const { return mBuffer->mSize; }
// 0x0fd79d0 _ZNK6engine13MaterialBlock7getNameEv
const std::string& MaterialBlock::getName() const { return mName; }

// 0x0fe5420 _ZN6engine17DynamicArrayBlockD2Ev
USED DynamicArrayBlock::~DynamicArrayBlock() {}
// 0x0fe54f0 _ZNK6engine17DynamicArrayBlock13isInitializedEv
bool DynamicArrayBlock::isInitialized() const { return mInitialized; }
// 0x0fe5500 _ZN6engine17DynamicArrayBlock8unknown3Ev
void DynamicArrayBlock::unknown3() {}
// 0x0fe5510 _ZN6engine17DynamicArrayBlock8unknown4Ev
void DynamicArrayBlock::unknown4() {}
// 0x0fe5520 _ZN6engine17DynamicArrayBlock6updateEi
void DynamicArrayBlock::update(int frame) {
    float* data = mBuffer->map<float>(frame);
    memcpy(data, mValues.get(), mCount * sizeof(float));
    mBuffer->unmap();
}
// 0x0fe55f0 _ZNK6engine17DynamicArrayBlock9getBufferEi
const nn::gfx::Buffer* DynamicArrayBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x0fe5610 _ZNK6engine17DynamicArrayBlock7getSizeEv
ptrdiff_t DynamicArrayBlock::getSize() const { return mBuffer->mSize; }
// 0x0fe5620 _ZNK6engine17DynamicArrayBlock7getNameEv
const std::string& DynamicArrayBlock::getName() const { return mName; }

// 0x0fe58c0 _ZN6engine18DynamicArrayBlock2D2Ev
// 0x0fe5960 _ZN6engine18DynamicArrayBlock2D0Ev
USED DynamicArrayBlock2::~DynamicArrayBlock2() {}
// 0x0fe5a00 _ZNK6engine18DynamicArrayBlock213isInitializedEv
bool DynamicArrayBlock2::isInitialized() const { return mInitialized; }
// 0x0fe5a10 _ZN6engine18DynamicArrayBlock28unknown3Ev
void DynamicArrayBlock2::unknown3() {}
// 0x0fe5a20 _ZN6engine18DynamicArrayBlock28unknown4Ev
void DynamicArrayBlock2::unknown4() {}
// 0x0fe5a30 _ZN6engine18DynamicArrayBlock26updateEi
void DynamicArrayBlock2::update(int frame) {
    float* data = mBuffer->map<float>(frame);
    memcpy(data, mValues.get(), mCount * sizeof(float));
    mBuffer->unmap();
}
// 0x0fe5b00 _ZNK6engine18DynamicArrayBlock29getBufferEi
const nn::gfx::Buffer* DynamicArrayBlock2::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x0fe5b20 _ZNK6engine18DynamicArrayBlock27getSizeEv
ptrdiff_t DynamicArrayBlock2::getSize() const { return mBuffer->mSize; }
// 0x0fe5b30 _ZNK6engine18DynamicArrayBlock27getNameEv
const std::string& DynamicArrayBlock2::getName() const { return mName; }

// 0x0ff2670 _ZN6engine14PerObjectBlockD2Ev
// 0x0ff26f0 _ZN6engine14PerObjectBlockD0Ev
USED PerObjectBlock::~PerObjectBlock() {}
// 0x0ff2770 _ZNK6engine14PerObjectBlock13isInitializedEv
bool PerObjectBlock::isInitialized() const { return mInitialized; }
// 0x0ff2780 _ZN6engine14PerObjectBlock8unknown3Ev
void PerObjectBlock::unknown3() {}
// 0x0ff2790 _ZN6engine14PerObjectBlock8unknown4Ev
void PerObjectBlock::unknown4() {}
// 0x0ff27a0 _ZN6engine14PerObjectBlock6updateEi
void PerObjectBlock::update(int frame) {
    Data* data = mBuffer->map<Data>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x0ff2880 _ZNK6engine14PerObjectBlock9getBufferEi
const nn::gfx::Buffer* PerObjectBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x0ff28a0 _ZNK6engine14PerObjectBlock7getSizeEv
ptrdiff_t PerObjectBlock::getSize() const { return mBuffer->mSize; }
// 0x0ff28b0 _ZNK6engine14PerObjectBlock7getNameEv
const std::string& PerObjectBlock::getName() const { return mName; }

// 0x0ff41f0 _ZN6engine18DynamicOptionBlockD2Ev
// 0x0ff4270 _ZN6engine18DynamicOptionBlockD0Ev
USED DynamicOptionBlock::~DynamicOptionBlock() {}
// 0x0ff42f0 _ZNK6engine18DynamicOptionBlock13isInitializedEv
bool DynamicOptionBlock::isInitialized() const { return mInitialized; }
// 0x0ff4300 _ZN6engine18DynamicOptionBlock8unknown3Ev
void DynamicOptionBlock::unknown3() {}
// 0x0ff4310 _ZN6engine18DynamicOptionBlock8unknown4Ev
void DynamicOptionBlock::unknown4() {}
// 0x0ff4320 _ZN6engine18DynamicOptionBlock6updateEi
void DynamicOptionBlock::update(int frame) {
    Data* data = mBuffer->map<Data>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x0ff4400 _ZNK6engine18DynamicOptionBlock9getBufferEi
const nn::gfx::Buffer* DynamicOptionBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x0ff4420 _ZNK6engine18DynamicOptionBlock7getSizeEv
ptrdiff_t DynamicOptionBlock::getSize() const { return mBuffer->mSize; }
// 0x0ff4430 _ZNK6engine18DynamicOptionBlock7getNameEv
const std::string& DynamicOptionBlock::getName() const { return mName; }

// 0x0ff4e10 _ZN6engine30LightCullingDynamicOptionBlockD2Ev
USED LightCullingDynamicOptionBlock::~LightCullingDynamicOptionBlock() {}
// 0x0ff4ec0 _ZNK6engine30LightCullingDynamicOptionBlock13isInitializedEv
bool LightCullingDynamicOptionBlock::isInitialized() const { return mInitialized; }
// 0x0ff4ed0 _ZN6engine30LightCullingDynamicOptionBlock8unknown3Ev
void LightCullingDynamicOptionBlock::unknown3() {}
// 0x0ff4ee0 _ZN6engine30LightCullingDynamicOptionBlock8unknown4Ev
void LightCullingDynamicOptionBlock::unknown4() {}
// 0x0ff4ef0 _ZN6engine30LightCullingDynamicOptionBlock6updateEi
void LightCullingDynamicOptionBlock::update(int frame) {
    Data* data = mBuffer->map<Data>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x0ff4fc0 _ZNK6engine30LightCullingDynamicOptionBlock9getBufferEi
const nn::gfx::Buffer* LightCullingDynamicOptionBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x0ff4fe0 _ZNK6engine30LightCullingDynamicOptionBlock7getSizeEv
ptrdiff_t LightCullingDynamicOptionBlock::getSize() const { return mBuffer->mSize; }
// 0x0ff4ff0 _ZNK6engine30LightCullingDynamicOptionBlock7getNameEv
const std::string& LightCullingDynamicOptionBlock::getName() const { return mName; }

// 0x0ffa890 _ZN6engine11GlobalBlockD2Ev
USED GlobalBlock::~GlobalBlock() {}
// 0x0ffa940 _ZNK6engine11GlobalBlock13isInitializedEv
bool GlobalBlock::isInitialized() const { return mInitialized; }
// 0x0ffa950 _ZN6engine11GlobalBlock8unknown3Ev
void GlobalBlock::unknown3() {
    if (mInitialized) mInitialized = false;
}
// 0x0ffa960 _ZN6engine11GlobalBlock8unknown4Ev
void GlobalBlock::unknown4() {}
// 0x0ffa970 _ZN6engine11GlobalBlock6updateEi
void GlobalBlock::update(int frame) {
    Data* data = mBuffer->map<Data>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x0ffaa40 _ZNK6engine11GlobalBlock9getBufferEi
const nn::gfx::Buffer* GlobalBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x0ffaa60 _ZNK6engine11GlobalBlock7getSizeEv
ptrdiff_t GlobalBlock::getSize() const { return mBuffer->mSize; }
// 0x0ffaa70 _ZNK6engine11GlobalBlock7getNameEv
const std::string& GlobalBlock::getName() const { return mName; }

// 0x1006100 _ZN6engine14LightListBlockD2Ev
USED LightListBlock::~LightListBlock() {}
// 0x10061c0 _ZNK6engine14LightListBlock13isInitializedEv
bool LightListBlock::isInitialized() const { return mInitialized; }
// 0x10061d0 _ZN6engine14LightListBlock8unknown3Ev
void LightListBlock::unknown3() {}
// 0x10061e0 _ZN6engine14LightListBlock8unknown4Ev
void LightListBlock::unknown4() {}
// 0x10061f0 _ZN6engine14LightListBlock6updateEi
void LightListBlock::update(int frame) {
    Light* data = mBuffer->map<Light>(0);
    memcpy(data, mLights.get(), mCount * sizeof(Light));
    mBuffer->unmap();
}
// 0x10062b0 _ZNK6engine14LightListBlock9getBufferEi
const nn::gfx::Buffer* LightListBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x10062d0 _ZNK6engine14LightListBlock7getSizeEv
ptrdiff_t LightListBlock::getSize() const { return mBuffer->mSize; }
// 0x10062e0 _ZNK6engine14LightListBlock7getNameEv
const std::string& LightListBlock::getName() const { return mName; }

// 0x102e920 _ZN6engine19ShapeAnimParamBlockD2Ev
USED ShapeAnimParamBlock::~ShapeAnimParamBlock() {}
// 0x102e9d0 _ZNK6engine19ShapeAnimParamBlock13isInitializedEv
bool ShapeAnimParamBlock::isInitialized() const { return mInitialized; }
// 0x102e9e0 _ZN6engine19ShapeAnimParamBlock8unknown3Ev
void ShapeAnimParamBlock::unknown3() {}
// 0x102e9f0 _ZN6engine19ShapeAnimParamBlock8unknown4Ev
void ShapeAnimParamBlock::unknown4() {}
// 0x102ea00 _ZN6engine19ShapeAnimParamBlock6updateEi
void ShapeAnimParamBlock::update(int frame) {
    Data* data = mBuffer->map<Data>(frame);
    data->mUnknown0 = mData.mUnknown0;
    data->mUnknown4 = mData.mUnknown4;
    data->mUnknown8 = mData.mUnknown8;
    mBuffer->unmap();
}
// 0x102ea80 _ZNK6engine19ShapeAnimParamBlock9getBufferEi
const nn::gfx::Buffer* ShapeAnimParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x102eaa0 _ZNK6engine19ShapeAnimParamBlock7getSizeEv
ptrdiff_t ShapeAnimParamBlock::getSize() const { return mBuffer->mSize; }
// 0x102eab0 _ZNK6engine19ShapeAnimParamBlock7getNameEv
const std::string& ShapeAnimParamBlock::getName() const { return mName; }

// 0x10318b0 _ZN6engine10ShapeBlockD2Ev
// 0x1031930 _ZN6engine10ShapeBlockD0Ev
USED ShapeBlock::~ShapeBlock() {}
// 0x10319b0 _ZNK6engine10ShapeBlock13isInitializedEv
bool ShapeBlock::isInitialized() const { return mInitialized; }
// 0x10319c0 _ZN6engine10ShapeBlock8unknown3Ev
void ShapeBlock::unknown3() {}
// 0x10319d0 _ZN6engine10ShapeBlock8unknown4Ev
void ShapeBlock::unknown4() {}
// 0x10319e0 _ZN6engine10ShapeBlock6updateEi
void ShapeBlock::update(int frame) {
    Data* data = mBuffer->map<Data>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x1031a50 _ZNK6engine10ShapeBlock9getBufferEi
const nn::gfx::Buffer* ShapeBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1031a70 _ZNK6engine10ShapeBlock7getSizeEv
ptrdiff_t ShapeBlock::getSize() const { return mBuffer->mSize; }
// 0x1031a80 _ZNK6engine10ShapeBlock7getNameEv
const std::string& ShapeBlock::getName() const { return mName; }

// 0x1040360 _ZN6engine10EmptyBlockD2Ev
USED EmptyBlock::~EmptyBlock() {}
// 0x1040410 _ZNK6engine10EmptyBlock13isInitializedEv
bool EmptyBlock::isInitialized() const { return mInitialized; }
// 0x1040420 _ZN6engine10EmptyBlock8unknown3Ev
void EmptyBlock::unknown3() {}
// 0x1040430 _ZN6engine10EmptyBlock8unknown4Ev
void EmptyBlock::unknown4() {}
// 0x1040440 _ZN6engine10EmptyBlock6updateEi
void EmptyBlock::update(int) {}
// 0x1040450 _ZNK6engine10EmptyBlock9getBufferEi
const nn::gfx::Buffer* EmptyBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1040470 _ZNK6engine10EmptyBlock7getSizeEv
ptrdiff_t EmptyBlock::getSize() const { return mBuffer->mSize; }
// 0x1040480 _ZNK6engine10EmptyBlock7getNameEv
const std::string& EmptyBlock::getName() const { return mName; }

// 0x10405d0 _ZN6engine9ViewBlockD2Ev
USED ViewBlock::~ViewBlock() {}
// 0x1040680 _ZNK6engine9ViewBlock13isInitializedEv
bool ViewBlock::isInitialized() const { return mInitialized; }
// 0x1040690 _ZN6engine9ViewBlock8unknown3Ev
void ViewBlock::unknown3() {}
// 0x10406a0 _ZN6engine9ViewBlock8unknown4Ev
void ViewBlock::unknown4() {}
// 0x1040e30 _ZNK6engine9ViewBlock9getBufferEi
const nn::gfx::Buffer* ViewBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1040e50 _ZNK6engine9ViewBlock7getSizeEv
ptrdiff_t ViewBlock::getSize() const { return mBuffer->mSize; }
// 0x1040e60 _ZNK6engine9ViewBlock7getNameEv
const std::string& ViewBlock::getName() const { return mName; }

// 0x1042060 _ZN6engine23WaterDynamicOptionBlockD2Ev
// 0x10420e0 _ZN6engine23WaterDynamicOptionBlockD0Ev
USED WaterDynamicOptionBlock::~WaterDynamicOptionBlock() {}
// 0x1042160 _ZNK6engine23WaterDynamicOptionBlock13isInitializedEv
bool WaterDynamicOptionBlock::isInitialized() const { return mInitialized; }
// 0x1042170 _ZN6engine23WaterDynamicOptionBlock8unknown3Ev
void WaterDynamicOptionBlock::unknown3() {}
// 0x1042180 _ZN6engine23WaterDynamicOptionBlock8unknown4Ev
void WaterDynamicOptionBlock::unknown4() {}
// 0x1042190 _ZN6engine23WaterDynamicOptionBlock6updateEi
void WaterDynamicOptionBlock::update(int frame) {
    Data* data = mBuffer->map<Data>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x1042260 _ZNK6engine23WaterDynamicOptionBlock9getBufferEi
const nn::gfx::Buffer* WaterDynamicOptionBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1042280 _ZNK6engine23WaterDynamicOptionBlock7getSizeEv
ptrdiff_t WaterDynamicOptionBlock::getSize() const { return mBuffer->mSize; }
// 0x1042290 _ZNK6engine23WaterDynamicOptionBlock7getNameEv
const std::string& WaterDynamicOptionBlock::getName() const { return mName; }

// 0x105da50 _ZN6engine19PFXSrcTexParamBlockD2Ev
USED PFXSrcTexParamBlock::~PFXSrcTexParamBlock() {}
// 0x1060ff0 _ZNK6engine19PFXSrcTexParamBlock13isInitializedEv
bool PFXSrcTexParamBlock::isInitialized() const { return mInitialized; }
// 0x1061000 _ZN6engine19PFXSrcTexParamBlock8unknown3Ev
void PFXSrcTexParamBlock::unknown3() {}
// 0x1061010 _ZN6engine19PFXSrcTexParamBlock8unknown4Ev
void PFXSrcTexParamBlock::unknown4() {}
// 0x1061020 _ZN6engine19PFXSrcTexParamBlock6updateEi
void PFXSrcTexParamBlock::update(int frame) {
    void* data = mBuffer->map<void>(frame);
    static_cast<Data*>(data)->mTexelWidth = mData.mTexelWidth;
    static_cast<Data*>(data)->mTexelHeight = mData.mTexelHeight;
    mBuffer->unmap();
}
// 0x10610e0 _ZNK6engine19PFXSrcTexParamBlock9getBufferEi
const nn::gfx::Buffer* PFXSrcTexParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1061100 _ZNK6engine19PFXSrcTexParamBlock7getSizeEv
ptrdiff_t PFXSrcTexParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1061110 _ZNK6engine19PFXSrcTexParamBlock7getNameEv
const std::string& PFXSrcTexParamBlock::getName() const { return mName; }

// 0x105d9d0 _ZN6engine23PFXBrightpassParamBlockD2Ev
USED PFXBrightpassParamBlock::~PFXBrightpassParamBlock() {}
// 0x10612c0 _ZNK6engine23PFXBrightpassParamBlock13isInitializedEv
bool PFXBrightpassParamBlock::isInitialized() const { return mInitialized; }
// 0x10612d0 _ZN6engine23PFXBrightpassParamBlock8unknown3Ev
void PFXBrightpassParamBlock::unknown3() {}
// 0x10612e0 _ZN6engine23PFXBrightpassParamBlock8unknown4Ev
void PFXBrightpassParamBlock::unknown4() {}
// 0x10612f0 _ZN6engine23PFXBrightpassParamBlock6updateEi
void PFXBrightpassParamBlock::update(int frame) {
    void* data = mBuffer->map<void>(frame);
    *static_cast<Out*>(data) = Out{mData.mUnknown0, mData.mUnknown8, 0};
    mBuffer->unmap();
}
// 0x10613b0 _ZNK6engine23PFXBrightpassParamBlock9getBufferEi
const nn::gfx::Buffer* PFXBrightpassParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x10613d0 _ZNK6engine23PFXBrightpassParamBlock7getSizeEv
ptrdiff_t PFXBrightpassParamBlock::getSize() const { return mBuffer->mSize; }
// 0x10613e0 _ZNK6engine23PFXBrightpassParamBlock7getNameEv
const std::string& PFXBrightpassParamBlock::getName() const { return mName; }

// 0x105db60 _ZN6engine17PFXBlurParamBlockD2Ev
USED PFXBlurParamBlock::~PFXBlurParamBlock() {}
// 0x1061560 _ZNK6engine17PFXBlurParamBlock13isInitializedEv
bool PFXBlurParamBlock::isInitialized() const { return mInitialized; }
// 0x1061570 _ZN6engine17PFXBlurParamBlock8unknown3Ev
void PFXBlurParamBlock::unknown3() {}
// 0x1061580 _ZN6engine17PFXBlurParamBlock8unknown4Ev
void PFXBlurParamBlock::unknown4() {}
// 0x1061590 _ZN6engine17PFXBlurParamBlock6updateEi
void PFXBlurParamBlock::update(int frame) {
    new (mBuffer->map<void>(frame)) Data(mValues);
    mBuffer->unmap();
}
// 0x10616e0 _ZNK6engine17PFXBlurParamBlock9getBufferEi
const nn::gfx::Buffer* PFXBlurParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1061700 _ZNK6engine17PFXBlurParamBlock7getSizeEv
ptrdiff_t PFXBlurParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1061710 _ZNK6engine17PFXBlurParamBlock7getNameEv
const std::string& PFXBlurParamBlock::getName() const { return mName; }

// 0x105fd70 _ZN6engine27PFXCompositeScaleParamBlockD2Ev
USED PFXCompositeScaleParamBlock::~PFXCompositeScaleParamBlock() {}
// 0x1061b30 _ZNK6engine27PFXCompositeScaleParamBlock13isInitializedEv
bool PFXCompositeScaleParamBlock::isInitialized() const { return mInitialized; }
// 0x1061b40 _ZN6engine27PFXCompositeScaleParamBlock8unknown3Ev
void PFXCompositeScaleParamBlock::unknown3() {}
// 0x1061b50 _ZN6engine27PFXCompositeScaleParamBlock8unknown4Ev
void PFXCompositeScaleParamBlock::unknown4() {}
// 0x1061b60 _ZN6engine27PFXCompositeScaleParamBlock6updateEi
void PFXCompositeScaleParamBlock::update(int frame) {
    new (mBuffer->map<void>(frame)) Float4(mData);
    mBuffer->unmap();
}
// 0x1061c30 _ZNK6engine27PFXCompositeScaleParamBlock9getBufferEi
const nn::gfx::Buffer* PFXCompositeScaleParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1061c50 _ZNK6engine27PFXCompositeScaleParamBlock7getSizeEv
ptrdiff_t PFXCompositeScaleParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1061c60 _ZNK6engine27PFXCompositeScaleParamBlock7getNameEv
const std::string& PFXCompositeScaleParamBlock::getName() const { return mName; }

// 0x1066830 _ZN6engine25PFXAutoExposureParamBlockD2Ev
USED PFXAutoExposureParamBlock::~PFXAutoExposureParamBlock() {}
// 0x10668e0 _ZNK6engine25PFXAutoExposureParamBlock13isInitializedEv
bool PFXAutoExposureParamBlock::isInitialized() const { return mInitialized; }
// 0x10668f0 _ZN6engine25PFXAutoExposureParamBlock8unknown3Ev
void PFXAutoExposureParamBlock::unknown3() {}
// 0x1066900 _ZN6engine25PFXAutoExposureParamBlock8unknown4Ev
void PFXAutoExposureParamBlock::unknown4() {}
// 0x1066910 _ZN6engine25PFXAutoExposureParamBlock6updateEi
void PFXAutoExposureParamBlock::update(int frame) {
    mData.mUnknown0 = 1.0f / (mFrames * (1.0f / 60.0f));
    Data* data = mBuffer->map<Data>(frame);
    data->mUnknown0 = mData.mUnknown0;
    data->mUnknown4 = mData.mUnknown4;
    data->mUnknown8 = mData.mUnknown8;
    data->mUnknownC = mData.mUnknownC;
    mBuffer->unmap();
}
// 0x10669b0 _ZNK6engine25PFXAutoExposureParamBlock9getBufferEi
const nn::gfx::Buffer* PFXAutoExposureParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x10669d0 _ZNK6engine25PFXAutoExposureParamBlock7getSizeEv
ptrdiff_t PFXAutoExposureParamBlock::getSize() const { return mBuffer->mSize; }
// 0x10669e0 _ZNK6engine25PFXAutoExposureParamBlock7getNameEv
const std::string& PFXAutoExposureParamBlock::getName() const { return mName; }

// 0x1066bd0 _ZN6engine20PFXTonemapParamBlockD2Ev
USED PFXTonemapParamBlock::~PFXTonemapParamBlock() {}
// 0x1066c80 _ZNK6engine20PFXTonemapParamBlock13isInitializedEv
bool PFXTonemapParamBlock::isInitialized() const { return mInitialized; }
// 0x1066c90 _ZN6engine20PFXTonemapParamBlock8unknown3Ev
void PFXTonemapParamBlock::unknown3() {}
// 0x1066ca0 _ZN6engine20PFXTonemapParamBlock8unknown4Ev
void PFXTonemapParamBlock::unknown4() {}
// 0x1066cb0 _ZN6engine20PFXTonemapParamBlock6updateEi
void PFXTonemapParamBlock::update(int frame) {
    mData.mUnknown0 = exp2f(mExposure);
    void* data = mBuffer->map<void>(frame);
    static_cast<Data*>(data)->mUnknown0 = mData.mUnknown0;
    static_cast<Data*>(data)->mUnknown4 = mData.mUnknown4;
    mBuffer->unmap();
}
// 0x1066d80 _ZNK6engine20PFXTonemapParamBlock9getBufferEi
const nn::gfx::Buffer* PFXTonemapParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1066da0 _ZNK6engine20PFXTonemapParamBlock7getSizeEv
ptrdiff_t PFXTonemapParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1066db0 _ZNK6engine20PFXTonemapParamBlock7getNameEv
const std::string& PFXTonemapParamBlock::getName() const { return mName; }

// 0x10673e0 _ZN6engine16PFXDoFParamBlockD2Ev
USED PFXDoFParamBlock::~PFXDoFParamBlock() {}
// 0x1070ce0 _ZNK6engine16PFXDoFParamBlock13isInitializedEv
bool PFXDoFParamBlock::isInitialized() const { return mInitialized; }
// 0x1070cf0 _ZN6engine16PFXDoFParamBlock8unknown3Ev
void PFXDoFParamBlock::unknown3() {}
// 0x1070d00 _ZN6engine16PFXDoFParamBlock8unknown4Ev
void PFXDoFParamBlock::unknown4() {}
// 0x1070d10 _ZN6engine16PFXDoFParamBlock6updateEi
void PFXDoFParamBlock::update(int frame) {
    calculate(mCamera->mNear, mCamera->mFar);
    Data* data = mBuffer->map<Data>(frame);
    data->mDepth = mData.mDepth;
    data->mNear = mData.mNear;
    data->mFar = mData.mFar;
    data->mUnknown30 = mData.mUnknown30;
    mBuffer->unmap();
}
// 0x1070e20 _ZNK6engine16PFXDoFParamBlock9getBufferEi
const nn::gfx::Buffer* PFXDoFParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1070e40 _ZNK6engine16PFXDoFParamBlock7getSizeEv
ptrdiff_t PFXDoFParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1070e50 _ZNK6engine16PFXDoFParamBlock7getNameEv
const std::string& PFXDoFParamBlock::getName() const { return mName; }

// 0x106f680 _ZN6engine22PFXTiltShiftParamBlockD2Ev
USED PFXTiltShiftParamBlock::~PFXTiltShiftParamBlock() {}
// 0x10710a0 _ZNK6engine22PFXTiltShiftParamBlock13isInitializedEv
bool PFXTiltShiftParamBlock::isInitialized() const { return mInitialized; }
// 0x10710b0 _ZN6engine22PFXTiltShiftParamBlock8unknown3Ev
void PFXTiltShiftParamBlock::unknown3() {}
// 0x10710c0 _ZN6engine22PFXTiltShiftParamBlock8unknown4Ev
void PFXTiltShiftParamBlock::unknown4() {}
// 0x10710d0 _ZN6engine22PFXTiltShiftParamBlock6updateEi
void PFXTiltShiftParamBlock::update(int frame) {
    calculate();
    Out* data = mBuffer->remap<Out>(frame);
    for (int i = 0; i < 4; i++) data->mPlane[i] = mPlane[i];
    Row row{mUnknown20.a, mUnknown20.z, mUnknown20.w};
    data->mUnknown10 = row.a;
    data->mUnknown18 = row.z;
    data->mUnknown1c = row.w;
    Vector2 depth = mDepth;
    data->mDepth[0] = depth[0];
    data->mDepth[1] = depth[1];
    data->mUnknown28 = data->mUnknown2c = 0.0f;
    for (int i = 0; i < 4; i++) data->mAmounts[i] = mAmounts[i];
    mBuffer->unmap();
}
// 0x10712b0 _ZNK6engine22PFXTiltShiftParamBlock9getBufferEi
const nn::gfx::Buffer* PFXTiltShiftParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x10712d0 _ZNK6engine22PFXTiltShiftParamBlock7getSizeEv
ptrdiff_t PFXTiltShiftParamBlock::getSize() const { return mBuffer->mSize; }
// 0x10712e0 _ZNK6engine22PFXTiltShiftParamBlock7getNameEv
const std::string& PFXTiltShiftParamBlock::getName() const { return mName; }

// 0x1071630 _ZN6engine20PFXBlurDirParamBlockD2Ev
USED PFXBlurDirParamBlock::~PFXBlurDirParamBlock() {}
// 0x10716e0 _ZNK6engine20PFXBlurDirParamBlock13isInitializedEv
bool PFXBlurDirParamBlock::isInitialized() const { return mInitialized; }
// 0x10716f0 _ZN6engine20PFXBlurDirParamBlock8unknown3Ev
void PFXBlurDirParamBlock::unknown3() {}
// 0x1071700 _ZN6engine20PFXBlurDirParamBlock8unknown4Ev
void PFXBlurDirParamBlock::unknown4() {}
// 0x1071710 _ZN6engine20PFXBlurDirParamBlock6updateEi
void PFXBlurDirParamBlock::update(int frame) {
    Vector2* data = mBuffer->map<Vector2>(frame);
    *data = mDirection * mScale;
    mBuffer->unmap();
}
// 0x10717d0 _ZNK6engine20PFXBlurDirParamBlock9getBufferEi
const nn::gfx::Buffer* PFXBlurDirParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x10717f0 _ZNK6engine20PFXBlurDirParamBlock7getSizeEv
ptrdiff_t PFXBlurDirParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1071800 _ZNK6engine20PFXBlurDirParamBlock7getNameEv
const std::string& PFXBlurDirParamBlock::getName() const { return mName; }

// 0x1071ee0 _ZN6engine14FadeParamBlockD2Ev
USED FadeParamBlock::~FadeParamBlock() {}
// 0x1071f90 _ZNK6engine14FadeParamBlock13isInitializedEv
bool FadeParamBlock::isInitialized() const { return mInitialized; }
// 0x1071fa0 _ZN6engine14FadeParamBlock8unknown3Ev
void FadeParamBlock::unknown3() {}
// 0x1071fb0 _ZN6engine14FadeParamBlock8unknown4Ev
void FadeParamBlock::unknown4() {}
// 0x1071fc0 _ZN6engine14FadeParamBlock6updateEi
void FadeParamBlock::update(int frame) {
    Float4* data = mBuffer->map<Float4>(frame);
    *data = Float4(mColor);
    mBuffer->unmap();
}
// 0x1072030 _ZNK6engine14FadeParamBlock9getBufferEi
const nn::gfx::Buffer* FadeParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1072050 _ZNK6engine14FadeParamBlock7getSizeEv
ptrdiff_t FadeParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1072060 _ZNK6engine14FadeParamBlock7getNameEv
const std::string& FadeParamBlock::getName() const { return mName; }

// 0x1073370 _ZN6engine18FastSSAOParamBlockD2Ev
USED FastSSAOParamBlock::~FastSSAOParamBlock() {}
// 0x10739d0 _ZNK6engine18FastSSAOParamBlock13isInitializedEv
bool FastSSAOParamBlock::isInitialized() const { return mInitialized; }
// 0x10739e0 _ZN6engine18FastSSAOParamBlock8unknown3Ev
void FastSSAOParamBlock::unknown3() {}
// 0x10739f0 _ZN6engine18FastSSAOParamBlock8unknown4Ev
void FastSSAOParamBlock::unknown4() {}
// 0x1073a00 _ZN6engine18FastSSAOParamBlock6updateEi
void FastSSAOParamBlock::update(int frame) {
    mData.calculateOffsets();
    Out* data = mBuffer->map<Out>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x1073ba0 _ZN6engine9GpuBuffer3mapINS_18FastSSAOParamBlock3OutEEEPT_i
// 0x1073a90 _ZNK6engine18FastSSAOParamBlock9getBufferEi
const nn::gfx::Buffer* FastSSAOParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1073ab0 _ZNK6engine18FastSSAOParamBlock7getSizeEv
ptrdiff_t FastSSAOParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1073e70 _ZN6engine18FastSSAOParamBlock4Data5resetEjj
USED void FastSSAOParamBlock::Data::reset(uint32_t width, uint32_t height) {
    mSize = Vector4{0.0f, 0.0f, float(width), float(height)};
    mUnknown20 = 0.1f;
    mUnknown10 = Vector2{float(width), float(height)};
    mUnknown28 = 50.0f;
    mUnknown30 = Vector4{0.0f, 0.0f, 0.0f, 0.5f};
    mUnknown24 = 30.0f;
    mUnknown18.x = 0.2f;
    mUnknown18.y = 0.8f;
    mRadius = 6.0f;
    calculateOffsets();
}
// The eight neighbours, on a circle.
// 0x1073ad0 _ZN6engine18FastSSAOParamBlock4Data16calculateOffsetsEv
USED void FastSSAOParamBlock::Data::calculateOffsets() {
    float x = mRadius / mSize[2], y = mRadius / mSize[3];
    for (int i = 0; i < 8; i++) {
        float angle = i * float(M_PI / 4);
        mOffsets[i] = Vector2{sinf(angle) * x, cosf(angle) * y};
    }
}
// 0x1073c10 _ZN6engine18FastSSAOParamBlock3OutaSERKNS0_4DataE
FastSSAOParamBlock::Out& FastSSAOParamBlock::Out::operator=(const Data& data) {
    mSize[0] = data.mSize[0];
    mSize[1] = data.mSize[1];
    mSize[2] = data.mSize[2];
    mSize[3] = data.mSize[3];
    Vector4 size = data.mSize;
    float x = 1.0f / size[2], y = 1.0f / size[3];
    mPixel[0] = size[0];
    mPixel[1] = size[1];
    mPixel[2] = x;
    mPixel[3] = y;
    Vector2 v = data.mUnknown10;
    float a = 1.0f / v[0], b = 1.0f / v[1], c = 0.5f / v[0], d = 0.5f / v[1];
    mScale[0] = a;
    mScale[1] = b;
    mScale[2] = c;
    mScale[3] = d;
    Pair pair = data.mUnknown18;
    float e = data.mUnknown20;
    mUnknown30 = pair;
    mUnknown38 = e;
    mUnknown3c = 0;
    float f = data.mUnknown24, g = data.mUnknown28;
    mUnknown40 = f;
    mUnknown44 = g;
    mUnknown48 = mUnknown4c = 0;
    Vector4 u = data.mUnknown30;
    mUnknown50[0] = u[0];
    mUnknown50[1] = u[1];
    mUnknown50[2] = u[2];
    mUnknown50[3] = 0.0f;
    for (int i = 0; i < 8; i++) {
        Vector2 offset = data.mOffsets[i];
        mOffsets[i].x = offset[0];
        mOffsets[i].y = offset[1];
    }
    return *this;
}
// 0x1073ac0 _ZNK6engine18FastSSAOParamBlock7getNameEv
const std::string& FastSSAOParamBlock::getName() const { return mName; }

// 0x10743e0 _ZN6engine15PFXAAParamBlockD2Ev
USED PFXAAParamBlock::~PFXAAParamBlock() {}
// 0x10747f0 _ZNK6engine15PFXAAParamBlock13isInitializedEv
bool PFXAAParamBlock::isInitialized() const { return mInitialized; }
// 0x1074800 _ZN6engine15PFXAAParamBlock8unknown3Ev
void PFXAAParamBlock::unknown3() {}
// 0x1074810 _ZN6engine15PFXAAParamBlock8unknown4Ev
void PFXAAParamBlock::unknown4() {}
// 0x1074820 _ZN6engine15PFXAAParamBlock6updateEi
void PFXAAParamBlock::update(int frame) {
    Out* data = mBuffer->map<Out>(frame);
    *data = mData;
    mBuffer->unmap();
}
// 0x1074890 _ZNK6engine15PFXAAParamBlock9getBufferEi
const nn::gfx::Buffer* PFXAAParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x10748b0 _ZNK6engine15PFXAAParamBlock7getSizeEv
ptrdiff_t PFXAAParamBlock::getSize() const { return mBuffer->mSize; }
// 0x10748c0 _ZNK6engine15PFXAAParamBlock7getNameEv
const std::string& PFXAAParamBlock::getName() const { return mName; }

// 0x1077950 _ZN6engine17PFXSSAOParamBlockD2Ev
USED PFXSSAOParamBlock::~PFXSSAOParamBlock() {}
// 0x1077a00 _ZNK6engine17PFXSSAOParamBlock13isInitializedEv
bool PFXSSAOParamBlock::isInitialized() const { return mInitialized; }
// 0x1077a10 _ZN6engine17PFXSSAOParamBlock8unknown3Ev
void PFXSSAOParamBlock::unknown3() {}
// 0x1077a20 _ZN6engine17PFXSSAOParamBlock8unknown4Ev
void PFXSSAOParamBlock::unknown4() {}
// 0x1077ee0 _ZNK6engine17PFXSSAOParamBlock9getBufferEi
const nn::gfx::Buffer* PFXSSAOParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x1077f00 _ZNK6engine17PFXSSAOParamBlock7getSizeEv
ptrdiff_t PFXSSAOParamBlock::getSize() const { return mBuffer->mSize; }
// 0x1077f10 _ZNK6engine17PFXSSAOParamBlock7getNameEv
const std::string& PFXSSAOParamBlock::getName() const { return mName; }

// 0x1078fe0 _ZN6engine17PFXQuadParamBlockD2Ev
USED PFXQuadParamBlock::~PFXQuadParamBlock() {}
// 0x107a490 _ZNK6engine17PFXQuadParamBlock13isInitializedEv
bool PFXQuadParamBlock::isInitialized() const { return mInitialized; }
// 0x107a4a0 _ZN6engine17PFXQuadParamBlock8unknown3Ev
void PFXQuadParamBlock::unknown3() {}
// 0x107a4b0 _ZN6engine17PFXQuadParamBlock8unknown4Ev
void PFXQuadParamBlock::unknown4() {}
// 0x107a4c0 _ZN6engine17PFXQuadParamBlock6updateEi
void PFXQuadParamBlock::update(int frame) {
    new (mBuffer->map<void>(frame)) Float4(mData);
    mBuffer->unmap();
}
// 0x107a590 _ZNK6engine17PFXQuadParamBlock9getBufferEi
const nn::gfx::Buffer* PFXQuadParamBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x107a5b0 _ZNK6engine17PFXQuadParamBlock7getSizeEv
ptrdiff_t PFXQuadParamBlock::getSize() const { return mBuffer->mSize; }
// 0x107a5c0 _ZNK6engine17PFXQuadParamBlock7getNameEv
const std::string& PFXQuadParamBlock::getName() const { return mName; }

// Shared by the updates of blocks that are not changed every frame, so not inlined there.
// 0x0fd79e0 _ZN6engine9GpuBuffer3mapINS_13MaterialBlock4DataEEEPT_i
// 0x102eac0 _ZN6engine9GpuBuffer3mapINS_19ShapeAnimParamBlock4DataEEEPT_i
// 0x1031a90 _ZN6engine9GpuBuffer3mapINS_10ShapeBlock4DataEEEPT_i
// 0x1072070 _ZN6engine9GpuBuffer3mapINS_6Float4EEEPT_i
// 0x10748d0 _ZN6engine9GpuBuffer3mapINS_15PFXAAParamBlock3OutEEEPT_i
// 0x10669f0 _ZN6engine9GpuBuffer3mapINS_25PFXAutoExposureParamBlock4DataEEEPT_i
// 0x1070e60 _ZN6engine9GpuBuffer3mapINS_16PFXDoFParamBlock4DataEEEPT_i

}  // namespace engine
