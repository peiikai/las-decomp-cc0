// 0x0256d60 _Z11createActorIL9ActorKind42E14EnemyDeathBallENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0256ea0 _ZN12ActorFactory6createI14EnemyDeathBallEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x02572d0 _ZNSt3__110shared_ptrI14EnemyDeathBallED2Ev
// 0x0257330 _Z9makeActorI14EnemyDeathBallENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x02573d0 _ZNSt3__110shared_ptrI14EnemyDeathBallE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0259260 _ZNK14EnemyDeathBall6isTypeEPK8TypeInfo
// 0x02592b0 _ZNK14EnemyDeathBall8typeInfoEv
// 0x02592d0 _ZN14EnemyDeathBall12registerSelfEv
// 0x025a090 _Z6lockAsI14EnemyDeathBall11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x025a1c0 _ZN10UpdateList3addI14EnemyDeathBallEEvRKNSt3__110shared_ptrIT_EE
// 0x025a2d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeathBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x025a2f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeathBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x025a330 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeathBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x025a390 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeathBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x025a3d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeathBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x025a3e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeathBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x025a410 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeathBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x025efa0 _ZN14EnemyDeathBall14staticTypeInfoEv
// 0x025eff0 _ZNK15DerivedTypeInfoI12Type_1cae930E9isDerivedEPK8TypeInfo
// 0x025f040 _ZN12Type_1cae93014staticTypeInfoEv
// 0x025f130 _ZN12Type_1cae9309checkTypeEPK8TypeInfo
// 0x0263490 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeathBallNS_9allocatorIS1_EEED2Ev
// 0x02634c0 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeathBallNS_9allocatorIS1_EEED0Ev
// 0x0263500 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeathBallNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0263510 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeathBallNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0263520 _Z11createActorIL9ActorKind43E14EnemyDeathBallENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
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

struct Type_1cae940 : Type_1cab400 {
    Type_1cae940();
    TYPE_INFO(Type_1cae940, Type_1cab400);
};

struct Type_1cae930 : Type_1cae940 {
    Type_1cae930() {}
    TYPE_INFO(Type_1cae930, Type_1cae940);
};

struct EnemyDeathBall final : Type_1cae930 {
    EnemyDeathBall();
    explicit EnemyDeathBall(const ActorInit& init);  // 0x0257500
    TYPE_INFO(EnemyDeathBall, Type_1cae930);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDeathBall() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1150];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDeathBallVacuum, EnemyDeathBall>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDeathBallReverse, EnemyDeathBall>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDeathBall::EnemyDeathBall() {}
DEFINE_REGISTER_SELF(EnemyDeathBall)
