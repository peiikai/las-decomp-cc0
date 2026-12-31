// build: lto GpuObject.cpp
// The lights of a scene, and the signals they send.
#include "engine/LightSet.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x0fface0 _ZN6engine13LightSetBlock4DataC2Ev
USED LightSetBlock::Data::Data() {}

inline void Light::reset() {
    mIndex = -1;
    mData.mKind = 0;
    mData.mUsed = 0;
    mUnknown98 = 1.0f;
    mData.mUnknown08 = 1.0f;
    for (int i = 0; i < 6; i++) mData.mUnknown10[i] = 1.0f;
    mData.mUnknown10[6] = 1.0f;
    mData.mUnknown10[7] = 16.0f;
    for (float& x : mData.mUnknown30) x = 0.0f;
    mData.mUnknown44 = -1.0f;
    mData.mUnknown48 = 0.0f;
    mData.mUnknown4c = 1.0f;
    for (float& x : mData.mUnknown50) x = 0.0f;
    mData.mUnknown64 = -1.0f;
    mData.mUnknown68 = 0.0f;
    mData.mUnknown6c = 1.0f;
    mData.mUnknown70 = 1.0f;
    mData.mUnknown74 = 0.0f;
    mData.mUnknown78 = 0.0f;
    mData.mUnknown7c = 1.0f;
    mData.mRange = 100.0f;
    mData.mCosInner = 0.951056540f;
    mData.mCosOuter = 0.866025388f;
    mData.mUnknown8c = 8.0f;
}

// 0x0fe4e90 _ZN6engine13LightSetBlock4Data5resetEv
USED void LightSetBlock::Data::reset() noexcept {
    for (Light& light : mLights) light.reset();
    mCount = 0;
}

// The signal, once per type of argument (32 times in the game).
// 0x0ffae90 _ZN6engine6SignalIFvPNS_5LightEEEC2Ev
// 0x0ffaf20 _ZN6engine6SignalIFvPNS_5LightEEED2Ev
// 0x0ffb020 _ZN6engine6SignalIFvPNS_5LightEEED0Ev
// 0x0ffb050 _ZN6engine6SignalIFvPNS_5LightEEE5clearEv
// 0x0ffb0a0 _ZNK6engine6SignalIFvPNS_5LightEEE6isUsedEv
// 0x0ffb0c0 _ZN6engine6SignalIFvPNS_5LightEEE7connectERKNSt3__18functionIS3_EE
// 0x0ffb160 _ZN6engine6SignalIFvPNS_5LightEEE10disconnectEj
// 0x0ffb200 _ZN6engine6SignalIFvPNS_5LightEEE4emitES2_
// 0x0ffafe0 _ZNK6engine10SignalBaseIFvPNS_5LightEEE5State6isUsedEv
// 0x0ffaff0 _ZN6engine10SignalBaseIFvPNS_5LightEEED2Ev
// 0x0ffb450 _ZNSt3__18functionIFvPN6engine5LightEEEC2ERKS5_
// 0x0ffb4c0 _ZNKSt3__18functionIFvPN6engine5LightEEEclES3_
// 0x0ffaf70 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN6engine5LightEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE7destroyEPNS_11__tree_nodeIS8_PvEE
// 0x0ffb520 _ZNSt3__16vectorINS_8functionIFvPN6engine5LightEEEENS_9allocatorIS6_EEE7reserveEm
// 0x0ffb5a0 _ZNSt3__16vectorINS_8functionIFvPN6engine5LightEEEENS_9allocatorIS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
// 0x0ffb680 _ZNSt3__113__vector_baseINS_8functionIFvPN6engine5LightEEEENS_9allocatorIS6_EEED2Ev
// 0x0ffb710 _ZNSt3__114__split_bufferINS_8functionIFvPN6engine5LightEEEERNS_9allocatorIS6_EEEC2EmmS9_
// 0x0ffb7e0 _ZNSt3__16vectorINS_8functionIFvPN6engine5LightEEEENS_9allocatorIS6_EEE26__swap_out_circular_bufferERNS_14__split_bufferIS6_RS8_EE
// 0x0ffb880 _ZNSt3__114__split_bufferINS_8functionIFvPN6engine5LightEEEERNS_9allocatorIS6_EEED2Ev
// 0x0ffb900 _ZNSt3__18functionIFvPN6engine5LightEEEC2EOS5_
// 0x0ffb960 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN6engine5LightEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE14__erase_uniqueIjEEmRKT_
// 0x0ffb9b0 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN6engine5LightEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE5eraseENS_21__tree_const_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEE
// 0x0ffba90 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN6engine5LightEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE25__emplace_unique_key_argsIjJRjRKS7_EEENS_4pairINS_15__tree_iteratorIS8_PNS_11__tree_nodeIS8_PvEElEEbEERKT_DpOT0_
// 0x0ffbb50 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN6engine5LightEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE16__construct_nodeIJRjRKS7_EEENS_10unique_ptrINS_11__tree_nodeIS8_PvEENS_22__tree_node_destructorINSD_ISN_EEEEEEDpOT_
// 0x0ffbbd0 _ZNSt3__16__treeINS_12__value_typeIjNS_8functionIFvPN6engine5LightEEEEEENS_19__map_value_compareIjS8_NS_4lessIjEELb1EEENS_9allocatorIS8_EEE16__insert_node_atEPNS_15__tree_end_nodeIPNS_16__tree_node_baseIPvEEEERSK_SK_
template class Signal<void(Light*)>;

// 0x0ffbc30 _ZN6engine13LightSetBlockD2Ev
// 0x0ffbcc0 _ZN6engine13LightSetBlockD0Ev
USED LightSetBlock::~LightSetBlock() {}
// 0x0ffbcf0 _ZNK6engine13LightSetBlock13isInitializedEv
bool LightSetBlock::isInitialized() const { return mInitialized; }
// 0x0ffbd00 _ZN6engine13LightSetBlock8unknown3Ev
void LightSetBlock::unknown3() {}
// 0x0ffbd10 _ZN6engine13LightSetBlock8unknown4Ev
void LightSetBlock::unknown4() {}
// 0x0ffbd20 _ZN6engine13LightSetBlock6updateEi
void LightSetBlock::update(int frame) {
    Light::Data* data = mBuffer->map<Light::Data>(frame);
    const Light* light = mData.mLights;
    for (size_t i = 0; i < cCount; i++, light++, data++) {
        if (light->mIndex == i) *data = light->mData;
        else data->mUsed = 0;
    }
    mBuffer->unmap();
}
// 0x0ffbe30 _ZNK6engine13LightSetBlock9getBufferEi
const nn::gfx::Buffer* LightSetBlock::getBuffer(int frame) const { return &mBuffer->mBuffers[frame]; }
// 0x0ffbe50 _ZNK6engine13LightSetBlock7getSizeEv
ptrdiff_t LightSetBlock::getSize() const { return mBuffer->mSize; }
// 0x0ffbe60 _ZNK6engine13LightSetBlock7getNameEv
const std::string& LightSetBlock::getName() const { return mName; }

// 0x0ffbe70 _ZN6engine13LightSetBlock10initializeEi
USED void LightSetBlock::initialize(int frames) {
    if (mInitialized) return;
    mData.reset();
    createBuffer("LightSet", cCount * sizeof(Light::Data), frames);
    mInitialized = true;
}

}  // namespace engine
