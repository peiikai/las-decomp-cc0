// nn::g3d: the file with its models and animations. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace gfx { namespace util { void SetMemoryPoolDebugLabel(detail::MemoryPool* pool, const char* label); void SetBufferDebugLabel(detail::Buffer* buffer, const char* label); void SetSamplerDebugLabel(detail::Sampler* sampler, const char* label); } }        // 0x1148a50, 0x1148a70, 0x1148a90
namespace g3d {
extern const char g_ModuleName[] __attribute__((visibility("hidden")));    // "SDK MW+Nintendo+NintendoWare_G3d-8_2_0-Release"
// 0x112a9a0 _ZN2nn3g3d7ResFile10UnrelocateEv
void ResFile::Unrelocate() { if (IsRelocated()) { GetRelocationTable()->Unrelocate(); } }
// 0x112a9e0 _ZN2nn3g3d7ResFile7ResCastEPv
ResFile* ResFile::ResCast(void* p) { ResFile* file = static_cast<ResFile*>(p); if (!file->IsRelocated()) { file->GetRelocationTable()->Relocate(); } file->IsEndianReverse(); return file; }
// 0x112aa20 _ZN2nn3g3d7ResFile11BindTextureEPFNS0_10TextureRefEPKcPvES5_
BindResult ResFile::BindTexture(TextureBindCallback callback, void* userData) {
    BindResult result; for (int i = 0, count = GetModelCount(); i < count; ++i) { result |= GetModel(i)->BindTexture(callback, userData); }
    for (int i = 0, count = GetMaterialAnimCount(); i < count; ++i) { result |= GetMaterialAnim(i)->BindTexture(callback, userData); }
    return result;
}
// 0x112aae0 _ZN2nn3g3d7ResFile14ReleaseTextureEv
void ResFile::ReleaseTexture() { for (int i = 0, count = GetModelCount(); i < count; ++i) { GetModel(i)->ReleaseTexture(); } for (int i = 0, count = GetMaterialAnimCount(); i < count; ++i) { GetMaterialAnim(i)->ReleaseTexture(); } }
// 0x112ab60 _ZN2nn3g3d7ResFile5SetupEPNS_3gfx6detail6DeviceE
void ResFile::Setup(gfx::detail::Device* device) {
    util::ReferSymbol(g_ModuleName);
    gfx::detail::MemoryPool* pool = memoryPool; const gfx::detail::MemoryPoolInfo* info = memoryPoolInfo;
    if (pool && info) { new (pool) gfx::detail::MemoryPool(); pool->Initialize(device, *info); gfx::util::SetMemoryPoolDebugLabel(pool, "g3d"); }
    for (int i = 0, count = GetModelCount(); i < count; ++i) { GetModel(i)->Setup(device); }
}
// 0x112ac00 _ZN2nn3g3d7ResFile5SetupEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolElm
void ResFile::Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t) {
    if (memoryPool && memoryPoolInfo) { offset = reinterpret_cast<ptrdiff_t>(memoryPoolInfo->memory) + (offset - reinterpret_cast<ptrdiff_t>(this)); }
    for (int i = 0, count = GetModelCount(); i < count; ++i) { GetModel(i)->Setup(device, pool, offset); }
}
// 0x112ac90 _ZN2nn3g3d7ResFile7CleanupEPNS_3gfx6detail6DeviceE
void ResFile::Cleanup(gfx::detail::Device* device) {
    for (int i = 0, count = GetModelCount(); i < count; ++i) { GetModel(i)->Cleanup(device); }
    if (memoryPoolInfo) { gfx::detail::MemoryPool* pool = memoryPool; if (pool->IsInitialized()) { pool->Finalize(device); pool->~MemoryPool(); } }
}
}  // namespace g3d
}  // namespace nn
