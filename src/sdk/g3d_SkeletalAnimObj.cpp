// nn::g3d: plays the animation of a skeleton. Names after nn::g3d as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Matrix.h"
#include <math.h>
namespace nn {
namespace util { extern const float FloatPi; }
namespace g3d {
void (SkeletonBlender::* const SkeletonBlender::s_Blend[])(const SkeletalAnimObj* anim, float weight) = { &SkeletonBlender::BlendImpl<0, false>, &SkeletonBlender::BlendImpl<1, false>, &SkeletonBlender::BlendImpl<0, true>, &SkeletonBlender::BlendImpl<1, true>, &SkeletonBlender::BlendWithCallbackImpl<0, false>, &SkeletonBlender::BlendWithCallbackImpl<1, false>, &SkeletonBlender::BlendWithCallbackImpl<0, true>, &SkeletonBlender::BlendWithCallbackImpl<1, true> };
void (SkeletonBlender::* const SkeletonBlender::s_BlendBone[])(BlendedBone* bones, const BoneAnimResult* result, int boneIndex, float weight) = { &SkeletonBlender::BlendBoneImpl<0, false>, &SkeletonBlender::BlendBoneImpl<1, false>, &SkeletonBlender::BlendBoneImpl<0, true>, &SkeletonBlender::BlendBoneImpl<1, true> };
void (SkeletonBlender::* const SkeletonBlender::s_ApplyTo[])(SkeletonObj* skeleton) = { &SkeletonBlender::ApplyToImpl<false, false>, &SkeletonBlender::ApplyToImpl<true, false>, &SkeletonBlender::ApplyToImpl<false, true>, &SkeletonBlender::ApplyToImpl<true, true> };
void (SkeletonBlender::* const SkeletonBlender::s_Convert[])() = { &SkeletonBlender::ConvertToQuaternion, &SkeletonBlender::ConvertToMatrix };
namespace {
// Mirrors a bone; which angles and which parts of the position change depends on the axis of the model and on the kind of the bone. Names are guesses.
enum MirrorBone { MirrorBone_Side = 0, MirrorBone_CenterX = 1 << 20, MirrorBone_CenterY = 2 << 20, MirrorBone_CenterZ = 3 << 20, MirrorBone_Reverse = 4 << 20, MirrorBone_Mask = 7 << 20 };
inline void NegateAll(util::Float3* v) { v->x = -v->x; v->y = -v->y; v->z = -v->z; }
// 0x1137d00 _ZN2nn3g3d12_GLOBAL__N_113MirrorXRotateEPNS0_14BoneAnimResultEj
void MirrorXRotate(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_CenterZ: r->rotate.x = r->rotate.x + util::FloatPi;
    case MirrorBone_Side: r->rotate.y = -r->rotate.y; r->rotate.z = -r->rotate.z; break;
    case MirrorBone_CenterX: case MirrorBone_CenterY: case MirrorBone_Reverse: break;
    }
}
// OPEN 0x1137d40 _ZN2nn3g3d12_GLOBAL__N_116MirrorXTranslateEPNS0_14BoneAnimResultEj: 2/18 words differ
void MirrorXTranslate(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_Side: r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterX: case MirrorBone_CenterY: break;
    case MirrorBone_CenterZ: r->translate.x = -r->translate.x; break;
    case MirrorBone_Reverse: NegateAll(&r->translate); break;
    }
}
// OPEN 0x1137d90 _ZN2nn3g3d12_GLOBAL__N_111MirrorXBothEPNS0_14BoneAnimResultEj: 13/34 words differ, size 132
void MirrorXBoth(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_Side: r->rotate.y = -r->rotate.y; r->rotate.z = -r->rotate.z; r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterZ: r->rotate.x = r->rotate.x + util::FloatPi; r->rotate.y = -r->rotate.y; r->rotate.z = -r->rotate.z; r->translate.x = -r->translate.x; break;
    case MirrorBone_Reverse: NegateAll(&r->translate); break;
    case MirrorBone_CenterX: case MirrorBone_CenterY: break;
    }
}
// 0x1137e20 _ZN2nn3g3d12_GLOBAL__N_113MirrorYRotateEPNS0_14BoneAnimResultEj
void MirrorYRotate(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_Side: r->rotate.y = -r->rotate.y; r->rotate.z = -r->rotate.z; break;
    case MirrorBone_CenterX: r->rotate.x = -r->rotate.x; r->rotate.z = util::FloatPi - r->rotate.z; break;
    case MirrorBone_CenterY: r->rotate.x = -r->rotate.x; r->rotate.z = -r->rotate.z; break;
    case MirrorBone_CenterZ: r->rotate.y = r->rotate.y + util::FloatPi; r->rotate.z = -r->rotate.z; break;
    case MirrorBone_Reverse: break;
    }
}
// OPEN 0x1137eb0 _ZN2nn3g3d12_GLOBAL__N_116MirrorYTranslateEPNS0_14BoneAnimResultEj: 2/22 words differ
void MirrorYTranslate(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_Side: r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterX: r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterY: r->translate.y = -r->translate.y; break;
    case MirrorBone_CenterZ: r->translate.y = -r->translate.y; break;
    case MirrorBone_Reverse: NegateAll(&r->translate); break;
    default: break;
    }
}
// OPEN 0x1137f10 _ZN2nn3g3d12_GLOBAL__N_111MirrorYBothEPNS0_14BoneAnimResultEj: 4/50 words differ
void MirrorYBoth(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_Side: r->rotate.y = -r->rotate.y; r->rotate.z = -r->rotate.z; r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterX: r->rotate.x = -r->rotate.x; r->rotate.z = util::FloatPi - r->rotate.z; r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterY: r->rotate.x = -r->rotate.x; r->rotate.z = -r->rotate.z; r->translate.y = -r->translate.y; break;
    case MirrorBone_CenterZ: r->rotate.y = r->rotate.y + util::FloatPi; r->rotate.z = -r->rotate.z; r->translate.y = -r->translate.y; break;
    case MirrorBone_Reverse: NegateAll(&r->translate); break;
    default: break;
    }
}
// OPEN 0x1137fe0 _ZN2nn3g3d12_GLOBAL__N_113MirrorZRotateEPNS0_14BoneAnimResultEj: 26/37 words differ, size 140
void MirrorZRotate(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_Side: r->rotate.y = -r->rotate.y; r->rotate.z = -r->rotate.z; break;
    case MirrorBone_CenterX: r->rotate.x = util::FloatPi - r->rotate.x; r->rotate.z = util::FloatPi - r->rotate.z; break;
    case MirrorBone_CenterY: r->rotate.x = -r->rotate.x; r->rotate.y = -r->rotate.y; break;
    case MirrorBone_CenterZ: r->rotate.z = r->rotate.z + util::FloatPi; break;
    case MirrorBone_Reverse: break;
    }
}
// 0x1138080 _ZN2nn3g3d12_GLOBAL__N_116MirrorZTranslateEPNS0_14BoneAnimResultEj
void MirrorZTranslate(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_Side: r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterX: r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterY: r->translate.z = -r->translate.z; break;
    case MirrorBone_CenterZ: r->translate.z = -r->translate.z; break;
    case MirrorBone_Reverse: NegateAll(&r->translate); break;
    default: break;
    }
}
// 0x11380d0 _ZN2nn3g3d12_GLOBAL__N_111MirrorZBothEPNS0_14BoneAnimResultEj
void MirrorZBoth(BoneAnimResult* r, u32 bone) {
    switch (bone) {
    case MirrorBone_Side: r->rotate.y = -r->rotate.y; r->rotate.z = -r->rotate.z; r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterX: r->rotate.x = util::FloatPi - r->rotate.x; r->rotate.z = util::FloatPi - r->rotate.z; r->translate.x = -r->translate.x; break;
    case MirrorBone_CenterY: r->rotate.x = -r->rotate.x; r->rotate.y = -r->rotate.y; r->translate.z = -r->translate.z; break;
    case MirrorBone_CenterZ: r->rotate.z = r->rotate.z + util::FloatPi; r->translate.z = -r->translate.z; break;
    case MirrorBone_Reverse: NegateAll(&r->translate); break;
    default: break;
    }
}
typedef void (*MirrorFunction)(BoneAnimResult*, u32);
const MirrorFunction s_MirrorFunctions[] = { MirrorXRotate, MirrorXTranslate, MirrorXBoth, MirrorYRotate, MirrorYTranslate, MirrorYBoth, MirrorZRotate, MirrorZTranslate, MirrorZBoth };      // 0x1c5df48
enum MirrorPart { MirrorPart_Rotate, MirrorPart_Translate, MirrorPart_Both, MirrorPart_Count };
inline void Mirror(BoneAnimResult* r, u32 flag, const ResBone* bone, const ResSkeleton* const& skeleton) {
    const u32 rotate = flag & 0x1e10, translate = flag & 0xe020;
    if (rotate == ResBoneAnim::Flag_BaseRotate) { const u32 kind = bone->flag & MirrorBone_Mask; if (translate == ResBoneAnim::Flag_BaseTranslate) { s_MirrorFunctions[skeleton->GetMirrorMode() * MirrorPart_Count + MirrorPart_Both](r, kind); } else { s_MirrorFunctions[skeleton->GetMirrorMode() * MirrorPart_Count + MirrorPart_Rotate](r, kind); } }
    else if (translate == ResBoneAnim::Flag_BaseTranslate) { const u32 kind = bone->flag & MirrorBone_Mask; s_MirrorFunctions[skeleton->GetMirrorMode() * MirrorPart_Count + MirrorPart_Translate](r, kind); }
}
inline const ResBone* BoneAt(const ResBone* bones, int i) { return &bones[i]; }
inline float Lane(const float32x4_t* v, int i) { return (*v)[i]; }
inline void RotateVector(util::Float3* v, const float32x4_t* quaternions, int i) {
    const float a = v->z * Lane(&quaternions[i], 1) + v->x * Lane(&quaternions[i], 3) - v->y * Lane(&quaternions[i], 2);
    const float b = v->x * Lane(&quaternions[i], 2) + v->y * Lane(&quaternions[i], 3) - v->z * Lane(&quaternions[i], 0);
    const float c = v->y * Lane(&quaternions[i], 0) + v->z * Lane(&quaternions[i], 3) - v->x * Lane(&quaternions[i], 1);
    const float d = v->z * Lane(&quaternions[i], 2) + (v->x * Lane(&quaternions[i], 0) + v->y * Lane(&quaternions[i], 1));
    { float t = c * Lane(&quaternions[i], 1) - b * Lane(&quaternions[i], 2); t = d * Lane(&quaternions[i], 0) + t; t = a * Lane(&quaternions[i], 3) + t; v->x = t; }
    { float t = a * Lane(&quaternions[i], 2) - c * Lane(&quaternions[i], 0); t = d * Lane(&quaternions[i], 1) + t; t = b * Lane(&quaternions[i], 3) + t; v->y = t; }
    { float t = b * Lane(&quaternions[i], 0) - a * Lane(&quaternions[i], 1); t = d * Lane(&quaternions[i], 2) + t; t = c * Lane(&quaternions[i], 3) + t; v->z = t; }
}
}  // namespace
namespace {
const float MinWeight = 0.001f;
}  // namespace
bool ToQuaternion(float32x4_t* quaternion, const BlendedBone* bone);        // 0x1138190
namespace {
struct Rotation { float32x4_t v[2]; };                                     // two axes of a matrix
#define MakeVector(x, y, z) vcombine_f32(float32x2_t{ x, y }, float32x2_t{ z, 0.0f })
inline float32x4_t LoadFloat3(const util::Float3& v) { return vcombine_f32(vld1_f32(&v.x), vcreate_f32(*reinterpret_cast<const u32*>(&v.z))); }
inline void QuaternionToRotation(Rotation* m, const util::Float4& q) {
    const float y2 = q.y + q.y, yy = q.y * y2, z2 = q.z + q.z, zz = q.z * z2, yz = y2 * q.z, x2 = q.x + q.x, xy = q.y * x2, xz = q.z * x2, xx = q.x * x2, w2 = q.w + q.w, zw = q.z * w2, yw = q.y * w2, xw = q.x * w2;
    m->v[0] = MakeVector(1.0f - yy - zz, xy - zw, xz + yw); m->v[1] = MakeVector(xy + zw, 1.0f - xx - zz, yz - xw);
}
}  // namespace
// 0x1132ca0 _ZN2nn3g3d15SkeletalAnimObj15ClearResultImplILb0ELb0EEEvPKNS0_11ResSkeletonE
template <> void SkeletalAnimObj::ClearResultImpl<false, false>(const ResSkeleton* skeleton) {
    BoneAnimResult* results = GetResult();
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        int bone = bindTable.GetTargetIndex(i); if (bone == AnimBindTable::NotBound) { continue; }
        const ResBoneAnim* anim = &boneAnims[i]; const ResBone* b = &skeleton->bones[bone]; anim->Initialize(&results[i], b);
    }
}
// 0x1132d40 _ZN2nn3g3d15SkeletalAnimObj15ClearResultImplILb0ELb1EEEvPKNS0_11ResSkeletonE
template <> void SkeletalAnimObj::ClearResultImpl<false, true>(const ResSkeleton* skeleton) {
    BoneAnimResult* results = GetResult();
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        int bone = bindTable.GetTargetIndex(i); if (bone == AnimBindTable::NotBound) { continue; }
        const ResBoneAnim* anim = &boneAnims[i]; const ResBone* b = &skeleton->bones[bone]; BoneAnimResult* r = &results[i]; anim->Initialize(r, b);
        if ((anim->flag & 0xe020) == ResBoneAnim::Flag_BaseTranslate) { RotateVector(&r->translate, retargetRotations, i); }
    }
}
// 0x1132ed0 _ZN2nn3g3d15SkeletalAnimObj15ClearResultImplILb1ELb0EEEvPKNS0_11ResSkeletonE
template <> void SkeletalAnimObj::ClearResultImpl<true, false>(const ResSkeleton* skeleton) {
    BoneAnimResult* results = GetResult();
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        int bone = bindTable.GetTargetIndex(i); if (bone == AnimBindTable::NotBound) { continue; }
        const ResBoneAnim* anim = &boneAnims[i]; const ResBone* bones = skeleton->bones; int mirror = skeletonResource->GetMirrorIndex(bone);
        if (mirror < 0) { anim->Initialize(&results[i], &bones[bone]); } else { const ResBone* b = &bones[mirror]; BoneAnimResult* r = &results[bindTable.GetAnimIndex(mirror)]; anim->Initialize(r, b); Mirror(r, anim->flag, b, skeletonResource); }
    }
}
// 0x1133080 _ZN2nn3g3d15SkeletalAnimObj15ClearResultImplILb1ELb1EEEvPKNS0_11ResSkeletonE
template <> void SkeletalAnimObj::ClearResultImpl<true, true>(const ResSkeleton* skeleton) {
    BoneAnimResult* results = GetResult();
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        int bone = bindTable.GetTargetIndex(i); if (bone == AnimBindTable::NotBound) { continue; }
        const ResBoneAnim* anim = &boneAnims[i]; const ResBone* bones = skeleton->bones; int mirror = skeletonResource->GetMirrorIndex(bone);
        BoneAnimResult* r = &results[i]; const ResBone* b = BoneAt(bones, bone); if (mirror >= 0) { r = &results[bindTable.GetAnimIndex(mirror)]; b = BoneAt(bones, mirror); }
        anim->Initialize(r, b);
        if ((anim->flag & 0xe020) == ResBoneAnim::Flag_BaseTranslate) { RotateVector(&r->translate, retargetRotations, i); }
        if (mirror >= 0) { Mirror(r, anim->flag, b, skeletonResource); }
    }
}
// 0x1133300 _ZN2nn3g3d15SkeletalAnimObj13CalculateImplILb0ELb0EEEvv
template <> void SkeletalAnimObj::CalculateImpl<false, false>() {
    float frame = frameCtrl->GetFrame(); BoneAnimResult* results = GetResult();
    if (context.IsCacheValid()) {
        for (int i = 0, curve = 0, count = bindTable.GetAnimCount(); i < count; ++i) { const ResBoneAnim* anim = &boneAnims[i]; int begin = curve; curve += anim->GetCurveCount(); if (!bindTable.IsCalculationEnabled(i)) { continue; } anim->Evaluate(&results[i], frame, &context.caches[begin]); }
    } else {
        for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) { if (!bindTable.IsCalculationEnabled(i)) { continue; } const ResBoneAnim* anim = &boneAnims[i]; anim->Evaluate(&results[i], frame); }
    }
}
namespace {
enum { Flag_CurveRotate = 0x1e00, Flag_CurveTranslate = 0xe000 };         // which parts have curves
inline void SetBaseTranslate(util::Float3* translate, const ResBoneAnim* anim) { *translate = *reinterpret_cast<const util::Float3*>(anim->baseValues + anim->beginBaseTranslate); }
inline void SetBaseRotate(util::Float4* v, const ResBoneAnim* anim) { util::Float3* rotate = reinterpret_cast<util::Float3*>(v); const float* base = anim->baseValues; if (anim->flag & ResBoneAnim::Flag_BaseScale) { *rotate = *reinterpret_cast<const util::Float3*>(base + 3); } else { *rotate = *reinterpret_cast<const util::Float3*>(base); } }
inline u32 GetMirrorKind(const ResSkeleton* skeleton, int bone) { return skeleton->bones[bone].flag & MirrorBone_Mask; }
}  // namespace
// 0x1133420 _ZN2nn3g3d15SkeletalAnimObj13CalculateImplILb0ELb1EEEvv
template <> void SkeletalAnimObj::CalculateImpl<false, true>() {
    float frame = frameCtrl->GetFrame(); BoneAnimResult* results = GetResult();
    if (context.IsCacheValid()) {
        for (int i = 0, curve = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
            const ResBoneAnim* anim = &boneAnims[i]; int begin = curve; curve += anim->GetCurveCount(); if (!bindTable.IsCalculationEnabled(i)) { continue; }
            BoneAnimResult* r = &results[i];
            if (anim->flag & Flag_CurveTranslate) { SetBaseTranslate(&r->translate, anim); anim->Evaluate(r, frame, &context.caches[begin]); RotateVector(&r->translate, retargetRotations, i); } else { anim->Evaluate(r, frame, &context.caches[begin]); }
        }
    } else {
        for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
            if (!bindTable.IsCalculationEnabled(i)) { continue; } const ResBoneAnim* anim = &boneAnims[i]; BoneAnimResult* r = &results[i];
            if (anim->flag & Flag_CurveTranslate) { SetBaseTranslate(&r->translate, anim); anim->Evaluate(r, frame); RotateVector(&r->translate, retargetRotations, i); } else { anim->Evaluate(r, frame); }
        }
    }
}
template <typename EvaluateFunction> inline void EvaluateMirrored(BoneAnimResult* r, const ResBoneAnim* anim, const ResSkeleton* const& skeletonResource, int mirror, EvaluateFunction evaluate) {
    if (mirror >= 0) {
        const u32 flags = anim->flag, translate = flags & Flag_CurveTranslate, rotate = flags & Flag_CurveRotate;
        if (translate && rotate) { if (GetMirrorKind(skeletonResource, mirror) != MirrorBone_Reverse) { SetBaseRotate(&r->rotate, anim); } SetBaseTranslate(&r->translate, anim); evaluate(); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Both](r, kind); }
        else if (rotate) { if (GetMirrorKind(skeletonResource, mirror) != MirrorBone_Reverse) { SetBaseRotate(&r->rotate, anim); } evaluate(); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Rotate](r, kind); }
        else if (translate) { SetBaseTranslate(&r->translate, anim); evaluate(); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Translate](r, kind); }
        else { evaluate(); }
    } else { evaluate(); }
}
// 0x1133750 _ZN2nn3g3d15SkeletalAnimObj13CalculateImplILb1ELb0EEEvv
template <> void SkeletalAnimObj::CalculateImpl<true, false>() {
    float frame = frameCtrl->GetFrame(); BoneAnimResult* results = GetResult();
    if (context.IsCacheValid()) {
        for (int i = 0, curve = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
            const ResBoneAnim* anim = &boneAnims[i]; int begin = curve; curve += anim->GetCurveCount();
            int bone = bindTable.GetTargetIndex(i), mirror = bone == AnimBindTable::NotBound ? -1 : skeletonResource->GetMirrorIndex(bone), index = mirror < 0 ? i : bindTable.GetAnimIndex(mirror);
            if (!bindTable.IsCalculationEnabled(index)) { continue; } BoneAnimResult* r = &results[index];
            EvaluateMirrored(r, anim, skeletonResource, mirror, [&]() { anim->Evaluate(r, frame, &context.caches[begin]); });
        }
    } else {
        for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
            const ResBoneAnim* anim = &boneAnims[i];
            int mirror = -1, index = i; int bone = bindTable.GetTargetIndex(i); if (bone != AnimBindTable::NotBound) { mirror = skeletonResource->GetMirrorIndex(bone); if (mirror >= 0) { index = bindTable.GetAnimIndex(mirror); } }
            if (!bindTable.IsCalculationEnabled(index)) { continue; } BoneAnimResult* r = &results[index];
            if (mirror >= 0) {
                const u32 flags = anim->flag, translate = flags & Flag_CurveTranslate, rotate = flags & Flag_CurveRotate;
                if (translate && rotate) { if (GetMirrorKind(skeletonResource, mirror) != MirrorBone_Reverse) { SetBaseRotate(&r->rotate, anim); } SetBaseTranslate(&r->translate, anim); anim->Evaluate(r, frame); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Both](r, kind); }
                else if (rotate) { if (GetMirrorKind(skeletonResource, mirror) != MirrorBone_Reverse) { SetBaseRotate(&r->rotate, anim); } anim->Evaluate(r, frame); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Rotate](r, kind); }
                else if (translate) { SetBaseTranslate(&r->translate, anim); anim->Evaluate(r, frame); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Translate](r, kind); }
                else { anim->Evaluate(r, frame); }
            } else { anim->Evaluate(r, frame); }
        }
    }
}
template <typename EvaluateFunction> inline void EvaluateMirroredRetargeted(BoneAnimResult* r, const ResBoneAnim* anim, float32x4_t* const& retargetRotations, int i, const ResSkeleton* const& skeletonResource, int mirror, EvaluateFunction evaluate) {
    const u32 flags = anim->flag, translate = flags & Flag_CurveTranslate;
    if (mirror >= 0) {
        const u32 rotate = flags & Flag_CurveRotate;
        if (rotate && translate) { if (GetMirrorKind(skeletonResource, mirror) != MirrorBone_Reverse) { SetBaseRotate(&r->rotate, anim); } SetBaseTranslate(&r->translate, anim); evaluate(); RotateVector(&r->translate, retargetRotations, i); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Both](r, kind); }
        else if (rotate) { if (GetMirrorKind(skeletonResource, mirror) != MirrorBone_Reverse) { SetBaseRotate(&r->rotate, anim); } evaluate(); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Rotate](r, kind); }
        else if (translate) { SetBaseTranslate(&r->translate, anim); evaluate(); RotateVector(&r->translate, retargetRotations, i); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Translate](r, kind); }
        else { evaluate(); }
    } else if (translate) { SetBaseTranslate(&r->translate, anim); evaluate(); RotateVector(&r->translate, retargetRotations, i); } else { evaluate(); }
}
// 0x1133d90 _ZN2nn3g3d15SkeletalAnimObj13CalculateImplILb1ELb1EEEvv
template <> void SkeletalAnimObj::CalculateImpl<true, true>() {
    float frame = frameCtrl->GetFrame(); BoneAnimResult* results = GetResult();
    if (context.IsCacheValid()) {
        for (int i = 0, curve = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
            const ResBoneAnim* anim = &boneAnims[i]; int begin = curve; curve += anim->GetCurveCount();
            int bone = bindTable.GetTargetIndex(i), mirror = bone == AnimBindTable::NotBound ? -1 : skeletonResource->GetMirrorIndex(bone), index = mirror < 0 ? i : bindTable.GetAnimIndex(mirror);
            if (!bindTable.IsCalculationEnabled(index)) { continue; } BoneAnimResult* r = &results[index];
            EvaluateMirroredRetargeted(r, anim, retargetRotations, i, skeletonResource, mirror, [&]() { anim->Evaluate(r, frame, &context.caches[begin]); });
        }
    } else {
        for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
            const ResBoneAnim* anim = &boneAnims[i];
            int mirror = -1, index = i; int bone = bindTable.GetTargetIndex(i); if (bone != AnimBindTable::NotBound) { mirror = skeletonResource->GetMirrorIndex(bone); if (mirror >= 0) { index = bindTable.GetAnimIndex(mirror); } }
            if (!bindTable.IsCalculationEnabled(index)) { continue; } BoneAnimResult* r = &results[index];
            const u32 flags = anim->flag, translate = flags & Flag_CurveTranslate;
            if (mirror >= 0) {
                const u32 rotate = flags & Flag_CurveRotate;
                if (rotate && translate) { if (GetMirrorKind(skeletonResource, mirror) != MirrorBone_Reverse) { SetBaseRotate(&r->rotate, anim); } SetBaseTranslate(&r->translate, anim); anim->Evaluate(r, frame); RotateVector(&r->translate, retargetRotations, i); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Both](r, kind); }
                else if (rotate) { if (GetMirrorKind(skeletonResource, mirror) != MirrorBone_Reverse) { SetBaseRotate(&r->rotate, anim); } anim->Evaluate(r, frame); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Rotate](r, kind); }
                else if (translate) { SetBaseTranslate(&r->translate, anim); anim->Evaluate(r, frame); RotateVector(&r->translate, retargetRotations, i); const u32 kind = GetMirrorKind(skeletonResource, mirror); s_MirrorFunctions[skeletonResource->GetMirrorMode() * MirrorPart_Count + MirrorPart_Translate](r, kind); }
                else { anim->Evaluate(r, frame); }
            } else if (translate) { SetBaseTranslate(&r->translate, anim); anim->Evaluate(r, frame); RotateVector(&r->translate, retargetRotations, i); } else { anim->Evaluate(r, frame); }
        }
    }
}
void (SkeletalAnimObj::* const SkeletalAnimObj::s_ClearResult[])(const ResSkeleton* skeleton) = { &SkeletalAnimObj::ClearResultImpl<false, false>, &SkeletalAnimObj::ClearResultImpl<false, true>, &SkeletalAnimObj::ClearResultImpl<true, false>, &SkeletalAnimObj::ClearResultImpl<true, true> };
void (SkeletalAnimObj::* const SkeletalAnimObj::s_Calculate[])() = { &SkeletalAnimObj::CalculateImpl<false, false>, &SkeletalAnimObj::CalculateImpl<false, true>, &SkeletalAnimObj::CalculateImpl<true, false>, &SkeletalAnimObj::CalculateImpl<true, true> };
void (SkeletalAnimObj::* const SkeletalAnimObj::s_ApplyTo[])(SkeletonObj* skeleton) const = { &SkeletalAnimObj::ApplyToImpl<0>, &SkeletalAnimObj::ApplyToImpl<1> };
namespace {
inline void SetTransformFlag(LocalMatrix* local, u32 flag) { local->flag = (local->flag & ~ResBoneAnim::Flag_TransformMask) | (flag & ResBoneAnim::Flag_TransformMask); }
}  // namespace
template <int RotateMode> void SkeletalAnimObj::ApplyToImpl(SkeletonObj* skeleton) const {
    const BoneAnimResult* results = GetResult(); LocalMatrix* locals = skeleton->localMatrices;
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        if (!bindTable.IsApplyEnabled(i)) { continue; } int bone = bindTable.GetTargetIndex(i); if (bone == AnimBindTable::NotBound) { continue; }
        const BoneAnimResult* r = &results[i]; LocalMatrix* local = &locals[bone];
        const float32x4_t scale = util::LoadFloat3(&r->scale), translate = util::LoadFloat3(&r->translate);
        SetTransformFlag(local, r->flag); local->scale.v = scale; local->matrix.v[3] = translate;
        if (RotateMode == 0) { util::MatrixFromQuaternion(local->matrix.v, vld1q_f32(&r->rotate.x)); } else { float32x4_t m[3]; util::MatrixFromEuler(m, util::LoadFloat3(&r->rotate)); local->matrix.v[0] = m[0]; local->matrix.v[1] = m[1]; local->matrix.v[2] = m[2]; }
    }
}
// 0x1134920 _ZNK2nn3g3d15SkeletalAnimObj11ApplyToImplILi0EEEvPNS0_11SkeletonObjE
template void SkeletalAnimObj::ApplyToImpl<0>(SkeletonObj* skeleton) const;
// 0x1134ae0 _ZNK2nn3g3d15SkeletalAnimObj11ApplyToImplILi1EEEvPNS0_11SkeletonObjE
template void SkeletalAnimObj::ApplyToImpl<1>(SkeletonObj* skeleton) const;
// 0x1134db0 _ZN2nn3g3d15SkeletalAnimObj18InitializeArgument19CalculateMemorySizeEv
void SkeletalAnimObj::InitializeArgument::CalculateMemorySize() {
    const int bindCount = maxBoneCount < maxBoneAnimCount ? maxBoneAnimCount : maxBoneCount, animCount = maxBoneAnimCount, curveCount = maxCurveCount;
    resultBlock.Initialize(); bindTableBlock.Initialize(); cacheBlock.Initialize(); retargetBlock.Initialize(); resultBlock.size = sizeof(BoneAnimResult) * animCount; bindTableBlock.size = sizeof(u32) * bindCount; cacheBlock.size = isContextAvailable && isContextEnabled ? util::AlignUp(sizeof(AnimFrameCache) * curveCount, 8) : 0; retargetBlock.size = isRetargetingEnabled ? sizeof(util::Float4) * animCount : 0; retargetBlock.bias = 0; retargetBlock.alignment = 16; 
    layout.Initialize(); layout.Append(&resultBlock); layout.Append(&bindTableBlock); layout.Append(&cacheBlock); layout.Append(&retargetBlock);
}
// 0x1134ec0 _ZN2nn3g3d15SkeletalAnimObj10InitializeERKNS1_18InitializeArgumentEPvm
bool SkeletalAnimObj::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    const int bindCount = argument.maxBoneCount < argument.maxBoneAnimCount ? argument.maxBoneAnimCount : argument.maxBoneCount, curveCount = argument.maxCurveCount;
    memory = buffer; resource = nullptr; bindTable.Initialize(static_cast<u32*>(argument.bindTableBlock.Get(buffer)), bindCount); context.Initialize(static_cast<AnimFrameCache*>(argument.cacheBlock.Get(buffer)), curveCount);
    result = argument.resultBlock.Get(buffer); maxBoneAnimCount = argument.maxBoneAnimCount; retargetRotations = static_cast<float32x4_t*>(argument.retargetBlock.Get(buffer)); return true;
}
// 0x1134ff0 _ZN2nn3g3d15SkeletalAnimObj11SetResourceEPKNS0_15ResSkeletalAnimE
void SkeletalAnimObj::SetResource(const ResSkeletalAnim* r) {
    resource = r; boneAnims = r->boneAnims; bindTable.ClearBound(); bool isLooped = r->IsLooped(); ResetFrameCtrl(r->GetFrameCount(), isLooped); bindTable.SetAnimCount(r->GetBoneAnimCount()); context.SetCurveCount(r->GetCurveCount());
}
// 0x1135090 _ZN2nn3g3d15SkeletalAnimObj7SubBindEPKNS0_11ResSkeletonE
BindResult SkeletalAnimObj::SubBind(const ResSkeleton* skeleton) {
    BindResult result; bindTable.ClearAll(skeleton->GetBoneCount());
    for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) {
        const ResBoneAnim* anim = &boneAnims[i]; int bone = ResDic::FindIndex(skeleton->boneDic, anim->name->GetData());
        if (bone >= 0) { bindTable.Bind(i, bone); result.flags |= BindResult::Flag_Success; } else { result.flags |= BindResult::Flag_Failure; }
    }
    bindTable.SetBound(); context.Reset(); return result;
}
// 0x11352e0 _ZN2nn3g3d15SkeletalAnimObj4BindEPKNS0_8ResModelE
BindResult SkeletalAnimObj::Bind(const ResModel* model) { return Bind(model->skeleton); }
// 0x1135350 _ZN2nn3g3d15SkeletalAnimObj4BindEPKNS0_8ModelObjE
BindResult SkeletalAnimObj::Bind(const ModelObj* model) { return Bind(model->skeleton->resource); }
// 0x11353c0 _ZN2nn3g3d15SkeletalAnimObj8BindFastEPKNS0_8ResModelE
void SkeletalAnimObj::BindFast(const ResModel* model) {
    const ResSkeleton* skeleton = model->skeleton; flag &= ~Flag_ModeMask; bindTable.ClearAll(skeleton->GetBoneCount()); bindTable.BindAll(resource->bindIndices);
    skeletonResource = skeleton; bindTable.SetBound(); context.Reset(); ClearResult(skeleton);
}
// 0x11354a0 _ZN2nn3g3d15SkeletalAnimObj11ClearResultEv
void SkeletalAnimObj::ClearResult() { BoneAnimResult* results = GetResult(); for (int i = 0, count = bindTable.GetAnimCount(); i < count; ++i) { boneAnims[i].Initialize(&results[i], nullptr); } }
// 0x1135500 _ZN2nn3g3d15SkeletalAnimObj9CalculateEv
void SkeletalAnimObj::Calculate() { const AnimFrameCtrl* ctrl = frameCtrl; float last = context.lastFrame, frame = ctrl->GetFrame(); if (last != frame) { (this->*s_Calculate[GetMode()])(); UpdateLastFrame(); } }
// 0x1135560 _ZNK2nn3g3d15SkeletalAnimObj7ApplyToEPNS0_8ModelObjE
void SkeletalAnimObj::ApplyTo(ModelObj* model) const { SkeletonObj* skeleton = model->skeleton; (this->*s_ApplyTo[resource->GetRotateMode()])(skeleton); }
template <int RotateMode, bool UsesQuaternion> void SkeletonBlender::BlendImpl(const SkeletalAnimObj* anim, float weight) {
    const BoneAnimResult* results = anim->GetResult(); BlendedBone* target = bones;
    for (int i = 0, count = anim->bindTable.GetAnimCount(); i < count; ++i) {
        if (!anim->bindTable.IsApplyEnabled(i)) { continue; } int bone = anim->bindTable.GetTargetIndex(i); if (bone == AnimBindTable::NotBound) { continue; }
        BlendBoneImpl<RotateMode, UsesQuaternion>(target, &results[i], bone, weight);
    }
}
template <int RotateMode, bool UsesQuaternion> void SkeletonBlender::BlendWithCallbackImpl(const SkeletalAnimObj* anim, float weight) {
    const BoneAnimResult* results = anim->GetResult(); BlendedBone* target = bones;
    for (int i = 0, count = anim->bindTable.GetAnimCount(); i < count; ++i) {
        if (!anim->bindTable.IsApplyEnabled(i)) { continue; } int bone = anim->bindTable.GetTargetIndex(i); if (bone == AnimBindTable::NotBound) { continue; }
        SkeletonBlendCallbackArg argument = { anim, bone, weight }; callback->Exec(&argument); BlendBoneImpl<RotateMode, UsesQuaternion>(target, &results[i], bone, argument.weight);
    }
}
namespace {
inline float32x4_t MatrixToQuaternion(const util::Matrix4x3fType& m) {
    const float32x4_t r0 = m.v[0], r1 = m.v[1], r2 = m.v[2];
    float32x4_t d = vmulq_laneq_f32((float32x4_t{ 1.0f, -1.0f, -1.0f, 1.0f }), r0, 0); d = vfmaq_laneq_f32(d, (float32x4_t{ -1.0f, 1.0f, -1.0f, 1.0f }), r1, 1); d = vfmaq_laneq_f32(d, (float32x4_t{ -1.0f, -1.0f, 1.0f, 1.0f }), r2, 2); d = vaddq_f32(d, vdupq_n_f32(1.0f));
    const float32x4_t a = vcombine_f32(vext_f32(vget_low_f32(r0), vget_low_f32(r2), 1), vset_lane_f32(vgetq_lane_f32(r1, 2), vdup_n_f32(0.0f), 0)), b = vcombine_f32(vzip1_f32(vget_low_f32(r1), vget_high_f32(r0)), vset_lane_f32(vgetq_lane_f32(r2, 1), vdup_n_f32(0.0f), 0));
    const util::TwoVectors t = util::MakeTwo(vaddq_f32(a, b), vsubq_f32(a, b));
    float32x4_t q0 = vcombine_f32(util::PickTwo(t, 0x0302010003020100), util::PickTwo(t, 0x1b1a191807060504)), q1 = vcombine_f32(util::PickTwo(t, 0x0302010003020100), util::PickTwo(t, 0x171615140b0a0908));
    float32x4_t q2 = vcombine_f32(util::PickTwo(t, 0x0b0a090807060504), util::PickTwo(t, 0x1312111003020100)), q3 = vcombine_f32(util::PickTwo(t, 0x171615141b1a1918), util::PickTwo(t, 0x0302010013121110));
    q0 = vcopyq_laneq_f32(q0, 0, d, 0); q1 = vcopyq_laneq_f32(q1, 1, d, 1); q2 = vcopyq_laneq_f32(q2, 2, d, 2); q3 = vcopyq_laneq_f32(q3, 3, d, 3);
    const float32x4_t d0 = vdupq_laneq_f32(d, 0), d1 = vdupq_laneq_f32(d, 1), d2 = vdupq_laneq_f32(d, 2), d3 = vdupq_laneq_f32(d, 3);
    uint32x4_t above = vcgeq_f32(d1, d0); float32x4_t largest = vbslq_f32(above, d1, d0), q = vbslq_f32(above, q1, q0);
    above = vcgeq_f32(d2, largest); largest = vbslq_f32(above, d2, largest); q = vbslq_f32(above, q2, q); above = vcgeq_f32(d3, largest); return vbslq_f32(above, q3, q);
}
inline float32x4_t QuaternionNormalize(float32x4_t q) {
    const float32x4_t s = vmulq_f32(q, q); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum); const float32x4_t length = vcombine_f32(sum, sum);
    float32x4_t e = vrsqrteq_f32(length); e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(e, length))); e = vmulq_f32(e, vrsqrtsq_f32(e, vmulq_f32(length, e)));
    return vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(vmulq_f32(e, q)), vmvnq_u32(vceqzq_f32(length))));
}
inline void EulerSinCos(float32x4_t* sin, float32x4_t* cos, float32x4_t radian) {
    const float32x4_t half = vbslq_f32(vcgezq_f32(vmulq_f32(radian, vdupq_n_f32(util::detail::Float1Divided2Pi))), vdupq_n_f32(0.5f), vdupq_n_f32(-0.5f));
    float32x4_t x = vfmsq_f32(radian, vcvtq_f32_s32(vcvtq_s32_f32(vaddq_f32(vmulq_f32(radian, vdupq_n_f32(util::detail::Float1Divided2Pi)), half))), vdupq_n_f32(util::detail::Float2Pi));
    const uint32x4_t above = vcgtq_f32(x, vdupq_n_f32(util::detail::FloatPiDivided2)); x = vbslq_f32(above, vsubq_f32(vdupq_n_f32(util::detail::FloatPi), x), x); float32x4_t sign = vbslq_f32(above, vdupq_n_f32(-1.0f), vdupq_n_f32(1.0f)); 
    const uint32x4_t below = vcltq_f32(x, vdupq_n_f32(-util::detail::FloatPiDivided2)); x = vbslq_f32(below, vsubq_f32(vdupq_n_f32(-util::detail::FloatPi), x), x); sign = vbslq_f32(below, vdupq_n_f32(-1.0f), sign); 
    const float32x4_t x2 = vmulq_f32(x, x); const float* s = util::detail::SinCoefficients;
    float32x4_t v = vfmaq_f32(vdupq_n_f32(s[1]), vdupq_n_f32(-s[0]), x2); v = vfmaq_f32(vdupq_n_f32(-s[2]), v, x2); v = vfmaq_f32(vdupq_n_f32(s[3]), v, x2); v = vfmaq_f32(vdupq_n_f32(-s[4]), v, x2); v = vfmaq_f32(vdupq_n_f32(1.0f), v, x2); *sin = vmulq_f32(v, x);
    const float* c = util::detail::CosCoefficients; float32x4_t w = vfmaq_f32(vdupq_n_f32(c[1]), vdupq_n_f32(-c[0]), x2); w = vfmaq_f32(vdupq_n_f32(-c[2]), w, x2); w = vfmaq_f32(vdupq_n_f32(c[3]), w, x2); w = vfmaq_f32(vdupq_n_f32(-c[4]), w, x2); w = vfmaq_f32(vdupq_n_f32(1.0f), w, x2); *cos = vmulq_f32(w, sign);
}
inline float32x4_t EulerToQuaternion(float32x4_t radian) {
    float32x4_t s, c; EulerSinCos(&s, &c, radian); util::Matrix4x3fType m;
    return QuaternionNormalize(MatrixToQuaternion(m));
}
inline void AddWeighted(float32x4_t* sum, float32x4_t v, float weight) { const float32x4_t w = vmulq_n_f32(v, weight); *sum = vaddq_f32(*sum, w); }
__attribute__((always_inline)) inline float Atan(float x) {
    const float* c = util::detail::AtanCoefficients; const float c0 = c[0], x2 = x * x;
    return x * (x2 * (x2 * (c[6] + x2 * (x2 * (c[4] + x2 * (x2 * (c[2] + x2 * (c0 * x2 - c[1])) - c[3])) - c[5])) - c[7]) + 1.0f);
}
__attribute__((always_inline)) inline float Acos(float x) {
    if (x >= 0.0f) { if (x > 0.70710678f) { return Atan(sqrtf(1.0f - x * x) / x); } return util::detail::FloatPiDivided2 - Atan(x / sqrtf(1.0f - x * x)); }
    if (x < -0.70710678f) { return util::detail::FloatPi - Atan(-sqrtf(1.0f - x * x) / x); } return util::detail::FloatPiDivided2 + Atan(-x / sqrtf(1.0f - x * x));
}
__attribute__((always_inline)) inline float Sin(float radian) {
    const float half = radian >= 0.0f ? 0.5f : -0.5f; const float count = static_cast<float>(static_cast<int>(half + radian * util::detail::Float1Divided2Pi)); float x = radian - util::detail::Float2Pi * count;
    if (x > util::detail::FloatPiDivided2) { x = util::detail::FloatPi - x; } else if (x < -util::detail::FloatPiDivided2) { x = -util::detail::FloatPi - x; }
    const float* c = util::detail::SinCoefficients; const float c0 = c[0], x2 = x * x; float r = c[1] - c0 * x2; r = x2 * r - c[2]; r = x2 * r + c[3]; r = x2 * r - c[4]; r = x2 * r + 1.0f; return x * r;
}
__attribute__((always_inline)) inline float32x2_t Sin(float32x2_t radian) {
    const float32x2_t turn = vmul_n_f32(radian, util::detail::Float1Divided2Pi), half = vbsl_f32(vcgez_f32(turn), vdup_n_f32(0.5f), vdup_n_f32(-0.5f));
    float32x2_t x = vfms_f32(radian, vcvt_f32_s32(vcvt_s32_f32(vadd_f32(turn, half))), vdup_n_f32(util::detail::Float2Pi));
    x = vbsl_f32(vcgt_f32(x, vdup_n_f32(util::detail::FloatPiDivided2)), vsub_f32(vdup_n_f32(util::detail::FloatPi), x), x);
    x = vbsl_f32(vclt_f32(x, vdup_n_f32(-util::detail::FloatPiDivided2)), vsub_f32(vdup_n_f32(-util::detail::FloatPi), x), x);
    const float32x2_t x2 = vmul_f32(x, x); const float* c = util::detail::SinCoefficients; float32x2_t s = vfms_n_f32(vdup_n_f32(c[1]), x2, c[0]); s = vfma_f32(vdup_n_f32(-c[2]), s, x2); s = vfma_f32(vdup_n_f32(c[3]), s, x2); s = vfma_f32(vdup_n_f32(-c[4]), s, x2); s = vfma_f32(vdup_n_f32(1.0f), s, x2); return vmul_f32(s, x);
}
__attribute__((always_inline)) inline float32x4_t QuaternionSlerp(float32x4_t a, float32x4_t b, float t) {
    const float32x4_t p = vmulq_f32(b, a); float32x2_t sum = vadd_f32(vget_high_f32(p), vget_low_f32(p)); sum = vpadd_f32(sum, sum); const float d = vget_lane_f32(sum, 0), dot = d >= 0.0f ? d : -d, sign = d >= 0.0f ? 1.0f : -1.0f;
    const float theta = Acos(dot), sinTheta = Sin(theta); const float32x2_t sin = Sin(vmul_n_f32((float32x2_t{ 1.0f - t, t }), theta)); const float rate = 1.0f / sinTheta; float ra = rate * sin[0]; const bool isNear = dot > 1.0f - util::detail::FloatQuaternionEpsilon; if (isNear) { ra = 1.0f - t; } const float rb = isNear ? t * sign : rate * (sign * sin[1]);
    return vfmaq_n_f32(vmulq_n_f32(a, ra), b, rb);
}
inline float SinTable(float radian) { const u32 angle = static_cast<u32>(static_cast<s64>(radian * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatPi))); const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24]; const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; return sample->sin + sample->sinStep * rate; }
inline float CosTable(float radian) { const u32 angle = static_cast<u32>(static_cast<s64>(radian * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatPi))); const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24]; const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f; return sample->cos + sample->cosStep * rate; }
inline void EulerToRotation(Rotation* m, float x, float y, float z) {
    const float sx = SinTable(x), sy = SinTable(y), sz = SinTable(z), cx = CosTable(x), cy = CosTable(y), cz = CosTable(z), sxsy = sx * sy, cxcz = cx * cz, czsx = cx * sz;
    m->v[0] = MakeVector(cy * cz, sxsy * cz - czsx, sx * sz + cxcz * sy); m->v[1] = MakeVector(cy * sz, sxsy * sz + cxcz, sy * czsx - sx * cz);
}
template <int RotateMode, bool UsesQuaternion> inline void BlendRotate(BlendedBone* bone, const BoneAnimResult* result, float weight) {
    if (UsesQuaternion) {
        float32x4_t q; if (RotateMode == 1) { q = EulerToQuaternion(LoadFloat3(*reinterpret_cast<const util::Float3*>(&result->rotate))); }
        const float boneWeight = bone->weight; if (RotateMode == 0) { q = vld1q_f32(&result->rotate.x); }
        if (boneWeight == 0.0f) { bone->rotate[0] = q; } else { const float total = bone->weight + weight; bone->rotate[0] = QuaternionSlerp(bone->rotate[0], q, weight / total); }
    } else {
        Rotation m; if (RotateMode == 0) { QuaternionToRotation(&m, result->rotate); } else { EulerToRotation(&m, result->rotate.x, result->rotate.y, result->rotate.z); }
        AddWeighted(&bone->rotate[0], m.v[0], weight); AddWeighted(&bone->rotate[1], m.v[1], weight);
    }
}
}  // namespace
template <int RotateMode, bool UsesQuaternion> void SkeletonBlender::BlendBoneImpl(BlendedBone* bones, const BoneAnimResult* result, int boneIndex, float weight) {
    BlendedBone* bone = &bones[boneIndex]; BlendRotate<RotateMode, UsesQuaternion>(bone, result, weight);
    if (flag & Flag_ScaleByPower) {
        util::Float3 scale; scale.x = powf(result->scale.x, weight); scale.y = powf(result->scale.y, weight); scale.z = powf(result->scale.z, weight);
        if (__builtin_fabsf(bone->weight) < MinWeight) { bone->scale = float32x4_t{ 1.0f, 1.0f, 1.0f, 0.0f }; }
        bone->scale = vmulq_f32(LoadFloat3(scale), bone->scale);
        const float32x4_t translate = vmulq_n_f32(LoadFloat3(result->translate), weight); bone->translate = vaddq_f32(bone->translate, translate); bone->flag |= ~result->flag;
    } else {
        const float32x4_t scale = vmulq_n_f32(LoadFloat3(result->scale), weight); bone->scale = vaddq_f32(bone->scale, scale);
        const float32x4_t translate = vmulq_n_f32(LoadFloat3(result->translate), weight); bone->translate = vaddq_f32(bone->translate, translate); bone->flag |= ~result->flag;
    }
    bone->weight += weight;
}
// 0x1135590 _ZN2nn3g3d15SkeletonBlender9BlendImplILi0ELb0EEEvPKNS0_15SkeletalAnimObjEf
template void SkeletonBlender::BlendImpl<0, false>(const SkeletalAnimObj* anim, float weight);
// 0x1135630 _ZN2nn3g3d15SkeletonBlender9BlendImplILi1ELb0EEEvPKNS0_15SkeletalAnimObjEf
template void SkeletonBlender::BlendImpl<1, false>(const SkeletalAnimObj* anim, float weight);
// 0x11356d0 _ZN2nn3g3d15SkeletonBlender9BlendImplILi0ELb1EEEvPKNS0_15SkeletalAnimObjEf
template void SkeletonBlender::BlendImpl<0, true>(const SkeletalAnimObj* anim, float weight);
// 0x1135770 _ZN2nn3g3d15SkeletonBlender9BlendImplILi1ELb1EEEvPKNS0_15SkeletalAnimObjEf
template void SkeletonBlender::BlendImpl<1, true>(const SkeletalAnimObj* anim, float weight);
// 0x1135810 _ZN2nn3g3d15SkeletonBlender21BlendWithCallbackImplILi0ELb0EEEvPKNS0_15SkeletalAnimObjEf
template void SkeletonBlender::BlendWithCallbackImpl<0, false>(const SkeletalAnimObj* anim, float weight);
// 0x11358e0 _ZN2nn3g3d15SkeletonBlender21BlendWithCallbackImplILi1ELb0EEEvPKNS0_15SkeletalAnimObjEf
template void SkeletonBlender::BlendWithCallbackImpl<1, false>(const SkeletalAnimObj* anim, float weight);
// 0x11359b0 _ZN2nn3g3d15SkeletonBlender21BlendWithCallbackImplILi0ELb1EEEvPKNS0_15SkeletalAnimObjEf
template void SkeletonBlender::BlendWithCallbackImpl<0, true>(const SkeletalAnimObj* anim, float weight);
// 0x1135a80 _ZN2nn3g3d15SkeletonBlender21BlendWithCallbackImplILi1ELb1EEEvPKNS0_15SkeletalAnimObjEf
template void SkeletonBlender::BlendWithCallbackImpl<1, true>(const SkeletalAnimObj* anim, float weight);
// 0x1135b50 _ZN2nn3g3d15SkeletonBlender13BlendBoneImplILi0ELb0EEEvPNS0_11BlendedBoneEPKNS0_14BoneAnimResultEif
template void SkeletonBlender::BlendBoneImpl<0, false>(BlendedBone* bones, const BoneAnimResult* result, int boneIndex, float weight);
// OPEN 0x1135d70 _ZN2nn3g3d15SkeletonBlender13BlendBoneImplILi1ELb0EEEvPNS0_11BlendedBoneEPKNS0_14BoneAnimResultEif: 7 lines, the order of a few instructions in the turn from angles to a matrix
template void SkeletonBlender::BlendBoneImpl<1, false>(BlendedBone* bones, const BoneAnimResult* result, int boneIndex, float weight);
// 0x1136040 _ZN2nn3g3d15SkeletonBlender13BlendBoneImplILi0ELb1EEEvPNS0_11BlendedBoneEPKNS0_14BoneAnimResultEif
template void SkeletonBlender::BlendBoneImpl<0, true>(BlendedBone* bones, const BoneAnimResult* result, int boneIndex, float weight);
// OPEN 0x1136620 _ZN2nn3g3d15SkeletonBlender13BlendBoneImplILi1ELb1EEEvPNS0_11BlendedBoneEPKNS0_14BoneAnimResultEif: 64 lines, registers and order
template void SkeletonBlender::BlendBoneImpl<1, true>(BlendedBone* bones, const BoneAnimResult* result, int boneIndex, float weight);
namespace {
inline float32x4_t CrossProduct(float32x4_t a, float32x4_t b) { return vfmsq_f32(vmulq_f32(util::PermuteYZXW(a), util::PermuteZXYW(b)), util::PermuteZXYW(a), util::PermuteYZXW(b)); }
inline float LengthSquared(float32x4_t v) { const float32x4_t s = vmulq_f32(v, v); float32x2_t sum = vadd_f32(vget_high_f32(s), vget_low_f32(s)); sum = vpadd_f32(sum, sum); return vget_lane_f32(sum, 0); }
// Puts a vector into one column of the matrix.
struct Rows { util::Float3 r[4]; };
inline void StoreRow(util::Float3* p, float32x4_t v) { vst1_f32(&p->x, vget_low_f32(v)); *reinterpret_cast<u32*>(&p->z) = vgetq_lane_u32(vreinterpretq_u32_f32(v), 2); }
inline float32x4_t LoadRow(const util::Float3* p) { return util::LoadFloat3(p); }
template <int C> inline void SetColumn(util::Matrix4x3fType* m, float32x4_t v) {
    Rows t; for (int i = 0; i < 4; ++i) { StoreRow(&t.r[i], m->v[i]); }
    float* f = &t.r[0].x; f[C] = vgetq_lane_f32(v, 0); f[3 + C] = vgetq_lane_f32(v, 1); f[6 + C] = vgetq_lane_f32(v, 2);
    for (int i = 0; i < 4; ++i) { m->v[i] = LoadRow(&t.r[i]); }
}
inline void SetColumnX(util::Matrix4x3fType* m, float32x4_t v) { SetColumn<0>(m, v); }
inline void SetColumnY(util::Matrix4x3fType* m, float32x4_t v) { SetColumn<1>(m, v); }
inline void SetColumnZ(util::Matrix4x3fType* m, float32x4_t v) { SetColumn<2>(m, v); }
// The third axis and the lengths come from the two axes of a blended bone.
inline bool ToRotation(util::Matrix4x3fType* matrix, const BlendedBone* bone) {
    const float lengthY = LengthSquared(bone->rotate[1]);
    if (lengthY != 0.0f) {
        float32x4_t z = CrossProduct(bone->rotate[0], bone->rotate[1]); const float lengthZ = LengthSquared(z);
        if (lengthZ != 0.0f) {
        const float rateY = 1.0f / sqrtf(lengthY), rateZ = 1.0f / sqrtf(lengthZ);
        const float32x4_t y = vmulq_n_f32(bone->rotate[1], rateY); z = vmulq_n_f32(z, rateZ); const float32x4_t x = CrossProduct(y, z); util::Matrix4x3fType m = *matrix; SetColumnX(&m, x); SetColumnY(&m, y); SetColumnZ(&m, z); *matrix = m; return true;
        }
    }
    return false;
}
inline void CopyHalves(void* to, const void* from) { u64* t = static_cast<u64*>(to); const u64* f = static_cast<const u64*>(from); t[1] = f[1]; t[0] = f[0]; }
}  // namespace
template <bool IsNormalized, bool UsesQuaternion> void SkeletonBlender::ApplyToImpl(SkeletonObj* skeleton) {
    BlendedBone* source = bones; LocalMatrix* locals = skeleton->localMatrices;
    for (int i = 0; i < boneCount; ++i) {
        BlendedBone* bone = &source[i]; float weight = bone->weight; if (__builtin_fabsf(weight) < MinWeight) { continue; }
        if (!IsNormalized && !(__builtin_fabsf(weight + -1.0f) < MinWeight)) { float rate = 1.0f / weight; bone->scale = vmulq_n_f32(bone->scale, rate); bone->translate = vmulq_n_f32(bone->translate, rate); }
        LocalMatrix* local = &locals[i]; SetTransformFlag(local, ~bone->flag);
        CopyHalves(&local->scale, &bone->scale); local->matrix.v[3] = bone->translate;
        if (UsesQuaternion) { float32x4_t m[3]; util::MatrixFromQuaternion(m, bone->rotate[0]); local->matrix.v[0] = m[0]; local->matrix.v[1] = m[1]; local->matrix.v[2] = m[2]; } else { ToRotation(&local->matrix, bone); }
    }
}
// OPEN 0x1136f60 _ZN2nn3g3d15SkeletonBlender11ApplyToImplILb0ELb0EEEvPNS0_11SkeletonObjE: the same instructions in another order, about 75 forms
template void SkeletonBlender::ApplyToImpl<false, false>(SkeletonObj* skeleton);
// OPEN 0x1137210 _ZN2nn3g3d15SkeletonBlender11ApplyToImplILb1ELb0EEEvPNS0_11SkeletonObjE: the same instructions in another order, about 75 forms
template void SkeletonBlender::ApplyToImpl<true, false>(SkeletonObj* skeleton);
// 0x1137470 _ZN2nn3g3d15SkeletonBlender11ApplyToImplILb0ELb1EEEvPNS0_11SkeletonObjE
template void SkeletonBlender::ApplyToImpl<false, true>(SkeletonObj* skeleton);
// 0x1137670 _ZN2nn3g3d15SkeletonBlender11ApplyToImplILb1ELb1EEEvPNS0_11SkeletonObjE
template void SkeletonBlender::ApplyToImpl<true, true>(SkeletonObj* skeleton);
// 0x1137820 _ZN2nn3g3d15SkeletonBlender19ConvertToQuaternionEv
void SkeletonBlender::ConvertToQuaternion() { BlendedBone* target = bones; for (int i = 0; i < boneCount; ++i) { BlendedBone* bone = &target[i]; if (__builtin_fabsf(bone->weight) < MinWeight) { continue; } ToQuaternion(&bone->rotate[0], bone); } }
// OPEN 0x11378a0 _ZN2nn3g3d15SkeletonBlender15ConvertToMatrixEv: 29/53 words differ
void SkeletonBlender::ConvertToMatrix() {
    BlendedBone* target = bones;
    for (int i = 0; i < boneCount; ++i) {
        BlendedBone* bone = &target[i]; if (__builtin_fabsf(bone->weight) < MinWeight) { continue; }
        const float32x4_t q = bone->rotate[0]; Rotation rotation; util::Float4 f; f.x = q[0]; f.y = q[1]; f.z = q[2]; f.w = q[3]; QuaternionToRotation(&rotation, f); bone->rotate[0] = rotation.v[0]; bone->rotate[1] = rotation.v[1];
    }
}
// 0x1137980 _ZN2nn3g3d15SkeletonBlender18InitializeArgument19CalculateMemorySizeEv
void SkeletonBlender::InitializeArgument::CalculateMemorySize() { resultBlock.Initialize(); resultBlock.size = sizeof(BlendedBone) * maxBoneCount; layout.Initialize(); layout.Append(&resultBlock); }
// 0x11379c0 _ZN2nn3g3d15SkeletonBlender10InitializeERKNS1_18InitializeArgumentEPvm
bool SkeletonBlender::Initialize(const InitializeArgument& argument, void* buffer, size_t bufferSize) {
    if (argument.layout.alignment == 0) { return false; }
    if (argument.layout.size > bufferSize) { return false; }
    memory = buffer; bones = static_cast<BlendedBone*>(argument.resultBlock.Get(buffer)); maxBoneCount = static_cast<u16>(argument.maxBoneCount); boneCount = maxBoneCount; return true;
}
// 0x1137a20 _ZN2nn3g3d15SkeletonBlender11ClearResultEv
void SkeletonBlender::ClearResult() { flag |= Flag_Cleared; const int count = boneCount; memset(bones, 0, sizeof(BlendedBone) * count); }
// 0x1137a50 _ZN2nn3g3d15SkeletonBlender5BlendEPNS0_15SkeletalAnimObjEf
void SkeletonBlender::Blend(SkeletalAnimObj* anim, float weight) {
    if (__builtin_fabsf(weight) < MinWeight) { return; }
    flag &= ~Flag_Cleared; anim->Calculate(); const u32 rotateMode = anim->resource->GetRotateMode(); u32 mode = (flag & Flag_UseQuaternion) | rotateMode; if (callback != nullptr) { mode |= 4; } (this->*s_Blend[mode])(anim, weight);
}
// 0x1137b00 _ZN2nn3g3d15SkeletonBlender5BlendEPKNS0_14BoneAnimResultEif
void SkeletonBlender::Blend(const BoneAnimResult* bone, int boneIndex, float weight) {
    if (__builtin_fabsf(weight) < MinWeight) { return; }
    const u32 old = flag; flag = old & ~Flag_Cleared; const size_t mode = (bone->flag >> 12 & 7) | (old & Flag_UseQuaternion);
    if (callback != nullptr) { SkeletonBlendCallbackArg argument = { nullptr, boneIndex, weight }; callback->Exec(&argument); weight = argument.weight; }
    (this->*s_BlendBone[mode])(bones, bone, boneIndex, weight);
}
// 0x1137bb0 _ZN2nn3g3d15SkeletonBlender7ApplyToEPNS0_11SkeletonObjE
void SkeletonBlender::ApplyTo(SkeletonObj* skeleton) { const size_t kind = flag & (Flag_ScaleByPower | Flag_UseQuaternion), mode = (flag >> 2 & 1) | kind; (this->*s_ApplyTo[mode])(skeleton); flag |= Flag_Cleared; }
// 0x1137c00 _ZN2nn3g3d15SkeletonBlender12SetBlendFlagEj
void SkeletonBlender::SetBlendFlag(u32 f) { const size_t mode = flag & Flag_UseQuaternion; if (mode != (f & Flag_UseQuaternion)) { (this->*s_Convert[mode >> 1])(); } flag = Flag_Normalized | (f & (Flag_ScaleByPower | Flag_UseQuaternion)); }
// 0x1137c60 _ZN2nn3g3d15SkeletonBlender9NormalizeEv
void SkeletonBlender::Normalize() {
    BlendedBone* target = bones;
    for (int i = 0; i < boneCount; ++i) {
        BlendedBone* bone = &target[i]; float weight = bone->weight; if (__builtin_fabsf(weight) < MinWeight) { continue; }
        if (!(flag & Flag_ScaleByPower) && !(__builtin_fabsf(weight + -1.0f) < MinWeight)) { float rate = 1.0f / weight; bone->scale = vmulq_n_f32(bone->scale, rate); bone->translate = vmulq_n_f32(bone->translate, rate); }
        bone->weight = 1.0f;
    }
    flag |= Flag_Cleared; flag ^= Flag_Normalized;
}
// OPEN 0x1138190 _ZN2nn3g3d12ToQuaternionEP13__Float32x4_tPKNS0_11BlendedBoneE: the zero of the result sits before the first branch in the original, the rest is in another order
// a guessed name; the callers do not look at the result
bool ToQuaternion(float32x4_t* quaternion, const BlendedBone* bone) { util::Matrix4x3fType matrix; const bool r = ToRotation(&matrix, bone); *quaternion = QuaternionNormalize(MatrixToQuaternion(matrix)); return r; }
// table 0x1c5e150 _ZTVN2nn3g3d15SkeletalAnimObjE
}  // namespace g3d
}  // namespace nn
