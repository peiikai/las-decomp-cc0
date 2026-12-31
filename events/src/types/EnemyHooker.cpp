// 0x03f53e0 _Z11createActorIL9ActorKind103E11EnemyHookerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x03f5520 _ZN12ActorFactory6createI11EnemyHookerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x03f5950 _ZNSt3__110shared_ptrI11EnemyHookerED2Ev
// 0x03f59b0 _Z9makeActorI11EnemyHookerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x03f5a50 _ZNSt3__110shared_ptrI11EnemyHookerE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x03f9560 _ZNK11EnemyHooker6isTypeEPK8TypeInfo
// 0x03f95b0 _ZNK11EnemyHooker8typeInfoEv
// 0x03f95d0 _ZN11EnemyHooker12registerSelfEv
// 0x03faa10 _ZN10UpdateList3addI11EnemyHookerEEvRKNSt3__110shared_ptrIT_EE
// 0x03fab20 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyHookerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x03fab40 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyHookerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x03fab80 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyHookerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x03fabe0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyHookerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x03fac20 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyHookerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x03fac30 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyHookerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x03fac60 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyHookerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x03fd8f0 _ZN11EnemyHooker14staticTypeInfoEv
// 0x03fd940 _ZNK15DerivedTypeInfoI12Type_1caf710E9isDerivedEPK8TypeInfo
// 0x03fd990 _ZN12Type_1caf71014staticTypeInfoEv
// 0x03fda80 _ZN12Type_1caf7109checkTypeEPK8TypeInfo
// 0x041ebb0 _ZNSt3__120__shared_ptr_emplaceI11EnemyHookerNS_9allocatorIS1_EEED2Ev
// 0x041ebe0 _ZNSt3__120__shared_ptr_emplaceI11EnemyHookerNS_9allocatorIS1_EEED0Ev
// 0x041ec20 _ZNSt3__120__shared_ptr_emplaceI11EnemyHookerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x041ec30 _ZNSt3__120__shared_ptr_emplaceI11EnemyHookerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf720 : Type_1cab400 {
    Type_1caf720();
    TYPE_INFO(Type_1caf720, Type_1cab400);
};

struct Type_1caf710 : Type_1caf720 {
    Type_1caf710() {}
    TYPE_INFO(Type_1caf710, Type_1caf720);
};

struct EnemyHooker final : Type_1caf710 {
    EnemyHooker();
    explicit EnemyHooker(const ActorInit& init);  // 0x03f5b80
    TYPE_INFO(EnemyHooker, Type_1caf710);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyHooker() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x2c10];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyHooker, EnemyHooker>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyHooker::EnemyHooker() {}
DEFINE_REGISTER_SELF(EnemyHooker)
