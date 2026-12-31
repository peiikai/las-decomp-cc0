// nn::vfx: models whose points give new particles their place, or that are drawn for each particle. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
inline const void* GetPointer(const u8* base, u32 offset) { return offset == 0 ? nullptr : base + offset; }
const g3d::ResVertexAttr* FindVertexAttribute(const g3d::ResVertex* vertex, const char* name);        // 0x119c830
struct ResPrimitive { s64 id; int count; UNKNOWN(c, 0x38); int indexCount; u32 offsets[6]; };            // 0x38, a guess
// 0x119c130 _ZN2nn3vfx6detail13FilePrimitive7GetSizeEPKNS1_8ResBlockE
size_t FilePrimitive::GetSize(const ResBlock* block) {
    const u8* base = reinterpret_cast<const u8*>(block) + block->data; const ResPrimitive* p = reinterpret_cast<const ResPrimitive*>(base); size_t n = 0;
    if (GetPointer(base, p->offsets[0]) != nullptr) { ++n; } if (GetPointer(base, p->offsets[1]) != nullptr) { ++n; } if (GetPointer(base, p->offsets[2]) != nullptr) { ++n; } if (GetPointer(base, p->offsets[3]) != nullptr) { ++n; } if (GetPointer(base, p->offsets[4]) != nullptr) { ++n; }
    return p->count * n * 16 + p->indexCount * sizeof(u32);
}
// 0x119c1e0 _ZN2nn3vfx6detail13FilePrimitive10InitializeEPNS1_14ConstantMemoryEPKNS1_8ResBlockE
bool FilePrimitive::Initialize(ConstantMemory* memory, const ResBlock* block) {
    const u8* b = reinterpret_cast<const u8*>(block) + block->data; const ResPrimitive* p = reinterpret_cast<const ResPrimitive*>(b);
    return InitializeBuffers(memory, p->id, p->indexCount, p->count, GetPointer(b, p->offsets[0]), GetPointer(b, p->offsets[1]), GetPointer(b, p->offsets[2]), GetPointer(b, p->offsets[3]), GetPointer(b, p->offsets[4]), GetPointer(b, p->offsets[5]));
}
inline float* CopyAttribute(float* out, const float*& in) { out[0] = in[0]; out[1] = in[1]; out[2] = in[2]; out[3] = in[3]; in += 4; return out + 4; }
// 0x119c270 _ZN2nn3vfx6detail13FilePrimitive17InitializeBuffersEPNS1_14ConstantMemoryEliiPKvS6_S6_S6_S6_S6_
bool FilePrimitive::InitializeBuffers(ConstantMemory* memory, s64 id_, int indexCount_, int count_, const void* positions_, const void* normals_, const void* tangents, const void* colors, const void* uvs, const void* indices_) {
    indexCount = indexCount_; id = id_; isReady = false; count = count_; bufferCount = 0; p70 = nullptr;
    if (positions_ != nullptr) { ++bufferCount; }
    if (normals_ != nullptr) { offsets[0] = bufferCount * sizeof(util::Float4); ++bufferCount; } else { offsets[0] = 0; }
    if (tangents != nullptr) { offsets[1] = bufferCount * sizeof(util::Float4); ++bufferCount; } else { offsets[1] = 0; }
    if (colors != nullptr) { offsets[2] = bufferCount * sizeof(util::Float4); ++bufferCount; } else { offsets[2] = 0; }
    if (uvs != nullptr) { offsets[3] = bufferCount * sizeof(util::Float4); ++bufferCount; } else { offsets[3] = 0; }
    stride = bufferCount * sizeof(util::Float4); vertexSize = static_cast<size_t>(count) * bufferCount * sizeof(util::Float4); indexSize = indexCount * sizeof(u32);
    const size_t offset = memory->GetOffset(); float* first = static_cast<float*>(memory->Allocate(vertexSize + indexSize)); if (first == nullptr) { return false; }
    float* out = first; positions = static_cast<const float*>(positions_); normals = static_cast<const float*>(normals_); const float* p = static_cast<const float*>(positions_); const float* c = static_cast<const float*>(colors); const float* u = static_cast<const float*>(uvs); const float* n = static_cast<const float*>(normals_); const float* t = static_cast<const float*>(tangents);
    for (int i = 0; i < count_; ++i) {
        if (positions_ != nullptr) { out[0] = p[0]; out[1] = p[1]; out[2] = p[2]; out[3] = p[3]; p += 4; out += 4; }
        if (normals_ != nullptr) { out[0] = n[0]; out[1] = n[1]; out[2] = n[2]; out[3] = n[3]; n += 4; out += 4; }
        if (tangents != nullptr) { out[0] = t[0]; out[1] = t[1]; out[2] = t[2]; out[3] = t[3]; t += 4; out += 4; }
        if (colors != nullptr) { out[0] = c[0]; out[1] = c[1]; out[2] = c[2]; out[3] = c[3]; c += 4; out += 4; }
        if (uvs != nullptr) { out[0] = u[0]; out[1] = u[1]; out[2] = u[2]; out[3] = u[3]; u += 4; out += 4; }
    }
    memcpy(out, indices_, indexSize); indexData = indices_;
    vertices = memory->address; indices = memory->address; isReady = true; vertices.data = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(vertices.data) + offset); indices.data = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(indices.data) + (reinterpret_cast<u8*>(out) - reinterpret_cast<u8*>(first)) + offset); return true;
}
// 0x119c090 _ZNK2nn3vfx6detail14ModelPrimitive4DrawEPNS_3gfx6detail13CommandBufferEii
void ModelPrimitive::Draw(gfx::detail::CommandBuffer* commands, int instanceCount, int lod) const {
    const int count = drawShape->GetMeshCount(); const g3d::ResMesh* mesh = drawShape->GetMesh(lod < count ? lod : count - 1); if (mesh != nullptr) { mesh->DrawSubMesh(commands, 0, mesh->subMeshCount, instanceCount); }
}
// 0x119c0e0 _ZNK2nn3vfx6detail14ModelPrimitive4DrawEPNS_3gfx6detail13CommandBufferEiii
void ModelPrimitive::Draw(gfx::detail::CommandBuffer* commands, int instanceCount, int baseInstance, int lod) const {
    const int count = drawShape->GetMeshCount(); const g3d::ResMesh* mesh = drawShape->GetMesh(lod < count ? lod : count - 1); if (mesh != nullptr) { mesh->DrawSubMesh(commands, 0, mesh->subMeshCount, instanceCount, baseInstance); }
}
inline const char* GetAttributeName(const g3d::ResVertex* vertex, u8 index) { if (index == 0xff || vertex->attrDic == nullptr) { return nullptr; } return vertex->attrDic->nodes[index + 1].key->GetData(); }
inline const g3d::ResVertexAttr* FindAttribute(const g3d::ResVertex* vertex, u8 index) { if (index == 0xff) { return nullptr; } if (vertex->attrDic == nullptr) { return nullptr; } return FindVertexAttribute(vertex, vertex->attrDic->GetKey(index)); }
inline int GetFloatFormat(int f) { if (f == 0x901) { f = 0xb01; } if (f == 0x1201) { f = 0x1501; } if (f == 0x1205) { f = 0x1505; } if (f == 0x1705) { f = 0x1905; } if (f == 0x902) { f = 0xb02; } if (f == 0x1202) { f = 0x1502; } return f; }
// 0x119c5e0 _ZN2nn3vfx6detail14ModelPrimitive10InitializeEPNS_3g3d8ResModelEPKNS1_11TextureNameE
bool ModelPrimitive::Initialize(g3d::ResModel* m, const TextureName* name) {
    model = m; vertex = m->GetVertex(0); drawShape = m->GetShape(0); mesh = drawShape->GetMesh(0); const u8* uvs = reinterpret_cast<const u8*>(name) + 0x14;
    const char* names[5] = { "_p0", "_n0", "_t0", "_c0", "_u0" }; const g3d::ResVertexAttr* first = FindVertexAttribute(vertex, names[0]);
    for (size_t i = 0; i < 5; ++i) {
        const g3d::ResVertexAttr* a = FindVertexAttribute(vertex, names[i]); if (i == 4 && a == nullptr) { a = FindAttribute(vertex, uvs[0]); }
        if (a != nullptr) {
            if (i == 4) {
                int f = a->format;
                const g3d::ResVertexAttr* second = FindVertexAttribute(vertex, "_u1"); if (second == nullptr) { second = FindAttribute(vertex, uvs[1]); }
                if (second != nullptr) { if (f != second->format) { Warning("%s.fmdb : A format of _u1 is different from _uo of the particle shape.\n", reinterpret_cast<const g3d::BinString*>(model->p0[1])->GetData()); } else { f = GetFloatFormat(f); } }
                format[i] = f; bufferIndex[i] = a->bufferIndex;
            } else { format[i] = a->format; bufferIndex[i] = a->bufferIndex; }
        } else { a = first; bufferIndex[i] = a->bufferIndex; format[i] = a->format; }
        offset[i] = a->offset;
    }
    mesh->buffer->GetGpuAddress(reinterpret_cast<gfx::detail::GpuAddress*>(&shape)); return true;
}
} } }
