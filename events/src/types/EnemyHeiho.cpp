// 0x039e5d0 _Z11createActorIL9ActorKind65E10EnemyHeihoENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x039e710 _ZN12ActorFactory6createI10EnemyHeihoEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x039eb40 _ZNSt3__110shared_ptrI10EnemyHeihoED2Ev
// 0x039eba0 _Z9makeActorI10EnemyHeihoENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x039ec40 _ZNSt3__110shared_ptrI10EnemyHeihoE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x03a1430 _ZNK10EnemyHeiho6isTypeEPK8TypeInfo
// 0x03a1480 _ZNK10EnemyHeiho8typeInfoEv
// 0x03a14a0 _ZN10EnemyHeiho12registerSelfEv
// 0x03a24b0 _Z6lockAsI10EnemyHeiho11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03a25e0 _ZN10UpdateList3addI10EnemyHeihoEEvRKNSt3__110shared_ptrIT_EE
// 0x03a26f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHeihoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x03a2710 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHeihoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x03a2750 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyHeihoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x03a27b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyHeihoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x03a27f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHeihoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x03a2800 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHeihoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x03a2830 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHeihoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x03a2a60 _ZN10EnemyHeiho14staticTypeInfoEv
// 0x03a2ab0 _ZNK15DerivedTypeInfoI12Type_1caf360E9isDerivedEPK8TypeInfo
// 0x03a2b00 _ZN12Type_1caf36014staticTypeInfoEv
// 0x03a2bf0 _ZN12Type_1caf3609checkTypeEPK8TypeInfo
// 0x03a8ce0 _ZNSt3__120__shared_ptr_emplaceI10EnemyHeihoNS_9allocatorIS1_EEED2Ev
// 0x03a8d10 _ZNSt3__120__shared_ptr_emplaceI10EnemyHeihoNS_9allocatorIS1_EEED0Ev
// 0x03a8d50 _ZNSt3__120__shared_ptr_emplaceI10EnemyHeihoNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x03a8d60 _ZNSt3__120__shared_ptr_emplaceI10EnemyHeihoNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf370 : Type_1cab400 {
    Type_1caf370();
    TYPE_INFO(Type_1caf370, Type_1cab400);
};

struct Type_1caf360 : Type_1caf370 {
    Type_1caf360() {}
    TYPE_INFO(Type_1caf360, Type_1caf370);
};

struct EnemyHeiho final : Type_1caf360 {
    EnemyHeiho();
    explicit EnemyHeiho(const ActorInit& init);  // 0x039ed70
    TYPE_INFO(EnemyHeiho, Type_1caf360);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyHeiho() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1360];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyHeiho, EnemyHeiho>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyHeiho::EnemyHeiho() {}
DEFINE_REGISTER_SELF(EnemyHeiho)
