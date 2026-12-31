// 0x0ba9870 _Z11createActorIL9ActorKind455E17ObjHangedSkeletonENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ba99b0 _ZN12ActorFactory6createI17ObjHangedSkeletonEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ba9de0 _ZNSt3__110shared_ptrI17ObjHangedSkeletonED2Ev
// 0x0ba9e40 _Z9makeActorI17ObjHangedSkeletonENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0baa7a0 _ZNK17ObjHangedSkeleton6isTypeEPK8TypeInfo
// 0x0baa8d0 _ZNK17ObjHangedSkeleton8typeInfoEv
// 0x0baa8f0 _ZN17ObjHangedSkeleton12registerSelfEv
// 0x0baa9a0 _Z6lockAsI17ObjHangedSkeleton11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0baaad0 _ZN17ObjHangedSkeleton14staticTypeInfoEv
// 0x0baab20 _ZNSt3__120__shared_ptr_emplaceI17ObjHangedSkeletonNS_9allocatorIS1_EEED2Ev
// 0x0baab50 _ZNSt3__120__shared_ptr_emplaceI17ObjHangedSkeletonNS_9allocatorIS1_EEED0Ev
// 0x0baab90 _ZNSt3__120__shared_ptr_emplaceI17ObjHangedSkeletonNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0baaba0 _ZNSt3__120__shared_ptr_emplaceI17ObjHangedSkeletonNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjHangedSkeleton : Type_1cab3e8 {
    ObjHangedSkeleton();
    explicit ObjHangedSkeleton(const ActorInit& init);
    TYPE_INFO(ObjHangedSkeleton, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjHangedSkeleton() override;
    char _b0[0x230];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjHangedSkeleton, ObjHangedSkeleton>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjHangedSkeleton::ObjHangedSkeleton() {}
DEFINE_REGISTER_SELF(ObjHangedSkeleton)
