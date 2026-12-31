// 0x03d0ba0 _Z11createActorIL9ActorKind64E12EnemyHiploopENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x03d0ce0 _ZN12ActorFactory6createI12EnemyHiploopEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x03d1110 _ZNSt3__110shared_ptrI12EnemyHiploopED2Ev
// 0x03d1170 _Z9makeActorI12EnemyHiploopENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x03d1210 _ZNSt3__110shared_ptrI12EnemyHiploopE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x03d36a0 _ZNK12EnemyHiploop6isTypeEPK8TypeInfo
// 0x03d36f0 _ZNK12EnemyHiploop8typeInfoEv
// 0x03d3710 _ZN12EnemyHiploop12registerSelfEv
// 0x03d45f0 _Z6lockAsI12EnemyHiploop11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03d4720 _ZN10UpdateList3addI12EnemyHiploopEEvRKNSt3__110shared_ptrIT_EE
// 0x03d4830 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyHiploopEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x03d4850 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyHiploopEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x03d4890 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyHiploopEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x03d48f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyHiploopEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x03d4930 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyHiploopEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x03d4940 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyHiploopEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x03d4970 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyHiploopEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x03d4bd0 _ZN12EnemyHiploop14staticTypeInfoEv
// 0x03d4c20 _ZNK15DerivedTypeInfoI12Type_1caf4f0E9isDerivedEPK8TypeInfo
// 0x03d4c70 _ZN12Type_1caf4f014staticTypeInfoEv
// 0x03d4d10 _ZN12Type_1caf4f09checkTypeEPK8TypeInfo
// 0x03dd030 _ZNSt3__120__shared_ptr_emplaceI12EnemyHiploopNS_9allocatorIS1_EEED2Ev
// 0x03dd060 _ZNSt3__120__shared_ptr_emplaceI12EnemyHiploopNS_9allocatorIS1_EEED0Ev
// 0x03dd0a0 _ZNSt3__120__shared_ptr_emplaceI12EnemyHiploopNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x03dd0b0 _ZNSt3__120__shared_ptr_emplaceI12EnemyHiploopNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf4c0 : Type_1cab400 {
    Type_1caf4c0();
    TYPE_INFO(Type_1caf4c0, Type_1cab400);
};

struct Type_1caf4f0 : Type_1caf4c0 {
    Type_1caf4f0() {}
    TYPE_INFO(Type_1caf4f0, Type_1caf4c0);
};

struct EnemyHiploop final : Type_1caf4f0 {
    EnemyHiploop();
    explicit EnemyHiploop(const ActorInit& init);  // 0x03d1340
    TYPE_INFO(EnemyHiploop, Type_1caf4f0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyHiploop() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1440];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyHiploop, EnemyHiploop>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyHiploop::EnemyHiploop() {}
DEFINE_REGISTER_SELF(EnemyHiploop)
