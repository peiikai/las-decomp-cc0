// 0x0187950 _Z11createActorIL9ActorKind102E11EnemyAnglerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0187a90 _ZN12ActorFactory6createI11EnemyAnglerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0187ec0 _ZNSt3__110shared_ptrI11EnemyAnglerED2Ev
// 0x0187f20 _Z9makeActorI11EnemyAnglerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0187fc0 _ZNSt3__110shared_ptrI11EnemyAnglerE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x018ca90 _ZNK11EnemyAngler6isTypeEPK8TypeInfo
// 0x018cae0 _ZNK11EnemyAngler8typeInfoEv
// 0x018cb00 _ZN11EnemyAngler12registerSelfEv
// 0x018ddf0 _Z6lockAsI11EnemyAngler11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x018df20 _ZN10UpdateList3addI11EnemyAnglerEEvRKNSt3__110shared_ptrIT_EE
// 0x018e060 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyAnglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x018e080 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyAnglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x018e0c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyAnglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x018e120 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyAnglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x018e160 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyAnglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x018e170 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyAnglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x018e1a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyAnglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x018e780 _ZN11EnemyAngler14staticTypeInfoEv
// 0x018e7d0 _ZNK15DerivedTypeInfoI12Type_1cae200E9isDerivedEPK8TypeInfo
// 0x018e820 _ZN12Type_1cae20014staticTypeInfoEv
// 0x018e8c0 _ZN12Type_1cae2009checkTypeEPK8TypeInfo
// 0x01a30e0 _ZNSt3__120__shared_ptr_emplaceI11EnemyAnglerNS_9allocatorIS1_EEED2Ev
// 0x01a3110 _ZNSt3__120__shared_ptr_emplaceI11EnemyAnglerNS_9allocatorIS1_EEED0Ev
// 0x01a3150 _ZNSt3__120__shared_ptr_emplaceI11EnemyAnglerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x01a3160 _ZNSt3__120__shared_ptr_emplaceI11EnemyAnglerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae1e0 : Type_1cab400 {
    Type_1cae1e0();
    TYPE_INFO(Type_1cae1e0, Type_1cab400);
};

struct Type_1cae200 : Type_1cae1e0 {
    Type_1cae200() {}
    TYPE_INFO(Type_1cae200, Type_1cae1e0);
};

struct EnemyAngler : Type_1cae200 {
    EnemyAngler();
    explicit EnemyAngler(const ActorInit& init);  // 0x01880f0
    TYPE_INFO(EnemyAngler, Type_1cae200);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyAngler() override;
    void update();
    char _b0[0x1690];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyAngler, EnemyAngler>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyAngler::EnemyAngler() {}
DEFINE_REGISTER_SELF(EnemyAngler)
