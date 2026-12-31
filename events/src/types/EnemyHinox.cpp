// 0x03b78b0 _Z11createActorIL9ActorKind83E10EnemyHinoxENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x03b79f0 _ZN12ActorFactory6createI10EnemyHinoxEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x03b7e20 _ZNSt3__110shared_ptrI10EnemyHinoxED2Ev
// 0x03b7e80 _Z9makeActorI10EnemyHinoxENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x03b7f20 _ZNSt3__110shared_ptrI10EnemyHinoxE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x03bf2b0 _ZNK10EnemyHinox6isTypeEPK8TypeInfo
// 0x03bf300 _ZNK10EnemyHinox8typeInfoEv
// 0x03bf320 _ZN10EnemyHinox12registerSelfEv
// 0x03c0610 _ZN10UpdateList3addI10EnemyHinoxEEvRKNSt3__110shared_ptrIT_EE
// 0x03c0720 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x03c0740 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x03c0780 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x03c07e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x03c0820 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x03c0830 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x03c0860 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x03c12a0 _ZN10EnemyHinox14staticTypeInfoEv
// 0x03c12f0 _ZNK15DerivedTypeInfoI12Type_1caf4a0E9isDerivedEPK8TypeInfo
// 0x03c1340 _ZN12Type_1caf4a014staticTypeInfoEv
// 0x03c13e0 _ZN12Type_1caf4a09checkTypeEPK8TypeInfo
// 0x03d0b10 _ZNSt3__120__shared_ptr_emplaceI10EnemyHinoxNS_9allocatorIS1_EEED2Ev
// 0x03d0b40 _ZNSt3__120__shared_ptr_emplaceI10EnemyHinoxNS_9allocatorIS1_EEED0Ev
// 0x03d0b80 _ZNSt3__120__shared_ptr_emplaceI10EnemyHinoxNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x03d0b90 _ZNSt3__120__shared_ptr_emplaceI10EnemyHinoxNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf480 : Type_1cab400 {
    Type_1caf480();
    TYPE_INFO(Type_1caf480, Type_1cab400);
};

struct Type_1caf4a0 : Type_1caf480 {
    Type_1caf4a0() {}
    TYPE_INFO(Type_1caf4a0, Type_1caf480);
};

struct EnemyHinox final : Type_1caf4a0 {
    EnemyHinox();
    explicit EnemyHinox(const ActorInit& init);  // 0x03b8050
    TYPE_INFO(EnemyHinox, Type_1caf4a0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyHinox() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1860];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyHinox, EnemyHinox>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyHinox::EnemyHinox() {}
DEFINE_REGISTER_SELF(EnemyHinox)
