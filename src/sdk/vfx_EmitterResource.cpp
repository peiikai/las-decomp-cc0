// nn::vfx: what an emitter takes from the file, made ready for use. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
inline void SetIdentity(util::Matrix4x3fType* m) { const float32x4_t x = { 1.0f, 0.0f, 0.0f, 0.0f }, y = { 0.0f, 1.0f, 0.0f, 0.0f }, z = { 0.0f, 0.0f, 1.0f, 0.0f }; m->v[0] = x; m->v[1] = y; m->v[2] = z; m->v[3] = vdupq_n_f32(0.0f); }
// OPEN 0x1188f70 _ZN2nn3vfx6detail15EmitterResourceC1Ev: one store (0x330) stands at another place
EmitterResource::EmitterResource() {
    isFirst = true; pluginData = nullptr; pluginOffset = 0; p8 = 0; p60[1] = nullptr; p60[2] = nullptr; p0 = p1 = p2 = 0; hasField = false; primitive = nullptr; emitter = nullptr; pluginType = 0; isChild = false; p60[0] = nullptr; uniformOffset = 0; trimming = nullptr; childCount = 0; fieldOffset = 0; memory = nullptr; uniforms = nullptr; customShaderOffset = 0;
    for (int i = 0; i < 16; ++i) { children[i] = nullptr; } next = nullptr;
    fieldRandom = nullptr; fieldRandomSimple = nullptr; fieldMagnet = nullptr; fieldSpin = nullptr; fieldCollision = nullptr; fieldConvergence = nullptr; fieldAddPosition = nullptr; fieldCurlNoise = nullptr; fieldCustom = nullptr; for (int i = 0; i < 5; ++i) { p290[i] = nullptr; } emissionAnimation = nullptr; lifeAnimation = nullptr; for (int i = 0; i < 7; ++i) { p2c8[i] = nullptr; }
    customShaderData = nullptr; customShaderSize = 0; customActionData = nullptr; p318 = nullptr; for (int i = 0; i < 4; ++i) { shaders[i] = nullptr; } p360 = nullptr;
    SetIdentity(&matrix); SetIdentity(&matrixRt); for (int i = 0; i < 5; ++i) { p390[i] = -1; } positionSlot = movementSlot = oldMovementSlot = velocitySlot = randomSlot = p28Slot = colorSlot[0] = colorSlot[1] = matrixSlot[0] = matrixSlot[1] = matrixSlot[2] = p3d0 = -1;
}
// 0x1189120 _ZN2nn3vfx6detail15EmitterResource16ReserveConstantsEPNS1_14ConstantMemoryE
bool EmitterResource::ReserveConstants(ConstantMemory* memory_) {
    memory = memory_; uniformOffset = memory->GetOffset(); memory->Reserve(0x750);
    if (pluginData != nullptr) { pluginOffset = memory->GetOffset(); memory->Reserve(0x80); }
    if (customShaderData != nullptr) { customShaderOffset = memory->GetOffset(); memory->Reserve(customShaderSize); }
    if (hasField) { fieldOffset = memory->GetOffset(); memory->Reserve(0x120); }
    return true;
}
} } }
