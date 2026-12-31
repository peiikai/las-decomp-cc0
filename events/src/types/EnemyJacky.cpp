// 0x04280b0 _Z11createActorIL9ActorKind92E10EnemyJackyENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x04281f0 _ZN12ActorFactory6createI10EnemyJackyEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0428620 _ZNSt3__110shared_ptrI10EnemyJackyED2Ev
// 0x0428680 _Z9makeActorI10EnemyJackyENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0428720 _ZNSt3__110shared_ptrI10EnemyJackyE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x042f440 _ZNK10EnemyJacky6isTypeEPK8TypeInfo
// 0x042f490 _ZNK10EnemyJacky8typeInfoEv
// 0x042f4b0 _ZN10EnemyJacky12registerSelfEv
// 0x0430390 _Z6lockAsI10EnemyJacky11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0431100 _ZN10EnemyJacky14staticTypeInfoEv
// 0x0431150 _ZNK15DerivedTypeInfoI12Type_1caf8e0E9isDerivedEPK8TypeInfo
// 0x04311a0 _ZN12Type_1caf8e014staticTypeInfoEv
// 0x0431240 _ZN10UpdateList3addI10EnemyJackyEEvRKNSt3__110shared_ptrIT_EE
// 0x0431350 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyJackyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0431370 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyJackyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x04313b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyJackyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0431410 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyJackyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0431450 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyJackyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0431460 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyJackyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0431490 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyJackyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x04317e0 _ZN12Type_1caf8e09checkTypeEPK8TypeInfo
// 0x043e530 _ZNSt3__120__shared_ptr_emplaceI10EnemyJackyNS_9allocatorIS1_EEED2Ev
// 0x043e560 _ZNSt3__120__shared_ptr_emplaceI10EnemyJackyNS_9allocatorIS1_EEED0Ev
// 0x043e5a0 _ZNSt3__120__shared_ptr_emplaceI10EnemyJackyNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x043e5b0 _ZNSt3__120__shared_ptr_emplaceI10EnemyJackyNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf8c0 : Type_1cab400 {
    Type_1caf8c0();
    TYPE_INFO(Type_1caf8c0, Type_1cab400);
};

struct Type_1caf8e0 : Type_1caf8c0 {
    Type_1caf8e0() {}
    TYPE_INFO(Type_1caf8e0, Type_1caf8c0);
};

struct EnemyJacky final : Type_1caf8e0 {
    EnemyJacky();
    explicit EnemyJacky(const ActorInit& init);  // 0x0428850
    TYPE_INFO(EnemyJacky, Type_1caf8e0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyJacky() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x13f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyJacky, EnemyJacky>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyJacky::EnemyJacky() {}
DEFINE_REGISTER_SELF(EnemyJacky)
