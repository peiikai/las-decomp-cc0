// nn::g3d: a shape of a model that is in use: its weights of key shapes, bounding volumes and uniform blocks. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d.h"
#include "sdk/g3d_Bounding.h"
#include <string.h>
namespace nn {
namespace gfx { namespace util { void SetBufferDebugLabel(detail::Buffer* buffer, const char* label); } }        // 0x1148a70
namespace util {
inline int CountOnes(u64 x) {
    x = x - (x >> 1 & 0x5555555555555555); x = (x & 0x3333333333333333) + (x >> 2 & 0x3333333333333333); x = x + (x >> 4) & 0x0f0f0f0f0f0f0f0f;
    x += x >> 8; x += x >> 16; x += x >> 32; return static_cast<int>(x) & 0x7f;
}
}
namespace g3d {
void BlendKeyShape(void* dest, ptrdiff_t destOffset, ptrdiff_t destStride, const void* source, ptrdiff_t sourceOffset, ptrdiff_t sourceStride, int format, float weight, u32 vertexCount);       // 0x11306c0
struct ShapeBlock { float world[3][4]; int vertexSkinCount; int pad[3]; u8 userArea[0xc0]; };       // 0, 0x30, 0x40
struct AttrMask {                                                          // which buffers of the vertices are dynamic
    bool IsAnyOn() const { for (int i = 0; i < 4; ++i) { if (words[i] != 0) { return true; } } return false; }
    int CountOn() const { int count = 0; for (int i = 0; i < 4; ++i) { count += util::CountOnes(words[i]); } return count; }
    bool IsOn(int i) const { const int index = static_cast<u32>(i) >> 6; const u64 bit = 1ul << (i & 63); return (words[index] & bit) != 0; } void Set(int i) { words[static_cast<u32>(i) >> 6] |= 1ul << (i & 63); }
    u64 words[4];
};
// OPEN 0x1130e60 _ZN2nn3g3d8ShapeObj18InitializeArgument19CalculateMemorySizeEv: view count is chosen with 32 bits in the original
void ShapeObj::InitializeArgument::CalculateMemorySize() {
    const ResShape* r = resource; const bool bounding = isBoundingEnabled; const u32 subMeshCount = r->GetSubMeshCount(r->GetMeshCount()); const size_t subMeshSize = bounding ? sizeof(Aabb) * subMeshCount : 0; const size_t userSize = util::AlignUp(userAreaSize, 8); const int buffers = bufferingCount, allViews = viewCount, views = isViewDependent ? allViews : 1; const size_t uniformCount = static_cast<size_t>(views) * buffers; const int keyShapes = r->GetKeyShapeCount(); 
    subMeshBoundingBlock.Initialize(); uniformBlockBlock.Initialize(); blendWeightBlock.Initialize(); blendWeightValidBlock.Initialize(); boundingBlock.Initialize(); dynamicBufferPointerBlock.Initialize(); dynamicBufferBlock.Initialize(); userAreaBlock.Initialize();
    subMeshBoundingBlock.size = subMeshSize; subMeshBoundingBlock.alignment = 16; uniformBlockBlock.size = sizeof(gfx::detail::Buffer) * uniformCount; blendWeightBlock.size = sizeof(float) * keyShapes; blendWeightBlock.alignment = 4; blendWeightValidBlock.size = util::AlignUp(static_cast<u32>(keyShapes), 32u) >> 3; blendWeightValidBlock.alignment = 4; boundingBlock.alignment = 16; boundingBlock.size = bounding ? sizeof(Sphere) * 2 * r->GetMeshCount() : 0; 
    CalculateDynamicVertexBufferSize(); userAreaBlock.size = userSize;
    layout.Initialize(); layout.Append(&subMeshBoundingBlock); layout.Append(&uniformBlockBlock); layout.Append(&blendWeightBlock); layout.Append(&blendWeightValidBlock); layout.Append(&boundingBlock); layout.Append(&dynamicBufferPointerBlock); layout.Append(&dynamicBufferBlock); layout.Append(&userAreaBlock);
}
// OPEN 0x1131180 _ZN2nn3g3d8ShapeObj18InitializeArgument32CalculateDynamicVertexBufferSizeEv: 10 words, the counts are added as 32-bit numbers
void ShapeObj::InitializeArgument::CalculateDynamicVertexBufferSize() {
    const ResVertex* vertex = resource->vertex; AttrMask mask; vertex->GetDynamicBuffers(&mask.words);
    if (mask.IsAnyOn()) {
        const int bufferCount = vertex->GetVertexBufferCount(), count = mask.CountOn(); dynamicBufferPointerBlock.size = sizeof(void*) * bufferCount; dynamicBufferPointerBlock.alignment = 8; dynamicBufferPointerBlock.bias = 0;
        dynamicBufferBlock.size = sizeof(gfx::detail::Buffer) * (static_cast<size_t>(count) * bufferingCount); dynamicBufferBlock.alignment = 8; dynamicBufferBlock.bias = 0;
    } else { dynamicBufferPointerBlock.size = 0; dynamicBufferBlock.size = 0; }
}
// OPEN 0x1131310 _ZN2nn3g3d8ShapeObj10InitializeERKNS1_18InitializeArgumentEPvm: 4 words, the null buffer is passed as zero in the call
bool ShapeObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0 || argument.layout.size > bufferSize) { return false; }
    const ResShape* r = argument.resource; const int views = argument.viewCount; resource = r; flag = 0; viewCount = static_cast<u8>(views); isViewDependent = argument.isViewDependent; blockViewCount = argument.isViewDependent ? static_cast<u8>(views) : 1; bufferingCount = static_cast<u8>(argument.bufferingCount);
    uniformBlocks = argument.uniformBlockBlock.Get<gfx::detail::Buffer>(buffer); blendWeights = argument.blendWeightBlock.Get<float>(buffer); blendWeightValid = argument.blendWeightValidBlock.Get<u32>(buffer); bounding = argument.boundingBlock.Get<Sphere>(buffer); subMeshBounding = argument.subMeshBoundingBlock.Get<Aabb>(buffer); SetupDynamicVertexBufferArray(buffer, argument); userArea = argument.userAreaBlock.Get(buffer); userAreaSize = util::AlignUp(argument.userAreaSize, 8); userPtr = nullptr; memory = buffer; memoryPool = nullptr; memoryOffset = 0; 
    if (bounding != nullptr) {
        for (int i = 0; i < resource->GetMeshCount(); ++i) {
            Sphere* local = &bounding[i * 2 + 1]; const int index = resource->GetSubMeshCount(i + 1) + i; local->center.v = util::LoadFloat3(&resource->boundings[index].center); local->radius = resource->radii[i]; bounding[i * 2] = *local;
        }
    }
    ClearBlendWeights(); return true;
}
// 0x1131680 _ZN2nn3g3d8ShapeObj29SetupDynamicVertexBufferArrayEPvRKNS1_18InitializeArgumentE
void ShapeObj::SetupDynamicVertexBufferArray(void* buffer, const InitializeArgument& argument) {
    if (buffer == nullptr || argument.dynamicBufferPointerBlock.size == 0) { dynamicVertexBuffers = nullptr; return; }
    dynamicVertexBuffers = static_cast<gfx::detail::Buffer**>(argument.dynamicBufferPointerBlock.Get(buffer));
    const ResVertex* vertex = resource->vertex; AttrMask mask; vertex->GetDynamicBuffers(&mask.words); gfx::detail::Buffer* next = static_cast<gfx::detail::Buffer*>(argument.dynamicBufferBlock.Get(buffer));
    for (int i = 0, count = vertex->GetVertexBufferCount(); i < count; ++i) {
        if (mask.IsOn(i)) { dynamicVertexBuffers[i] = next; for (int k = 0, n = bufferingCount; k < n; ++k) { new (&dynamicVertexBuffers[i][k]) gfx::detail::Buffer(); ++next; } }
        else { dynamicVertexBuffers[i] = nullptr; }
    }
}
// 0x11317b0 _ZN2nn3g3d8ShapeObj17ClearBlendWeightsEv
void ShapeObj::ClearBlendWeights() {
    const int count = resource->GetKeyShapeCount(); for (int i = 0; i < count; ++i) { blendWeights[i] = 0.0f; }
    memset(blendWeightValid, 0, util::AlignUp(static_cast<u32>(count), 32u) >> 3); flag &= ~Flag_BlendWeightChanged;
}
// 0x1131880 _ZNK2nn3g3d8ShapeObj23GetBlockBufferAlignmentEPNS_3gfx6detail6DeviceE
size_t ShapeObj::GetBlockBufferAlignment(gfx::detail::Device* device) const { gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(GetUniformBlockSize()); info.GetAccess() = 0x10; return gfx::detail::Buffer::GetBufferAlignment(device, info); }
// 0x11318d0 _ZNK2nn3g3d8ShapeObj24CalculateBlockBufferSizeEPNS_3gfx6detail6DeviceE
size_t ShapeObj::CalculateBlockBufferSize(gfx::detail::Device* device) const {
    const size_t uniformSize = util::AlignUp(GetUniformBlockSize(), GetBlockBufferAlignment(device)) * blockViewCount * bufferingCount; size_t dynamicSize = 0;
    if (dynamicVertexBuffers != nullptr) {
        const ResVertex* vertex = resource->vertex; gfx::detail::BufferInfo info;
        for (size_t i = 0, count = vertex->GetVertexBufferCount(); i < count; ++i) {
            if (dynamicVertexBuffers[i] == nullptr) { continue; }
            info = vertex->bufferInfos[i]; info.GetAccess() |= 0x40; const size_t size = info.size; dynamicSize += util::AlignUp(size, gfx::detail::Buffer::GetBufferAlignment(device, info)) * bufferingCount;
        }
    }
    return dynamicSize + uniformSize;
}
// 0x1131a00 _ZN2nn3g3d8ShapeObj17SetupUniformBlockEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void ShapeObj::SetupUniformBlock(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) {
    const int skinCount = resource->GetVertexSkinCount(); const util::Matrix4x3fType identity = { { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } } };
    for (int view = 0, views = blockViewCount; view < views; ++view) {
        for (int i = 0; i < bufferingCount; ++i) {
            const int index = view * bufferingCount + i; gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(GetUniformBlockSize()); info.GetAccess() = 0x10;
            gfx::detail::Buffer* block = &uniformBlocks[index]; new (block) gfx::detail::Buffer(); block->Initialize(device, info, pool, offset, GetUniformBlockSize()); gfx::util::SetBufferDebugLabel(block, "g3d_ShapeUniformBlock");
            offset += util::AlignUp(GetUniformBlockSize(), gfx::detail::Buffer::GetBufferAlignment(device, info));
            ShapeBlock* data = static_cast<ShapeBlock*>(block->Map()); float32x4_t* rows = reinterpret_cast<float32x4_t*>(data->world); rows[0] = identity.v[0]; rows[1] = identity.v[1]; rows[2] = identity.v[2]; data->vertexSkinCount = skinCount;
            block->FlushMappedRange(0, GetUniformBlockSize()); block->Unmap();
        }
    }
    flag |= Flag_BlockBufferValid;
}
namespace { inline void CopyVertexBuffers(ShapeObj* shape, int k) {
    const ResVertex* v = shape->resource->vertex;
    for (size_t i = 0, n = v->GetVertexBufferCount(); i < n; ++i) {
        if (shape->dynamicVertexBuffers[i] == nullptr) { continue; }
        const size_t size = v->bufferInfos[i].size; gfx::detail::Buffer* source = v->buffers[i]; gfx::detail::Buffer* dest = &shape->dynamicVertexBuffers[i][k];
        void* p = dest->Map(); memcpy(p, source->Map(), size); source->Unmap(); dest->FlushMappedRange(0, size); dest->Unmap();
    }
} }
// 0x1131ba0 _ZN2nn3g3d8ShapeObj24SetupDynamicVertexBufferEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void ShapeObj::SetupDynamicVertexBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) {
    if (dynamicVertexBuffers == nullptr) { return; }
    const ResVertex* vertex = resource->vertex; gfx::detail::BufferInfo info; const int count = vertex->GetVertexBufferCount();
    for (int i = 0; i < count; ++i) {
        if (dynamicVertexBuffers[i] == nullptr) { continue; }
        info = vertex->bufferInfos[i]; info.GetAccess() |= 0x40; const size_t size = info.size, alignment = gfx::detail::Buffer::GetBufferAlignment(device, info);
        for (int k = 0; k < bufferingCount; ++k) { offset = util::AlignUp(offset, alignment); dynamicVertexBuffers[i][k].Initialize(device, info, pool, offset, size); offset += size; }
    }
    flag |= Flag_DynamicVertexBufferValid;
    for (int k = 0; k < bufferingCount; ++k) { CopyVertexBuffers(this, k); }
}
// 0x1132150 _ZN2nn3g3d8ShapeObj16SetupBlockBufferEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolElm
bool ShapeObj::SetupBlockBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size) {
    const size_t required = CalculateBlockBufferSize(device); if (required > size) { return false; }
    if (required == 0) { return true; }
    memoryPool = pool; memoryOffset = offset; SetupUniformBlock(device, pool, offset);
    gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(GetUniformBlockSize()); info.GetAccess() = 0x10;
    SetupDynamicVertexBuffer(device, pool, util::AlignUp(GetUniformBlockSize(), gfx::detail::Buffer::GetBufferAlignment(device, info)) * blockViewCount * bufferingCount + offset); return true;
}
// 0x1132220 _ZN2nn3g3d8ShapeObj18CleanupBlockBufferEPNS_3gfx6detail6DeviceE
void ShapeObj::CleanupBlockBuffer(gfx::detail::Device* device) {
    for (int view = 0, views = blockViewCount; view < views; ++view) { for (int i = 0; i < bufferingCount; ++i) { gfx::detail::Buffer* block = &uniformBlocks[view * bufferingCount + i]; block->Finalize(device); block->~Buffer(); } }
    flag &= ~Flag_BlockBufferValid;
    if (flag & Flag_DynamicVertexBufferValid) {
        const ResVertex* vertex = resource->vertex;
        for (int i = 0, count = vertex->GetVertexBufferCount(); i < count; ++i) {
            if (dynamicVertexBuffers[i] == nullptr) { continue; }
            for (int k = 0; k < bufferingCount; ++k) { gfx::detail::Buffer* buffer = &dynamicVertexBuffers[i][k]; buffer->Finalize(device); buffer->~Buffer(); }
        }
        flag &= ~Flag_DynamicVertexBufferValid;
    }
    memoryPool = nullptr; memoryOffset = 0;
}
// 0x1132880 _ZN2nn3g3d8ShapeObj14CalculateShapeEiRKNS_4util14Matrix4x3fTypeEi
void ShapeObj::CalculateShape(int viewIndex, const util::Matrix4x3fType& matrix, int bufferIndex) {
    if (blockViewCount == 0) { return; }
    gfx::detail::Buffer* block = nullptr;
    if (flag & Flag_BlockBufferValid) {
        if (isViewDependent) { if (uniformBlocks != nullptr) { block = &uniformBlocks[viewIndex * bufferingCount + bufferIndex]; } } else { block = uniformBlocks != nullptr ? &uniformBlocks[bufferIndex] : nullptr; }
    }
    ShapeBlock* data = static_cast<ShapeBlock*>(block->Map()); const int skinCount = resource->GetVertexSkinCount();
    const float32x4_t a = vzip1q_f32(matrix.v[0], matrix.v[2]), b = vzip2q_f32(matrix.v[0], matrix.v[2]), c = vzip1q_f32(matrix.v[1], matrix.v[3]), d = vzip2q_f32(matrix.v[1], matrix.v[3]);
    const float32x4x2_t low = vzipq_f32(a, c), high = vzipq_f32(b, d); vst1q_f32(data->world[0], low.val[0]); vst1q_f32(data->world[1], low.val[1]); vst1q_f32(data->world[2], high.val[0]);
    data->vertexSkinCount = skinCount; memcpy(data->userArea, userArea, sizeof(u32) * static_cast<int>(userAreaSize >> 2));
    block->FlushMappedRange(0, GetUniformBlockSize()); block->Unmap();
}
namespace {
inline size_t GetAttrFormatSize(int format) {                             // in bytes
    if (format < 0x300) { return 1; }
    if (format < 0xb00) { return 2; }
    if (format < 0x1500) { return 4; }
    if (format < 0x1800) { return 8; }
    if (format < 0x1900) { return 12; }
    return 16;
}
}
// 0x1131da0 _ZN2nn3g3d8ShapeObj17CalculateKeyShapeEi
void ShapeObj::CalculateKeyShape(int bufferIndex) {
    if ((flag & Flag_BlendWeightChanged) == 0) { return; }
    AttrMask done = {}; const ResKeyShape* keyShapes = resource->keyShapes; const ResVertex* vertex = resource->vertex;
    for (int target = 0; target < ResKeyShape::AttrCount_Max; ++target) {
        const int baseIndex = keyShapes[0].targetAttrIndices[target] - 1; if (baseIndex < 0) { continue; }
        const ResVertexAttr* attr = &resource->vertex->attrs[baseIndex]; const int buffer = attr->bufferIndex; if (dynamicVertexBuffers[buffer] == nullptr) { continue; }
        gfx::detail::Buffer* dest = &dynamicVertexBuffers[buffer][bufferIndex]; void* data = dest->Map(); const gfx::detail::BufferInfo* info = &vertex->bufferInfos[buffer];
        if (!done.IsOn(buffer)) { dest->InvalidateMappedRange(0, info->size); done.Set(buffer); }
        const int format = attr->format; const ptrdiff_t stride = vertex->strides[buffer].stride; const ptrdiff_t offset = attr->offset;
        const u32 count = vertex->count; const size_t size = GetAttrFormatSize(format); u8* element = static_cast<u8*>(data) + offset;
        for (u32 i = 0; i < count; ++i) { memset(element, 0, size); element += stride; }
        for (int i = 0, count = resource->GetKeyShapeCount(); i < count; ++i) {
            const float weight = blendWeights[i]; if (fabsf(weight) < 0.001f) { continue; }
            const int index = resource->keyShapes[i].targetAttrIndices[target] - 1; if (index < 0) { continue; }
            const ResVertexAttr* keyAttr = &resource->vertex->attrs[index]; const int keyBuffer = keyAttr->bufferIndex; const gfx::detail::Buffer* source = vertex->buffers[keyBuffer]; const void* sourceData = source->Map();
            if (!done.IsOn(keyBuffer)) { source->InvalidateMappedRange(0, vertex->bufferInfos[keyBuffer].size); done.Set(keyBuffer); }
            BlendKeyShape(data, offset, stride, sourceData, keyAttr->offset, vertex->strides[keyBuffer].stride, format, weight, vertex->count); source->Unmap();
        }
        dest->FlushMappedRange(0, info->size); dest->Unmap();
    }
}
// 0x1132380 _ZN2nn3g3d8ShapeObj17CalculateBoundingEPKNS0_11SkeletonObjEi
void ShapeObj::CalculateBounding(const SkeletonObj* skeleton, int meshIndex) {
    if (bounding == nullptr) { return; }
    Sphere* world = &bounding[meshIndex * 2]; const Sphere* local = &bounding[meshIndex * 2 + 1]; const util::Matrix4x3fType* matrices = skeleton->worldMatrices;
    if (resource->GetVertexSkinCount() == 0) { world->TransformInline(*local, matrices[resource->boneIndex]); return; }
    const u16* bones = resource->skinBoneIndices; world->TransformInline(*local, matrices[bones[0]]);
    for (int i = 1, count = resource->skinBoneCount; i < count; ++i) { Sphere sphere; sphere.TransformInline(*local, matrices[bones[i]]); world->MergeInline(*world, sphere); }
}
namespace {
inline float32x4_t LoadFloat3(const float* p) { return vcombine_f32(vld1_f32(p), vreinterpret_f32_u64(vdup_n_u64(*reinterpret_cast<const u32*>(p + 2)))); }
}
// 0x11326b0 _ZN2nn3g3d8ShapeObj24CalculateSubMeshBoundingEPKNS0_11SkeletonObjEi
void ShapeObj::CalculateSubMeshBounding(const SkeletonObj* skeleton, int meshIndex) {
    if (subMeshBounding == nullptr || resource->GetVertexSkinCount() != 0) { return; }
    const u32 start = resource->GetSubMeshCount(meshIndex); const int count = resource->GetMesh(meshIndex)->subMeshCount; const util::Matrix4x3fType& matrix = skeleton->worldMatrices[resource->boneIndex]; const Bounding* boundings = resource->boundings; Aabb* world = &subMeshBounding[start]; const Bounding* local = &boundings[static_cast<int>(start + meshIndex)];
    for (int i = 0; i < count; ++i) {
        util::Vector3fType center, x, y, z; { const float32x4_t v = LoadFloat3(&local[i].center.x); const util::Matrix4x3fType m = matrix; center.v = vaddq_f32(m.v[3], util::TransformNormal(v, m)); }
        Set(&x, fabsf(vgetq_lane_f32(matrix.v[0], 0)), fabsf(vgetq_lane_f32(matrix.v[0], 1)), fabsf(vgetq_lane_f32(matrix.v[0], 2))); Set(&y, fabsf(vgetq_lane_f32(matrix.v[1], 0)), fabsf(vgetq_lane_f32(matrix.v[1], 1)), fabsf(vgetq_lane_f32(matrix.v[1], 2))); Set(&z, fabsf(vgetq_lane_f32(matrix.v[2], 0)), fabsf(vgetq_lane_f32(matrix.v[2], 1)), fabsf(vgetq_lane_f32(matrix.v[2], 2)));
        float32x4_t extent = vaddq_f32(vmulq_n_f32(x.v, local[i].extent.x), vmulq_n_f32(y.v, local[i].extent.y)); extent = vaddq_f32(extent, vmulq_n_f32(z.v, local[i].extent.z));
        world[i].min.v = vsubq_f32(center.v, extent); world[i].max.v = vaddq_f32(center.v, extent);
    }
}
// 0x11329a0 _ZNK2nn3g3d8ShapeObj23TestSubMeshIntersectionEPNS0_14CullingContextERKNS0_10ViewVolumeEi
bool ShapeObj::TestSubMeshIntersection(CullingContext* context, const ViewVolume& volume, int meshIndex) const {
    if (meshIndex >= resource->GetMeshCount()) { return false; }
    const u32 start = resource->GetSubMeshCount(meshIndex); const Aabb* boxes = &subMeshBounding[start]; const int count = resource->GetMesh(meshIndex)->subMeshCount; bool found = false;
    for (context->drawIndex = context->subMeshIndex; context->drawIndex < count; ++context->drawIndex) { if (volume.TestIntersectionInline(boxes[context->drawIndex])) { found = true; break; } }
    for (context->subMeshIndex = context->drawIndex + 1; context->subMeshIndex < count; ++context->subMeshIndex) { if (!volume.TestIntersectionInline(boxes[context->subMeshIndex])) { break; } }
    context->drawCount = context->subMeshIndex - context->drawIndex; return found;
}
} }
