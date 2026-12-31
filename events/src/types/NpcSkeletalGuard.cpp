// 0x0a37d80 _Z11createActorIL9ActorKind364E16NpcSkeletalGuardENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a37ec0 _ZN12ActorFactory6createI16NpcSkeletalGuardEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a382f0 _ZNSt3__110shared_ptrI16NpcSkeletalGuardED2Ev
// 0x0a38350 _Z9makeActorI16NpcSkeletalGuardENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a38b30 _ZNK16NpcSkeletalGuard6isTypeEPK8TypeInfo
// 0x0a38c60 _ZNK16NpcSkeletalGuard8typeInfoEv
// 0x0a38c80 _ZN16NpcSkeletalGuard12registerSelfEv
// 0x0a38d50 _Z6lockAsI16NpcSkeletalGuard11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a38e80 _ZN16NpcSkeletalGuard14staticTypeInfoEv
// 0x0a39f80 _ZNSt3__120__shared_ptr_emplaceI16NpcSkeletalGuardNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a39f90 _ZNSt3__120__shared_ptr_emplaceI16NpcSkeletalGuardNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0a39fa0 _Z11createActorIL9ActorKind365E16NpcSkeletalGuardENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcSkeletalGuard : Type_1cab3e8 {
    NpcSkeletalGuard();
    explicit NpcSkeletalGuard(const ActorInit& init);
    TYPE_INFO(NpcSkeletalGuard, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcSkeletalGuard() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcSkeletalGuardBlue, NpcSkeletalGuard>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::NpcSkeletalGuardRed, NpcSkeletalGuard>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcSkeletalGuard::NpcSkeletalGuard() {}
DEFINE_REGISTER_SELF(NpcSkeletalGuard)
