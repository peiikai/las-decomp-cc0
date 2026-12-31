// 0x02bbc50 _ZN18EnemyDeguZolPhase114staticTypeInfoEv
// 0x02bbca0 _ZNSt3__110shared_ptrI18EnemyDeguZolPhase1ED2Ev
// 0x02bcdb0 _ZNK15DerivedTypeInfoI12Type_1caed50E9isDerivedEPK8TypeInfo
// 0x02bce00 _ZN12Type_1caed5014staticTypeInfoEv
// 0x02c9cf0 _Z11createActorIL9ActorKind599E18EnemyDeguZolPhase1ENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x02c9e30 _ZN12ActorFactory6createI18EnemyDeguZolPhase1EENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x02ca260 _Z9makeActorI18EnemyDeguZolPhase1ENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x02ca300 _ZNSt3__110shared_ptrI18EnemyDeguZolPhase1E11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x02d54f0 _ZNK18EnemyDeguZolPhase16isTypeEPK8TypeInfo
// 0x02d5540 _ZNK18EnemyDeguZolPhase18typeInfoEv
// 0x02d5560 _ZN18EnemyDeguZolPhase112registerSelfEv
// 0x02d7300 _Z6lockAsI18EnemyDeguZolPhase111SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x02d8280 _ZN10UpdateList3addI18EnemyDeguZolPhase1EEvRKNSt3__110shared_ptrIT_EE
// 0x02d8390 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase1EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x02d83b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase1EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x02d83f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase1EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x02d8450 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase1EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x02d8490 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase1EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x02d84a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase1EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x02d84d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyDeguZolPhase1EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x02dc5a0 _ZN12Type_1caed509checkTypeEPK8TypeInfo
// 0x02f9590 _ZNSt3__120__shared_ptr_emplaceI18EnemyDeguZolPhase1NS_9allocatorIS1_EEED2Ev
// 0x02f95c0 _ZNSt3__120__shared_ptr_emplaceI18EnemyDeguZolPhase1NS_9allocatorIS1_EEED0Ev
// 0x02f9600 _ZNSt3__120__shared_ptr_emplaceI18EnemyDeguZolPhase1NS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x02f9610 _ZNSt3__120__shared_ptr_emplaceI18EnemyDeguZolPhase1NS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caed60 : Type_1cab400 {
    Type_1caed60();
    TYPE_INFO(Type_1caed60, Type_1cab400);
};

struct Type_1caed50 : Type_1caed60 {
    Type_1caed50() {}
    TYPE_INFO(Type_1caed50, Type_1caed60);
};

struct EnemyDeguZolPhase1 final : Type_1caed50 {
    EnemyDeguZolPhase1();
    explicit EnemyDeguZolPhase1(const ActorInit& init);  // 0x02ca430
    TYPE_INFO(EnemyDeguZolPhase1, Type_1caed50);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDeguZolPhase1() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x18f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDeguZolPhase1, EnemyDeguZolPhase1>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDeguZolPhase1::EnemyDeguZolPhase1() {}
DEFINE_REGISTER_SELF(EnemyDeguZolPhase1)
