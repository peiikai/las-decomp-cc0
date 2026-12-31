#ifndef SDK_MODEL_OBJ_H
#define SDK_MODEL_OBJ_H
// The bones of a model in the scene, as far as their names are looked up. Names are guesses.
#include "engine/ResDic.h"

namespace engine {
struct Bones { char _0[8]; const nn::util::ResDic* mNames; };               // 0x8
struct SkeletonRes { const Bones* mBones; };
struct SkeletonObj { char _0[0x38]; const SkeletonRes* mRes; };             // 0x38
struct ModelObj {
    int findBone(const char* name) const;               // inlined when linking
    char _0[0x10];
    const SkeletonObj* mSkeleton;                       // 0x10
};
}  // namespace engine
#endif
