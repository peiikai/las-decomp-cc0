// Puts a bone of a model where one of the actor's own transforms is. Names are guesses; the offset is a parameter.
#include "actor/Matrix.h"

struct Transform {
    void updateWorld();                                                                   // 0x0fb63e0
    char _0[0xb0];
    Lanes mWorldPosition;                                                                 // 0xb0
    Lanes mWorldRotation;                                                                 // 0xc0
    Lanes mWorldScale;                                                                    // 0xd0
    bool mDirty;                                                                          // 0xe0
};
struct Pose { char _0[0x20]; Matrix4x3* mMatrices; };
struct Skeleton { char _0[0x38]; Pose* mPose; };
struct ModelInstance { char _0[0x10]; Skeleton* mSkeleton; };
struct Model { char _0[0x60]; ModelInstance* mInstance; };
struct Bone { Model* mModel; int mIndex; };

namespace per {
template <int AT> struct Owner { char _0[AT]; Transform* mTransform; };
template <int AT> struct PlaceBone {
    void* _0;
    Owner<AT>* mOwner;
    void operator()(const Bone& bone) const noexcept {
        Transform& t = *mOwner->mTransform;
        if (t.mDirty) t.updateWorld();
        int index = bone.mIndex;
        Lanes scale = t.mWorldScale;
        Matrix4x3* matrices = bone.mModel->mInstance->mSkeleton->mPose->mMatrices;
        Lanes position = t.mWorldPosition;
        Lanes rotation = t.mWorldRotation;
        matrices[index] = Matrix4x3::make(scale, rotation, position);
    }
};
template struct PlaceBone<0x640>;
template struct PlaceBone<0x630>;
template struct PlaceBone<0x620>;
template struct PlaceBone<0x610>;
template struct PlaceBone<0x5c0>;
}
// family 0x0add270 _ZNK3per9PlaceBoneILi1600EEclERK4Bone
// family 0x0add480 _ZNK3per9PlaceBoneILi1584EEclERK4Bone
// family 0x0add690 _ZNK3per9PlaceBoneILi1568EEclERK4Bone
// family 0x0add8a0 _ZNK3per9PlaceBoneILi1552EEclERK4Bone
// family 0x0addab0 _ZNK3per9PlaceBoneILi1472EEclERK4Bone
