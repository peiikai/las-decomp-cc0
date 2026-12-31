// nn::g3d: a model in use: its bones, shapes and materials in one block of memory. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Matrix.h"
#include "sdk/g3d_Bounding.h"
namespace nn { namespace g3d {
inline const Sphere* ShapeObj::GetBounding(int view) const { return bounding != nullptr ? &bounding[view * 2] : nullptr; }
namespace {
inline size_t GetVisibleSize(int count) { return util::AlignUp(static_cast<size_t>(count), 32) >> 3; }
inline size_t CalculateSize(SkeletonObj::InitializeArgument* argument) { argument->CalculateMemorySize(); return util::AlignUp(argument->layout.size, 16); }
inline size_t CalculateSize(ShapeObj::InitializeArgument* argument) { argument->CalculateMemorySize(); return util::AlignUp(argument->layout.size, 16); }
inline size_t CalculateSize(MaterialObj::InitializeArgument* argument) { argument->CalculateMemorySize(); return util::AlignUp(argument->layout.size, 8); }
}
// OPEN 0x1129730 _ZN2nn3g3d8ModelObj18InitializeArgument19CalculateMemorySizeEv: 14 words, registers x24 and x25 changed over
void ModelObj::InitializeArgument::CalculateMemorySize() {
    const ResModel* r = resource; const ResSkeleton* bones = r->skeleton; size_t skeletonSize = 0, shapeSize = 0, materialSize = 0;
    if (skeleton == nullptr) { SkeletonObj::InitializeArgument argument(bones); argument.bufferingCount = skeletonBufferingCount; skeletonSize = CalculateSize(&argument); }
    const int views = viewCount; const u16 shapeCount = r->GetShapeCount(), materialCount = r->GetMaterialCount(), boneCount = bones->GetBoneCount();
    for (size_t i = 0; i < shapeCount; ++i) {
        const ResShape* shape = r->GetShape(i); ShapeObj::InitializeArgument argument(shape); argument.bufferingCount = shapeBufferingCount; const int boneIndex = shape->boneIndex; const ResBone& bone = bones->bones[boneIndex]; const u32 mode = bone.flag & (7 << 16); argument.isViewDependent = mode != 0; argument.viewCount = views; argument.isBoundingEnabled = isBoundingEnabled; argument.userAreaSize = shapeUserAreaSize;
        shapeSize += CalculateSize(&argument);
    }
    for (size_t i = 0; i < materialCount; ++i) { MaterialObj::InitializeArgument argument(r->GetMaterial(i)); argument.bufferingCount = materialBufferingCount; materialSize += CalculateSize(&argument); }
    skeletonBlock.alignment = 8; skeletonBlock.bias = 0; skeletonBlock.offset = -1; shapeBlock.alignment = 8; shapeBlock.bias = 0; shapeBlock.offset = -1; materialBlock.alignment = 8; materialBlock.bias = 0; materialBlock.offset = -1; skeletonObjBlock.alignment = 8; skeletonObjBlock.bias = 0; skeletonObjBlock.offset = -1; shapeObjBlock.alignment = 8; shapeObjBlock.bias = 0; shapeObjBlock.offset = -1; materialObjBlock.alignment = 8; materialObjBlock.bias = 0; materialObjBlock.offset = -1; boneVisibleBlock.alignment = 8; boneVisibleBlock.bias = 0; boneVisibleBlock.offset = -1; materialVisibleBlock.alignment = 8; materialVisibleBlock.bias = 0; materialVisibleBlock.offset = -1; boundingBlock.size = 0; boundingBlock.alignment = 8; boundingBlock.bias = 0; boundingBlock.offset = -1; skeletonBlock.alignment = 16; skeletonBlock.size = skeletonSize; shapeBlock.alignment = 16; shapeBlock.size = shapeSize; materialBlock.alignment = 8; materialBlock.size = materialSize; skeletonObjBlock.size = sizeof(SkeletonObj); shapeObjBlock.size = sizeof(ShapeObj) * shapeCount; materialObjBlock.size = sizeof(MaterialObj) * materialCount; boneVisibleBlock.size = GetVisibleSize(boneCount); materialVisibleBlock.alignment = 8; materialVisibleBlock.size = GetVisibleSize(materialCount); boundingBlock.alignment = 16; size_t boundingSize = 0; if (isBoundingEnabled) { boundingSize = sizeof(Sphere) * boundingCount; } boundingBlock.size = boundingSize;
    layout.Initialize(); layout.Append(&skeletonBlock); layout.Append(&shapeBlock); layout.Append(&materialBlock); layout.Append(&skeletonObjBlock); layout.Append(&shapeObjBlock); layout.Append(&materialObjBlock); layout.Append(&boneVisibleBlock); layout.Append(&materialVisibleBlock); layout.Append(&boundingBlock);
}
// 0x1129b00 _ZN2nn3g3d8ModelObj10InitializeERKNS1_18InitializeArgumentEPvm
bool ModelObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    const ResModel* r = argument.resource; const ResSkeleton* bones = r->skeleton; const int shapeTotal = r->GetShapeCount(), materialTotal = r->GetMaterialCount(), views = argument.viewCount;
    resource = r; boneVisible = argument.boneVisibleBlock.Get<u32>(buffer); materialVisible = argument.materialVisibleBlock.Get<u32>(buffer); viewCount = static_cast<u8>(views); flag = 0; shapeCount = static_cast<u16>(shapeTotal); materialCount = static_cast<u16>(materialTotal); skeleton = nullptr;
    shapes = argument.shapeObjBlock.Get<ShapeObj>(buffer); materials = argument.materialObjBlock.Get<MaterialObj>(buffer); bounding = argument.boundingBlock.Get<Sphere>(buffer); userPtr = nullptr; memory = buffer; memoryPool = nullptr; memoryOffset = 0; boundingCount = argument.boundingCount;
    if (argument.skeleton != nullptr) { skeleton = argument.skeleton; }
    else {
        SkeletonObj::InitializeArgument skeletonArgument(bones); skeletonArgument.bufferingCount = argument.skeletonBufferingCount; skeletonArgument.CalculateMemorySize(); const size_t size = skeletonArgument.layout.size;
        void* object = argument.skeletonObjBlock.Get(buffer); void* skeletonMemory = argument.skeletonBlock.Get(buffer); skeleton = new (object) SkeletonObj(); skeleton->Initialize(skeletonArgument, skeletonMemory, size);
    }
    u8* shapeMemory = argument.shapeBlock.Get<u8>(buffer); int hasViewDependent = 0;
    for (int i = 0; i < shapeTotal; ++i) {
        const ResShape* shape = r->GetShape(i); ShapeObj::InitializeArgument shapeArgument(shape); shapeArgument.bufferingCount = argument.shapeBufferingCount; const int boneIndex = shape->boneIndex; const ResBone& bone = bones->bones[boneIndex]; const u32 mode = bone.flag & (7 << 16); const bool isBillboard = mode != 0; if (isBillboard) { hasViewDependent = 1; } shapeArgument.isViewDependent = isBillboard;
        shapeArgument.viewCount = views; shapeArgument.isBoundingEnabled = argument.isBoundingEnabled; shapeArgument.userAreaSize = argument.shapeUserAreaSize; const size_t size = CalculateSize(&shapeArgument);
        ShapeObj* object = new (&shapes[i]) ShapeObj(); object->Initialize(shapeArgument, shapeMemory, size); shapeMemory += size;
    }
    hasViewDependentShape = hasViewDependent; u8* materialMemory = argument.materialBlock.Get<u8>(buffer);
    for (int i = 0; i < materialTotal; ++i) {
        MaterialObj::InitializeArgument materialArgument(r->GetMaterial(i)); materialArgument.bufferingCount = argument.materialBufferingCount; const size_t size = CalculateSize(&materialArgument);
        MaterialObj* object = new (&materials[i]) MaterialObj(); object->Initialize(materialArgument, materialMemory, size); materialMemory += size;
    }
    for (int i = 0, count = skeleton->GetBoneCount(); i < count; ++i) { SetBoneVisible(i, (skeleton->GetBone(i)->flag & 1) != 0); }
    for (size_t i = 0, count = materialCount; i < count; ++i) { SetMaterialVisible(i, (materials[i].resource->flag & 1) != 0); }
    if (bounding != nullptr) { memset(&bounding[0], 0, sizeof(Sphere)); }
    return true;
}
// 0x112a0d0 _ZNK2nn3g3d8ModelObj23GetBlockBufferAlignmentEPNS_3gfx6detail6DeviceE
size_t ModelObj::GetBlockBufferAlignment(gfx::detail::Device* device) const {
    size_t alignment = 1; if (skeleton != nullptr && !skeleton->IsBlockBufferValid()) { const size_t a = skeleton->GetBlockBufferAlignment(device); alignment = alignment < a ? a : alignment; }
    for (int i = 0; i < shapeCount; ++i) { const ShapeObj* shape = &shapes[i]; if (shape->IsBlockBufferValid()) { continue; } const size_t a = shape->GetBlockBufferAlignment(device); alignment = alignment < a ? a : alignment; }
    for (int i = 0; i < materialCount; ++i) { const MaterialObj* material = &materials[i]; if (material->IsBlockBufferValid()) { continue; } const size_t a = material->GetBlockBufferAlignment(device); alignment = alignment < a ? a : alignment; }
    return alignment;
}
// 0x112a1c0 _ZNK2nn3g3d8ModelObj24CalculateBlockBufferSizeEPNS_3gfx6detail6DeviceE
size_t ModelObj::CalculateBlockBufferSize(gfx::detail::Device* device) const {
    size_t size = 0; if (skeleton != nullptr && !skeleton->IsBlockBufferValid()) { size = skeleton->CalculateBlockBufferSize(device); }
    for (int i = 0; i < shapeCount; ++i) { const ShapeObj* shape = &shapes[i]; if (shape->IsBlockBufferValid()) { continue; } size = util::AlignUp(size, shape->GetBlockBufferAlignment(device)); size += shape->CalculateBlockBufferSize(device); }
    for (int i = 0; i < materialCount; ++i) { const MaterialObj* material = &materials[i]; if (material->IsBlockBufferValid()) { continue; } size = util::AlignUp(size, material->GetBlockBufferAlignment(device)); size += material->CalculateBlockBufferSize(device); }
    return size;
}
// 0x112a2e0 _ZN2nn3g3d8ModelObj16SetupBlockBufferEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolElm
bool ModelObj::SetupBlockBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size) {
    if (CalculateBlockBufferSize(device) > size) { return false; }
    memoryPool = pool; memoryOffset = offset; size_t position = 0; bool isDone = true;
    if (skeleton != nullptr && !skeleton->IsBlockBufferValid()) { position = skeleton->CalculateBlockBufferSize(device); isDone = skeleton->SetupBlockBuffer(device, pool, offset, position); }
    for (int i = 0; i < shapeCount; ++i) { ShapeObj* shape = &shapes[i]; if (shape->IsBlockBufferValid()) { continue; } position = util::AlignUp(position, shape->GetBlockBufferAlignment(device)); const size_t own = shape->CalculateBlockBufferSize(device); isDone &= shape->SetupBlockBuffer(device, pool, offset + position, own); position += own; }
    for (int i = 0; i < materialCount; ++i) { if (materials[i].IsBlockBufferValid()) { continue; } position = util::AlignUp(position, materials[i].GetBlockBufferAlignment(device)); const size_t own = materials[i].CalculateBlockBufferSize(device); isDone &= materials[i].SetupBlockBuffer(device, pool, offset + position, own); position += own; }
    if (!isDone) { return false; }
    flag |= Flag_BlockBufferValid; return true;
}
// 0x112a4b0 _ZN2nn3g3d8ModelObj18CleanupBlockBufferEPNS_3gfx6detail6DeviceE
void ModelObj::CleanupBlockBuffer(gfx::detail::Device* device) {
    if (skeleton != nullptr && skeleton->IsBlockBufferValid()) { skeleton->CleanupBlockBuffer(device); }
    for (int i = 0; i < shapeCount; ++i) { ShapeObj* shape = &shapes[i]; if (shape->IsBlockBufferValid()) { shape->CleanupBlockBuffer(device); } }
    for (int i = 0; i < materialCount; ++i) { MaterialObj* material = &materials[i]; if (material->IsBlockBufferValid()) { material->CleanupBlockBuffer(device); } }
    flag ^= Flag_BlockBufferValid; memoryPool = nullptr; memoryOffset = 0;
}
namespace {
inline void CopySphere(Sphere* out, const Sphere* sphere) {                // the high half of both registers first
    const u64* s = reinterpret_cast<const u64*>(sphere); u64* d = reinterpret_cast<u64*>(out); const u64 centerHigh = s[1]; d[3] = s[3]; d[1] = centerHigh; const u64 centerLow = s[0]; d[2] = s[2]; d[0] = centerLow;
}
inline const Sphere* CalculateShapeBounding(ShapeObj* shape, const SkeletonObj* skeleton, int viewIndex) {
    if (shape->resource->GetMeshCount() > viewIndex) { shape->CalculateBounding(skeleton, viewIndex); return shape->GetBounding(viewIndex); }
    shape->CalculateBounding(skeleton, 0); return shape->GetBounding(0);
}
}
// 0x112a590 _ZN2nn3g3d8ModelObj17CalculateBoundingEi
void ModelObj::CalculateBounding(int viewIndex) {
    if (bounding == nullptr || shapeCount == 0) { return; }
    Sphere* sphere = &bounding[viewIndex]; const Sphere* first = CalculateShapeBounding(&shapes[0], skeleton, viewIndex); CopySphere(sphere, first);
    for (int i = 1, count = shapeCount; i < count; ++i) { sphere->Merge(*sphere, *CalculateShapeBounding(&shapes[i], skeleton, viewIndex)); }
}
// 0x112a6d0 _ZN2nn3g3d8ModelObj13CalculateViewEiRKNS_4util14Matrix4x3fTypeEi
void ModelObj::CalculateView(int viewIndex, const util::Matrix4x3fType& view, int bufferIndex) {
    if (!hasViewDependentShape) { return; }
    util::Matrix4x3fType billboard, world; int lastBone = -1; const util::Matrix4x3fType* worlds = skeleton->GetWorldMatrices();
    for (int i = 0; i < shapeCount; ++i) {
        ShapeObj* shape = &shapes[i]; if (!((shape->resource->GetVertexSkinCount() == 0 || isSkinViewDependent) && shape->IsViewDependent())) { continue; }
        const int boneIndex = shape->resource->boneIndex; const ResBone* bone = skeleton->GetBone(boneIndex);
        if ((bone->flag & 0x70000) == 0) { shape->CalculateShape(viewIndex, worlds[boneIndex], bufferIndex); continue; }
        const int parent = bone->billboardIndex;
        if (parent != 0xffff) { if (lastBone != parent) { skeleton->CalculateBillboardMatrix(&billboard, view, parent, false); lastBone = parent; } util::MatrixMultiply(&world, worlds[boneIndex], billboard); shape->CalculateShape(viewIndex, world, bufferIndex); }
        else { if (lastBone != boneIndex) { skeleton->CalculateBillboardMatrix(&billboard, view, boneIndex, true); lastBone = boneIndex; } shape->CalculateShape(viewIndex, billboard, bufferIndex); }
    }
}
// 0x112a870 _ZN2nn3g3d8ModelObj14CalculateShapeEi
void ModelObj::CalculateShape(int bufferIndex) {
    const util::Matrix4x3fType* worlds = shapeCount > 0 ? skeleton->GetWorldMatrices() : nullptr;
    for (int i = 0; i < shapeCount; ++i) {
        ShapeObj* shape = &shapes[i]; if ((shape->resource->GetVertexSkinCount() == 0 || isSkinViewDependent) && !shape->IsViewDependent()) { shape->CalculateShape(0, worlds[shape->resource->boneIndex], bufferIndex); }
        if ((shape->flag & ShapeObj::Flag_KeyShapeMask) == ShapeObj::Flag_KeyShapeMask) { shape->CalculateKeyShape(bufferIndex); }
    }
}
} }
