// nn::g3d: the bones of a model that is in use: local and world matrices and the uniform blocks with them. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Matrix.h"
namespace nn {
namespace gfx { namespace util { void SetBufferDebugLabel(detail::Buffer* buffer, const char* label); } }        // 0x1148a70
namespace g3d {
namespace {
enum LocalFlag : u32 { LocalFlag_SegmentScaleCompensate = 1 << 23, LocalFlag_ScaleOne = 3 << 24, LocalFlag_RotateTranslateZero = 3 << 26, LocalFlag_WorldScaleOne = 3 << 28, LocalFlag_OwnMask = 0xfffffff, LocalFlag_WorldMask = 0xf0000000, LocalFlag_WorldShift = 4 };
inline bool IsAllOn(u32 flag, u32 mask) { return (flag & mask) == mask; }
inline u32 CombineFlag(u32 flag, u32 parent) { return (flag & LocalFlag_OwnMask) | (parent & flag << LocalFlag_WorldShift & LocalFlag_WorldMask); }
inline void SetWorldMatrix(util::Matrix4x3fType* out, u32 flag, const LocalMatrix& local, const util::Matrix4x3fType& parent) { if (IsAllOn(flag, LocalFlag_RotateTranslateZero)) { *out = parent; } else { util::MatrixMultiply(out, local.matrix, parent); } }
// How the scale of a bone goes on to its children.
struct CalculateWorldBase {
    static void SetRoot(LocalMatrix* local, util::Matrix4x3fType* world, util::Vector3fType*, const util::Matrix4x3fType& base) { SetWorldMatrix(&world[0], local[0].flag, local[0], base); local[0].flag = CombineFlag(local[0].flag, LocalFlag_WorldScaleOne); }
    static void ScaleAll(LocalMatrix* local, util::Matrix4x3fType* world, util::Vector3fType*, int count) { for (int i = 0; i < count; ++i) { if (!IsAllOn(local[i].flag, LocalFlag_ScaleOne)) { util::MatrixScaleBases(&world[i], world[i], local[i].scale); } } }
    static util::Vector3fType* GetScale(LocalMatrix* local, util::Vector3fType*, int i) { return &local[i].scale; }
};
template <int ScaleMode> struct CalculateWorldPolicy;
template <> struct CalculateWorldPolicy<0> : CalculateWorldBase {          // no bone has a scale
    __attribute__((always_inline)) static void SetBone(LocalMatrix* local, util::Matrix4x3fType* world, util::Vector3fType*, int index, int parent) {
        util::Matrix4x3fType* target = &world[index]; const util::Matrix4x3fType* source = &world[parent]; const u32 parentFlag = local[parent].flag, flag = local[index].flag; local[index].flag = CombineFlag(flag, parentFlag); SetWorldMatrix(target, flag, local[index], *source);
    }
    static void ScaleAll(LocalMatrix*, util::Matrix4x3fType*, util::Vector3fType*, int) {}
    static util::Vector3fType* GetScale(LocalMatrix*, util::Vector3fType*, int) { return nullptr; }
};
template <> struct CalculateWorldPolicy<1> : CalculateWorldBase {          // the scale of the parent changes everything below it
    __attribute__((always_inline)) static void SetBone(LocalMatrix* local, util::Matrix4x3fType* world, util::Vector3fType*, int index, int parent) {
        util::Matrix4x3fType* target = &world[index]; const util::Matrix4x3fType* source = &world[parent]; const u32 flag = local[index].flag, parentFlag = local[parent].flag; local[index].flag = CombineFlag(flag, parentFlag);
        if (IsAllOn(local[parent].flag, LocalFlag_ScaleOne)) { SetWorldMatrix(target, flag, local[index], *source); }
        else { util::MatrixScaleBases(target, *source, local[parent].scale); if (!IsAllOn(local[index].flag, LocalFlag_RotateTranslateZero)) { util::MatrixMultiply(target, local[index].matrix, *target); } }
    }
};
template <> struct CalculateWorldPolicy<2> : CalculateWorldBase {          // as Maya: a bone may leave out the scale of its parent
    __attribute__((always_inline)) static void SetBone(LocalMatrix* local, util::Matrix4x3fType* world, util::Vector3fType*, int index, int parent) {
        util::Matrix4x3fType* target = &world[index]; const util::Matrix4x3fType* source = &world[parent]; LocalMatrix* own = &local[index]; const LocalMatrix* above = &local[parent]; const u32 parentFlag = above->flag, flag = own->flag; own->flag = CombineFlag(flag, parentFlag);
        if (IsAllOn(flag, LocalFlag_RotateTranslateZero)) {
            if ((flag & LocalFlag_SegmentScaleCompensate) || IsAllOn(local[parent].flag, LocalFlag_ScaleOne)) { *target = *source; } else { util::MatrixScaleBases(target, *source, local[parent].scale); }
        } else if (IsAllOn(local[parent].flag, LocalFlag_ScaleOne)) { util::MatrixMultiply(target, local[index].matrix, *source); }
        else if (flag & LocalFlag_SegmentScaleCompensate) { *target = local[index].matrix; target->v[3] = vmulq_f32(target->v[3], local[parent].scale.v); util::MatrixMultiply(target, *target, *source); }
        else { util::MatrixScaleBases(target, *source, local[parent].scale); util::MatrixMultiply(target, local[index].matrix, *target); }
    }
};
template <> struct CalculateWorldPolicy<3> : CalculateWorldBase {          // as Softimage: the scales are multiplied by themselves
    static void SetRoot(LocalMatrix* local, util::Matrix4x3fType* world, util::Vector3fType* scales, const util::Matrix4x3fType& base) {
        SetWorldMatrix(&world[0], local[0].flag, local[0], base); const u32 flag = local[0].flag; local[0].flag = CombineFlag(flag, LocalFlag_WorldScaleOne);
        if (IsAllOn(flag, LocalFlag_ScaleOne)) { util::VectorSet(&scales[0], 1.0f, 1.0f, 1.0f); } else { scales[0] = local[0].scale; }
    }
    __attribute__((always_inline)) static void SetBone(LocalMatrix* local, util::Matrix4x3fType* world, util::Vector3fType* scales, int index, int parent) {
        util::Vector3fType* targetScale = &scales[index]; util::Matrix4x3fType* target = &world[index]; const util::Vector3fType* sourceScale = &scales[parent]; const util::Matrix4x3fType* source = &world[parent];
        LocalMatrix* own = &local[index]; const LocalMatrix* above = &local[parent]; const u32 parentFlag = above->flag, flag = own->flag; own->flag = CombineFlag(flag, parentFlag);
        if (IsAllOn(flag, LocalFlag_RotateTranslateZero)) { *target = *source; }
        else if (IsAllOn(local[parent].flag, LocalFlag_WorldScaleOne)) { util::MatrixMultiply(target, local[index].matrix, *source); }
        else { *target = local[index].matrix; target->v[3] = vmulq_f32(target->v[3], local[parent].scale.v); util::MatrixMultiply(target, *target, *source); }
        if (IsAllOn(local[index].flag, LocalFlag_ScaleOne)) { *targetScale = *sourceScale; } else { util::VectorMultiply(targetScale, *sourceScale, local[index].scale); }
    }
    static void ScaleAll(LocalMatrix* local, util::Matrix4x3fType* world, util::Vector3fType* scales, int count) { for (int i = 0; i < count; ++i) { if (!IsAllOn(local[i].flag, LocalFlag_WorldScaleOne)) { util::MatrixScaleBases(&world[i], world[i], scales[i]); } } }
    static util::Vector3fType* GetScale(LocalMatrix*, util::Vector3fType* scales, int i) { return &scales[i]; }
};
}
template <int ScaleMode> void SkeletonObj::CalculateWorldImpl(const util::Matrix4x3fType& base) {
    typedef CalculateWorldPolicy<ScaleMode> Policy; const int count = boneCount; LocalMatrix* local = localMatrices; util::Matrix4x3fType* world = worldMatrices; util::Vector3fType* scale = scales;
    Policy::SetRoot(local, world, scale, base); for (int i = 1; i < count; ++i) { const ResBone* bone = &bones[i]; Policy::SetBone(local, world, scale, bone->index, bone->parentIndex); }
    Policy::ScaleAll(local, world, scale, count);
}
template <int ScaleMode> void SkeletonObj::CalculateWorldWithCallbackImpl(const util::Matrix4x3fType& base) {
    typedef CalculateWorldPolicy<ScaleMode> Policy; const int count = boneCount; LocalMatrix* local = localMatrices; util::Matrix4x3fType* world = worldMatrices; util::Vector3fType* scale = scales;
    Policy::SetRoot(local, world, scale, base); int i = 0; const int targetBone = static_cast<u16>(callbackBone); CalculateWorldCallbackArg argument = { &i, targetBone };
    if (argument.targetBone == 0) { LocalMatrix* l = &localMatrices[0]; util::Matrix4x3fType* w = &worldMatrices[0]; util::Vector3fType* v = Policy::GetScale(local, scale, 0); LocalMatrix* m = l; CalculateWorldMatrixArg matrix = { w, v, m }; callback->Exec(argument, matrix); }
    for (++i; i < count; ++i) {
        const ResBone* bone = &bones[i]; Policy::SetBone(local, world, scale, bone->index, bone->parentIndex);
        if (argument.targetBone == i) { const int bone = argument.targetBone; LocalMatrix* l = localMatrices; util::Matrix4x3fType* w = &worldMatrices[bone]; util::Vector3fType* v = Policy::GetScale(local, scale, bone); LocalMatrix* m = &l[bone]; CalculateWorldMatrixArg matrix = { w, v, m }; callback->Exec(argument, matrix); }
    }
    Policy::ScaleAll(local, world, scale, count);
}
// 0x1138470 _ZN2nn3g3d11SkeletonObj18CalculateWorldImplILi0EEEvRKNS_4util14Matrix4x3fTypeE
template void SkeletonObj::CalculateWorldImpl<0>(const util::Matrix4x3fType& base);
// 0x1138630 _ZN2nn3g3d11SkeletonObj18CalculateWorldImplILi1EEEvRKNS_4util14Matrix4x3fTypeE
template void SkeletonObj::CalculateWorldImpl<1>(const util::Matrix4x3fType& base);
// OPEN 0x1138900 _ZN2nn3g3d11SkeletonObj18CalculateWorldImplILi2EEEvRKNS_4util14Matrix4x3fTypeE: 15 lines, registers of the parent flag and a loop end that the original has twice
template void SkeletonObj::CalculateWorldImpl<2>(const util::Matrix4x3fType& base);
// OPEN 0x1138c90 _ZN2nn3g3d11SkeletonObj18CalculateWorldImplILi3EEEvRKNS_4util14Matrix4x3fTypeE: 4 words, order of two instructions
template void SkeletonObj::CalculateWorldImpl<3>(const util::Matrix4x3fType& base);
// 0x1138fe0 _ZN2nn3g3d11SkeletonObj30CalculateWorldWithCallbackImplILi0EEEvRKNS_4util14Matrix4x3fTypeE
template void SkeletonObj::CalculateWorldWithCallbackImpl<0>(const util::Matrix4x3fType& base);
// 0x1139270 _ZN2nn3g3d11SkeletonObj30CalculateWorldWithCallbackImplILi1EEEvRKNS_4util14Matrix4x3fTypeE
template void SkeletonObj::CalculateWorldWithCallbackImpl<1>(const util::Matrix4x3fType& base);
// OPEN 0x1139640 _ZN2nn3g3d11SkeletonObj30CalculateWorldWithCallbackImplILi2EEEvRKNS_4util14Matrix4x3fTypeE: 7 words, registers of the parent flag
template void SkeletonObj::CalculateWorldWithCallbackImpl<2>(const util::Matrix4x3fType& base);
// OPEN 0x1139a90 _ZN2nn3g3d11SkeletonObj30CalculateWorldWithCallbackImplILi3EEEvRKNS_4util14Matrix4x3fTypeE: 6 words, registers of the parent flag
template void SkeletonObj::CalculateWorldWithCallbackImpl<3>(const util::Matrix4x3fType& base);
void (SkeletonObj::* const SkeletonObj::s_CalculateWorld[])(const util::Matrix4x3fType& base) = { &SkeletonObj::CalculateWorldImpl<0>, &SkeletonObj::CalculateWorldImpl<1>, &SkeletonObj::CalculateWorldImpl<2>, &SkeletonObj::CalculateWorldImpl<3> };
void (SkeletonObj::* const SkeletonObj::s_CalculateWorldWithCallback[])(const util::Matrix4x3fType& base) = { &SkeletonObj::CalculateWorldWithCallbackImpl<0>, &SkeletonObj::CalculateWorldWithCallbackImpl<1>, &SkeletonObj::CalculateWorldWithCallbackImpl<2>, &SkeletonObj::CalculateWorldWithCallbackImpl<3> };
// 0x1139ea0 _ZN2nn3g3d11SkeletonObj18InitializeArgument19CalculateMemorySizeEv
void SkeletonObj::InitializeArgument::CalculateMemorySize() {
    const int buffers = bufferingCount; const ResSkeleton* r = resource; const int count = r->boneCount; const bool hasScale = (r->flag & Flag_ScaleMask) == Flag_ScaleMask; worldMatrixBlock.Initialize(); localMatrixBlock.Initialize(); scaleBlock.Initialize(); uniformBlockBlock.Initialize(); worldMatrixBlock.alignment = 16; worldMatrixBlock.size = sizeof(util::Matrix4x3fType) * count; localMatrixBlock.alignment = 16; localMatrixBlock.size = sizeof(LocalMatrix) * count; size_t scaleSize = 0; if (hasScale) { scaleBlock.alignment = 16; scaleBlock.bias = 0; scaleSize = sizeof(util::Vector3fType) * count; } scaleBlock.size = scaleSize; uniformBlockBlock.size = sizeof(gfx::detail::Buffer) * buffers;
    layout.Initialize(); layout.Append(&worldMatrixBlock); layout.Append(&localMatrixBlock); layout.Append(&scaleBlock); layout.Append(&uniformBlockBlock);
}
// 0x1139fa0 _ZN2nn3g3d11SkeletonObj10InitializeERKNS1_18InitializeArgumentEPvm
bool SkeletonObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    const ResSkeleton* r = argument.resource; resource = r; flag = static_cast<u16>(r->flag); bufferingCount = static_cast<u8>(argument.bufferingCount); bones = r->bones;
    originalLocalMatrices = localMatrices = argument.localMatrixBlock.Get<LocalMatrix>(buffer); originalWorldMatrices = worldMatrices = argument.worldMatrixBlock.Get<util::Matrix4x3fType>(buffer); scales = argument.scaleBlock.Get<util::Vector3fType>(buffer); uniformBlocks = argument.uniformBlockBlock.Get<gfx::detail::Buffer>(buffer);
    boneCount = r->boneCount; callbackBone = -1; callback = nullptr; uniformBlockSize = 0; userPtr = nullptr; memory = buffer; memoryPool = nullptr; memoryOffset = 0; ClearLocalMatrices(); return true;
}
// 0x113a0a0 _ZN2nn3g3d11SkeletonObj18ClearLocalMatricesEv
void SkeletonObj::ClearLocalMatrices() {
    LocalMatrix* matrices = localMatrices; const int count = resource->GetBoneCount();
    if (flag & Flag_RotateMask) {
        for (int i = 0; i < count; ++i) {
            const ResBone* bone = &resource->bones[i]; LocalMatrix* local = &matrices[i]; local->flag = bone->flag & Flag_LocalMask; local->scale.v = util::LoadFloat3(&bone->scale);
            const float32x4_t rotate = util::LoadFloat3(&bone->rotate), translate = util::LoadFloat3(&bone->translate); util::Matrix4x3fType matrix; util::MatrixFromEuler(matrix.v, rotate); matrix.v[3] = translate; local->matrix = matrix;
        }
    } else {
        for (int i = 0; i < count; ++i) {
            const ResBone* bone = &resource->bones[i]; LocalMatrix* local = &matrices[i]; local->flag = bone->flag & Flag_LocalMask; local->scale.v = util::LoadFloat3(&bone->scale);
            const float32x4_t rotate = vld1q_f32(&bone->rotate.x), translate = util::LoadFloat3(&bone->translate); util::Matrix4x3fType matrix; util::MatrixFromQuaternion(matrix.v, rotate); matrix.v[3] = translate; local->matrix = matrix;
        }
    }
}
// 0x113a510 _ZNK2nn3g3d11SkeletonObj23GetBlockBufferAlignmentEPNS_3gfx6detail6DeviceE
size_t SkeletonObj::GetBlockBufferAlignment(gfx::detail::Device* device) const { gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(GetUniformBlockSize()); info.GetAccess() = 0x50; return gfx::detail::Buffer::GetBufferAlignment(device, info); }
// 0x113a580 _ZNK2nn3g3d11SkeletonObj24CalculateBlockBufferSizeEPNS_3gfx6detail6DeviceE
size_t SkeletonObj::CalculateBlockBufferSize(gfx::detail::Device* device) const { return util::AlignUp(GetUniformBlockSize(), GetBlockBufferAlignment(device)) * bufferingCount; }
// 0x113a620 _ZN2nn3g3d11SkeletonObj20SetupBlockBufferImplEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolEl
void SkeletonObj::SetupBlockBufferImpl(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset) {
    uniformBlockSize = GetUniformBlockSize();
    for (int i = 0; i < bufferingCount; ++i) {
        gfx::detail::BufferInfo info; info.SetDefault(); info.SetSize(uniformBlockSize); info.GetAccess() = 0x50;
        gfx::detail::Buffer* block = &uniformBlocks[i]; new (block) gfx::detail::Buffer(); block->Initialize(device, info, pool, offset, uniformBlockSize); gfx::util::SetBufferDebugLabel(block, "g3d_SkeletonUniformBlock");
        offset += util::AlignUp(uniformBlockSize, GetBlockBufferAlignment(device));
    }
    flag |= Flag_BlockBufferValid;
}
// 0x113a760 _ZN2nn3g3d11SkeletonObj16SetupBlockBufferEPNS_3gfx6detail6DeviceEPNS3_10MemoryPoolElm
bool SkeletonObj::SetupBlockBuffer(gfx::detail::Device* device, gfx::detail::MemoryPool* pool, ptrdiff_t offset, size_t size) {
    const size_t required = CalculateBlockBufferSize(device); if (required > size) { return false; }
    if (required == 0) { return true; }
    memoryPool = pool; memoryOffset = offset; SetupBlockBufferImpl(device, pool, offset); return true;
}
// 0x113a850 _ZN2nn3g3d11SkeletonObj18CleanupBlockBufferEPNS_3gfx6detail6DeviceE
void SkeletonObj::CleanupBlockBuffer(gfx::detail::Device* device) {
    for (int i = 0; i < bufferingCount; ++i) { gfx::detail::Buffer* block = &uniformBlocks[i]; block->Finalize(device); block->~Buffer(); }
    flag &= ~Flag_BlockBufferValid; uniformBlockSize = 0; memoryPool = nullptr; memoryOffset = 0;
}
// 0x113acc0 _ZN2nn3g3d11SkeletonObj22CalculateWorldMatricesERKNS_4util14Matrix4x3fTypeE
void SkeletonObj::CalculateWorldMatrices(const util::Matrix4x3fType& base) {
    const u32 mode = flag >> Flag_ScaleShift & 3; if (callback != nullptr && callbackBone != -1) { (this->*s_CalculateWorldWithCallback[mode])(base); } else { (this->*s_CalculateWorld[mode])(base); }
}
// OPEN 0x113ad10 _ZN2nn3g3d11SkeletonObj17CalculateSkeletonEi: registers of the two loops
void SkeletonObj::CalculateSkeleton(int bufferIndex) {
    if (uniformBlockSize == 0) { return; }
    struct Rows { float v[12]; }; const s16* matrixToBone = resource->matrixToBone; const Rows* inverse = reinterpret_cast<const Rows*>(resource->inverseModelMatrices);
    Rows* rows = static_cast<Rows*>(uniformBlocks[bufferIndex].Map()); u32 i = 0;
    for (const u32 count = resource->smoothMatrixCount; i < count; ++i) { const int bone = matrixToBone[i]; Rows* dest = &rows[i]; const Rows* source = &inverse[i]; util::Matrix4x3fType matrix; util::MatrixLoad(&matrix, source->v); util::MatrixMultiply(&matrix, matrix, worldMatrices[bone]); util::MatrixStore(dest->v, matrix); }
    for (const u32 count = resource->smoothMatrixCount + resource->rigidMatrixCount; i < count; ++i) { Rows* dest = &rows[i]; const int bone = matrixToBone[i]; util::MatrixStore(dest->v, worldMatrices[bone]); }
    { const size_t size = uniformBlockSize; uniformBlocks[bufferIndex].FlushMappedRange(0, size); } uniformBlocks[bufferIndex].Unmap();
}
// OPEN 0x113a8e0 _ZNK2nn3g3d11SkeletonObj24CalculateBillboardMatrixEPNS_4util14Matrix4x3fTypeERKS3_ib: registers of the start and two load pairs
void SkeletonObj::CalculateBillboardMatrix(util::Matrix4x3fType* out, const util::Matrix4x3fType& view, int boneIndex, bool combinesWorld) const {
    const u32 kind = bones[boneIndex].flag & 0x70000; const util::Matrix4x3fType& world = worldMatrices[boneIndex]; util::Matrix4x3fType worldView; util::MatrixMultiply(&worldView, world, view);
    CalculateBillboard(kind, &worldView, view, world, localMatrices[boneIndex].matrix);
    util::Matrix4x3fType inverse; util::MatrixInverse(&inverse, view); util::MatrixMultiply(out, worldView, inverse);
    if (!combinesWorld) { util::MatrixInverse(&inverse, world); util::MatrixMultiply(out, inverse, *out); }
}
} }
