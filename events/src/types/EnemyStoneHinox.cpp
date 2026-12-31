// 0x06ce150 _Z11createActorIL9ActorKind96E15EnemyStoneHinoxENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x06ce290 _ZN12ActorFactory6createI15EnemyStoneHinoxEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x06ce6c0 _ZNSt3__110shared_ptrI15EnemyStoneHinoxED2Ev
// 0x06ce720 _Z9makeActorI15EnemyStoneHinoxENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x06ce7c0 _ZNSt3__110shared_ptrI15EnemyStoneHinoxE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x06d3f80 _ZNK15EnemyStoneHinox6isTypeEPK8TypeInfo
// 0x06d3fd0 _ZNK15EnemyStoneHinox8typeInfoEv
// 0x06d3ff0 _ZN15EnemyStoneHinox12registerSelfEv
// 0x06d6080 _ZN15EnemyStoneHinox14staticTypeInfoEv
// 0x06d60d0 _ZNK15DerivedTypeInfoI12Type_1cb10b0E9isDerivedEPK8TypeInfo
// 0x06d6120 _ZN12Type_1cb10b014staticTypeInfoEv
// 0x06d6210 _ZN10UpdateList3addI15EnemyStoneHinoxEEvRKNSt3__110shared_ptrIT_EE
// 0x06d6320 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyStoneHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x06d6340 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyStoneHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06d6380 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15EnemyStoneHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x06d63e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15EnemyStoneHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x06d6420 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyStoneHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06d6430 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyStoneHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x06d6460 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyStoneHinoxEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x06d6910 _ZN12Type_1cb10b09checkTypeEPK8TypeInfo
// 0x06e3bb0 _ZNSt3__120__shared_ptr_emplaceI15EnemyStoneHinoxNS_9allocatorIS1_EEED2Ev
// 0x06e3be0 _ZNSt3__120__shared_ptr_emplaceI15EnemyStoneHinoxNS_9allocatorIS1_EEED0Ev
// 0x06e3c20 _ZNSt3__120__shared_ptr_emplaceI15EnemyStoneHinoxNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06e3c30 _ZNSt3__120__shared_ptr_emplaceI15EnemyStoneHinoxNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb10c0 : Type_1cab400 {
    Type_1cb10c0();
    TYPE_INFO(Type_1cb10c0, Type_1cab400);
};

struct Type_1cb10b0 : Type_1cb10c0 {
    Type_1cb10b0() {}
    TYPE_INFO(Type_1cb10b0, Type_1cb10c0);
};

struct EnemyStoneHinox final : Type_1cb10b0 {
    EnemyStoneHinox();
    explicit EnemyStoneHinox(const ActorInit& init);  // 0x06ce8f0
    TYPE_INFO(EnemyStoneHinox, Type_1cb10b0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyStoneHinox() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1610];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyStoneHinox, EnemyStoneHinox>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyStoneHinox::EnemyStoneHinox() {}
DEFINE_REGISTER_SELF(EnemyStoneHinox)
