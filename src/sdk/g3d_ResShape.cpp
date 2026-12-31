// nn::g3d: vertices, meshes and shapes. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
namespace nn {
namespace gfx { namespace util { void SetMemoryPoolDebugLabel(detail::MemoryPool* pool, const char* label); void SetBufferDebugLabel(detail::Buffer* buffer, const char* label); void SetSamplerDebugLabel(detail::Sampler* sampler, const char* label); } }        // 0x1148a50, 0x1148a70, 0x1148a90
namespace g3d {
// 0x112d710 _ZN2nn3g3d9ResVertex5SetupEPNS_3gfx6detail6DeviceE
void ResVertex::Setup(gfx::detail::Device* device) { Setup(device, memoryPool, 0); }
// 0x112d7f0 _ZN2nn3g3d9ResVertex5SetupEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void ResVertex::Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) {
    offset += memoryOffset;
    for (int i = 0, count = GetVertexBufferCount(); i < count; ++i) {
        buffers[i] = &bufferArray[i]; gfx::detail::BufferInfo& info = bufferInfos[i]; gfx::detail::Buffer* buffer = buffers[i]; new (buffer) gfx::detail::Buffer(); info.access = 4;
        buffer->Initialize(device, info, pool, offset, info.size); gfx::util::SetBufferDebugLabel(buffer, "g3d_vertex"); offset += util::AlignUp(static_cast<size_t>(info.size), 8);
    }
}
// 0x112d8d0 _ZN2nn3g3d9ResVertex7CleanupEPNS_3gfx6detail6DeviceE
void ResVertex::Cleanup(gfx::detail::Device* device) { for (int i = 0, count = GetVertexBufferCount(); i < count; ++i) { buffers[i] = &bufferArray[i]; gfx::detail::Buffer* buffer = buffers[i]; if (buffer->IsInitialized()) { buffer->Finalize(device); buffer->~Buffer(); } } }
// 0x112d950 _ZNK2nn3g3d9ResVertex17GetDynamicBuffersEPA4_m
void ResVertex::GetDynamicBuffers(u64 (*mask)[4]) const { for (int i = 0; i < 4; ++i) { (*mask)[i] = 0; } for (int i = 0, count = GetVertexAttrCount(); i < count; ++i) { const ResVertexAttr& attr = attrs[i]; if (attr.flag & ResVertexAttr::Flag_Dynamic) { const u32 index = attr.bufferIndex; u64& word = (*mask)[index >> 6]; word |= 1ul << (index & 63); } } }
inline void ResMesh::Setup(gfx::detail::Device* device) { gfx::detail::MemoryPool* pool = memoryPool; gfx::detail::BufferInfo* info = bufferInfo; gfx::detail::Buffer* target = buffer; new (target) gfx::detail::Buffer(); info->access = 8; target->Initialize(device, *info, pool, memoryOffset, info->size); gfx::util::SetBufferDebugLabel(target, "g3d_index"); }
inline void ResMesh::Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) { gfx::detail::Buffer* target = buffer; gfx::detail::BufferInfo* info = bufferInfo; new (target) gfx::detail::Buffer(); info->access = 8; target->Initialize(device, *info, pool, memoryOffset + offset, info->size); gfx::util::SetBufferDebugLabel(target, "g3d_index"); }
inline void ResMesh::Cleanup(gfx::detail::Device* device) { gfx::detail::Buffer* target = buffer; if (target->IsInitialized()) { target->Finalize(device); target->~Buffer(); } }
// 0x112d9b0 _ZN2nn3g3d8ResShape5SetupEPNS_3gfx6detail6DeviceE
void ResShape::Setup(gfx::detail::Device* device) { for (int i = 0, count = GetMeshCount(); i < count; ++i) { GetMesh(i)->Setup(device); } }
// 0x112da60 _ZN2nn3g3d8ResShape5SetupEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void ResShape::Setup(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) { for (int i = 0, count = GetMeshCount(); i < count; ++i) { GetMesh(i)->Setup(device, pool, offset); } }
// 0x112db20 _ZN2nn3g3d8ResShape7CleanupEPNS_3gfx6detail6DeviceE
void ResShape::Cleanup(gfx::detail::Device* device) { for (int i = 0, count = GetMeshCount(); i < count; ++i) { GetMesh(i)->Cleanup(device); } }
// 0x112dba0 _ZNK2nn3g3d7ResMesh11DrawSubMeshEPNS_3gfx6detail13CommandBufferEiii
void ResMesh::DrawSubMesh(gfx::detail::CommandBuffer* commandBuffer, int subMeshIndex, int subMeshCount, int instanceCount) const {
    const ResSubMesh& first = subMeshes[subMeshIndex]; const ResSubMesh& last = subMeshes[subMeshIndex + subMeshCount - 1]; ptrdiff_t offset = first.offset; int indexCount = static_cast<int>((last.offset - offset) >> indexFormat) + last.count;
    gfx::detail::GpuAddress address; buffer->GetGpuAddress(&address); address.Offset(offset); commandBuffer->DrawIndexed(primitive, indexFormat, address, indexCount, firstVertex, instanceCount, 0);
}
// 0x112dc50 _ZNK2nn3g3d7ResMesh11DrawSubMeshEPNS_3gfx6detail13CommandBufferEiiii
void ResMesh::DrawSubMesh(gfx::detail::CommandBuffer* commandBuffer, int subMeshIndex, int subMeshCount, int instanceCount, int baseInstance) const {
    const ResSubMesh& first = subMeshes[subMeshIndex]; const ResSubMesh& last = subMeshes[subMeshIndex + subMeshCount - 1]; ptrdiff_t offset = first.offset; int indexCount = static_cast<int>((last.offset - offset) >> indexFormat) + last.count;
    gfx::detail::GpuAddress address; buffer->GetGpuAddress(&address); address.Offset(offset); commandBuffer->DrawIndexed(primitive, indexFormat, address, indexCount, firstVertex, instanceCount, baseInstance);
}
}  // namespace g3d
}  // namespace nn
