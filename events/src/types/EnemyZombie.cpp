// 0x0090100 _ZNSt3__110shared_ptrI11EnemyZombieED2Ev
// 0x0091d40 _ZN11EnemyZombie14staticTypeInfoEv
// 0x0091d90 _ZNK15DerivedTypeInfoI12Type_1cab820E9isDerivedEPK8TypeInfo
// 0x0091de0 _ZN12Type_1cab82014staticTypeInfoEv
// 0x07a1790 _Z11createActorIL9ActorKind18E11EnemyZombieENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x07a18d0 _ZN12ActorFactory6createI11EnemyZombieEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x07a1d00 _Z9makeActorI11EnemyZombieENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x07a1da0 _ZNSt3__110shared_ptrI11EnemyZombieE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x07a3f60 _ZNK11EnemyZombie6isTypeEPK8TypeInfo
// 0x07a3fb0 _ZNK11EnemyZombie8typeInfoEv
// 0x07a3fd0 _ZN11EnemyZombie12registerSelfEv
// 0x07a4300 _Z6lockAsI11EnemyZombie11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x07a4430 _ZN10UpdateList3addI11EnemyZombieEEvRKNSt3__110shared_ptrIT_EE
// 0x07a4540 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyZombieEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x07a4560 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyZombieEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x07a45a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyZombieEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x07a4600 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyZombieEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x07a4640 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyZombieEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x07a4650 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyZombieEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x07a4680 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyZombieEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x07a4910 _ZN12Type_1cab8209checkTypeEPK8TypeInfo
// 0x07ac0b0 _ZNSt3__120__shared_ptr_emplaceI11EnemyZombieNS_9allocatorIS1_EEED2Ev
// 0x07ac0e0 _ZNSt3__120__shared_ptr_emplaceI11EnemyZombieNS_9allocatorIS1_EEED0Ev
// 0x07ac120 _ZNSt3__120__shared_ptr_emplaceI11EnemyZombieNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x07ac130 _ZNSt3__120__shared_ptr_emplaceI11EnemyZombieNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cab830 : Type_1cab400 {
    Type_1cab830();
    TYPE_INFO(Type_1cab830, Type_1cab400);
};

struct Type_1cab820 : Type_1cab830 {
    Type_1cab820() {}
    TYPE_INFO(Type_1cab820, Type_1cab830);
};

struct EnemyZombie final : Type_1cab820 {
    EnemyZombie();
    explicit EnemyZombie(const ActorInit& init);  // 0x07a1ed0
    TYPE_INFO(EnemyZombie, Type_1cab820);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyZombie() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x14b0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyZombie, EnemyZombie>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyZombie::EnemyZombie() {}
DEFINE_REGISTER_SELF(EnemyZombie)
