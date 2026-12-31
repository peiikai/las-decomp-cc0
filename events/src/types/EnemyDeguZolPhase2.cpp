// 0x02bbd80 _ZNSt3__110shared_ptrI18EnemyDeguZolPhase2ED2Ev
// 0x02bc500 _ZN18EnemyDeguZolPhase214staticTypeInfoEv
// 0x02bc550 _ZNK15DerivedTypeInfoI12Type_1caed20E9isDerivedEPK8TypeInfo
// 0x02bc5a0 _ZN12Type_1caed2014staticTypeInfoEv
// 0x02fa660 _Z11createActorIL9ActorKind600E18EnemyDeguZolPhase2ENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x02fa7a0 _ZN12ActorFactory6createI18EnemyDeguZolPhase2EENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x02fabd0 _Z9makeActorI18EnemyDeguZolPhase2ENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x02fac70 _ZNSt3__110shared_ptrI18EnemyDeguZolPhase2E11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x02fee90 _ZNK18EnemyDeguZolPhase26isTypeEPK8TypeInfo
// 0x02feee0 _ZNK18EnemyDeguZolPhase28typeInfoEv
// 0x02fef00 _ZN18EnemyDeguZolPhase212registerSelfEv
// 0x0300810 _Z6lockAsI18EnemyDeguZolPhase211SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0301000 _ZN10UpdateList3addI18EnemyDeguZolPhase2EEvRKNSt3__110shared_ptrIT_EE
// 0x0301110 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase2EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0301130 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase2EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0301170 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase2EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x03011d0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase2EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0301210 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase2EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0301220 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase2EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0301250 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase2EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0302150 _ZN12Type_1caed209checkTypeEPK8TypeInfo
// 0x0313610 _ZNSt3__120__shared_ptr_emplaceI18EnemyDeguZolPhase2NS_9allocatorIS1_EEED2Ev
// 0x0313640 _ZNSt3__120__shared_ptr_emplaceI18EnemyDeguZolPhase2NS_9allocatorIS1_EEED0Ev
// 0x0313680 _ZNSt3__120__shared_ptr_emplaceI18EnemyDeguZolPhase2NS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0313690 _ZNSt3__120__shared_ptr_emplaceI18EnemyDeguZolPhase2NS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caed30 : Type_1cab400 {
    Type_1caed30();
    TYPE_INFO(Type_1caed30, Type_1cab400);
};

struct Type_1caed20 : Type_1caed30 {
    Type_1caed20() {}
    TYPE_INFO(Type_1caed20, Type_1caed30);
};

struct EnemyDeguZolPhase2 final : Type_1caed20 {
    EnemyDeguZolPhase2();
    explicit EnemyDeguZolPhase2(const ActorInit& init);  // 0x02fada0
    TYPE_INFO(EnemyDeguZolPhase2, Type_1caed20);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDeguZolPhase2() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1610];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDeguZolPhase2, EnemyDeguZolPhase2>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDeguZolPhase2::EnemyDeguZolPhase2() {}
DEFINE_REGISTER_SELF(EnemyDeguZolPhase2)
