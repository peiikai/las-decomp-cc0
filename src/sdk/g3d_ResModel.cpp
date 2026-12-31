// nn::g3d: a model: its materials, shapes and vertices. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace g3d {
// 0x112d2a0 _ZN2nn3g3d8ResModel11BindTextureEPFNS0_10TextureRefEPKcPvES5_
BindResult ResModel::BindTexture(TextureBindCallback callback, void* userData) { BindResult result; for (int i = 0, count = GetMaterialCount(); i < count; ++i) { result |= GetMaterial(i)->BindTexture(callback, userData); } return result; }
// 0x112d320 _ZN2nn3g3d8ResModel14ReleaseTextureEv
void ResModel::ReleaseTexture() { for (int i = 0, count = GetMaterialCount(); i < count; ++i) { GetMaterial(i)->ReleaseTexture(); } }
// 0x112d370 _ZN2nn3g3d8ResModel5SetupEPNS_3gfx6detail6DeviceE
void ResModel::Setup(gfx::detail::Device* device) {
    for (int i = 0, count = GetMaterialCount(); i < count; ++i) { GetMaterial(i)->Setup(device); } for (int i = 0, count = GetShapeCount(); i < count; ++i) { GetShape(i)->Setup(device); } for (int i = 0, count = GetVertexCount(); i < count; ++i) { GetVertex(i)->Setup(device); }
}
// 0x112d430 _ZN2nn3g3d8ResModel5SetupEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void ResModel::Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) {
    for (int i = 0, count = GetMaterialCount(); i < count; ++i) { GetMaterial(i)->Setup(device); } for (int i = 0, count = GetShapeCount(); i < count; ++i) { GetShape(i)->Setup(device, pool, offset); } for (int i = 0, count = GetVertexCount(); i < count; ++i) { GetVertex(i)->Setup(device, pool, offset); }
}
// 0x112d510 _ZN2nn3g3d8ResModel7CleanupEPNS_3gfx6detail6DeviceE
void ResModel::Cleanup(gfx::detail::Device* device) {
    for (int i = 0, count = GetMaterialCount(); i < count; ++i) { GetMaterial(i)->Cleanup(device); } for (int i = 0, count = GetShapeCount(); i < count; ++i) { GetShape(i)->Cleanup(device); } for (int i = 0, count = GetVertexCount(); i < count; ++i) { GetVertex(i)->Cleanup(device); }
}
}  // namespace g3d
}  // namespace nn
