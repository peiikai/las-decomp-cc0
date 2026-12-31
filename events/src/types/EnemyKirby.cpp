// 0x0454b90 _Z11createActorIL9ActorKind63E10EnemyKirbyENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0454cd0 _ZN12ActorFactory6createI10EnemyKirbyEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0455100 _ZNSt3__110shared_ptrI10EnemyKirbyED2Ev
// 0x0455160 _Z9makeActorI10EnemyKirbyENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0455200 _ZNSt3__110shared_ptrI10EnemyKirbyE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0458f10 _ZNK10EnemyKirby6isTypeEPK8TypeInfo
// 0x0458f60 _ZNK10EnemyKirby8typeInfoEv
// 0x0458f80 _ZN10EnemyKirby12registerSelfEv
// 0x0459ae0 _Z6lockAsI10EnemyKirby11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0459c10 _ZN10UpdateList3addI10EnemyKirbyEEvRKNSt3__110shared_ptrIT_EE
// 0x0459d20 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKirbyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0459d40 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKirbyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0459d80 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyKirbyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0459de0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyKirbyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0459e20 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKirbyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0459e30 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKirbyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0459e60 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKirbyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x045a370 _ZN10EnemyKirby14staticTypeInfoEv
// 0x045a3c0 _ZNK15DerivedTypeInfoI12Type_1cafb18E9isDerivedEPK8TypeInfo
// 0x045a410 _ZN12Type_1cafb1814staticTypeInfoEv
// 0x045a4b0 _ZN12Type_1cafb189checkTypeEPK8TypeInfo
// 0x0463070 _ZNSt3__120__shared_ptr_emplaceI10EnemyKirbyNS_9allocatorIS1_EEED2Ev
// 0x04630a0 _ZNSt3__120__shared_ptr_emplaceI10EnemyKirbyNS_9allocatorIS1_EEED0Ev
// 0x04630e0 _ZNSt3__120__shared_ptr_emplaceI10EnemyKirbyNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x04630f0 _ZNSt3__120__shared_ptr_emplaceI10EnemyKirbyNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cafaf8 : Type_1cab400 {
    Type_1cafaf8();
    TYPE_INFO(Type_1cafaf8, Type_1cab400);
};

struct Type_1cafb18 : Type_1cafaf8 {
    Type_1cafb18() {}
    TYPE_INFO(Type_1cafb18, Type_1cafaf8);
};

struct EnemyKirby final : Type_1cafb18 {
    EnemyKirby();
    explicit EnemyKirby(const ActorInit& init);  // 0x0455330
    TYPE_INFO(EnemyKirby, Type_1cafb18);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyKirby() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1780];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyKirby, EnemyKirby>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyKirby::EnemyKirby() {}
DEFINE_REGISTER_SELF(EnemyKirby)
