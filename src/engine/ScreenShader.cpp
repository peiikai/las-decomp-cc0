// build: lto
// The shaders of effects that cover the whole screen.
#include "engine/ScreenShaders.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x1028890 _ZN6engine13ScreenShadersD2Ev
USED ScreenShaders::~ScreenShaders() { mUnknown00.clear(); }

// 0x10790a0 _ZN6engine19destroyScreenShaderEPNS_12ScreenShaderE
USED void destroyScreenShader(ScreenShader* shader) {
    ScreenShaders::instance();
    ScreenShaders::destroy(shader);
    deallocate(shader);
}
// 0x10288c0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine13ScreenShaders3KeyENS_10shared_ptrIvEEEENS_22__unordered_map_hasherIS4_S7_NS3_4HashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEE5clearEv
// 0x1028980 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine13ScreenShaders3KeyENS_10shared_ptrIvEEEENS_22__unordered_map_hasherIS4_S7_NS3_4HashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEED2Ev
// 0x10289c0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine13ScreenShaders3KeyENS_10shared_ptrIvEEEENS_22__unordered_map_hasherIS4_S7_NS3_4HashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEE17__deallocate_nodeEPNS_16__hash_node_baseIPNS_11__hash_nodeIS7_PvEEEE
// 0x1028850 _ZN6engine16ManagedSingletonINS_13ScreenShadersEE7destroyEPS1_
// 0x1028860 _ZN6engine16ManagedSingletonINS_13ScreenShadersEE6removeEPS1_

__attribute__((always_inline)) ScreenShaderPtr createScreenShader(const char* archive, const char* program, ShaderFactory* factory) {
    return ScreenShaderPtr(ScreenShaders::instance().create(archive, program, factory, nullptr, 1, nullptr), &destroyScreenShader);
}

}  // namespace engine
