// 0x01e1b70 _ZN21EnemyBonePutterBounce14staticTypeInfoEv
// 0x01e1cf0 _ZNSt3__110shared_ptrI21EnemyBonePutterBounceED2Ev
// 0x01e1ee0 _ZNK15DerivedTypeInfoI12Type_1cae5e0E9isDerivedEPK8TypeInfo
// 0x01e1f30 _ZN12Type_1cae5e014staticTypeInfoEv
// 0x01e8a10 _Z11createActorIL9ActorKind73E21EnemyBonePutterBounceENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x01e8b50 _ZN12ActorFactory6createI21EnemyBonePutterBounceEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x01e8f80 _Z9makeActorI21EnemyBonePutterBounceENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x01e9020 _ZNSt3__110shared_ptrI21EnemyBonePutterBounceE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x01ebc10 _ZNK21EnemyBonePutterBounce6isTypeEPK8TypeInfo
// 0x01ebc60 _ZNK21EnemyBonePutterBounce8typeInfoEv
// 0x01ebc80 _ZN21EnemyBonePutterBounce12registerSelfEv
// 0x01eda80 _Z6lockAsI21EnemyBonePutterBounce11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01edbb0 _ZN10UpdateList3addI21EnemyBonePutterBounceEEvRKNSt3__110shared_ptrIT_EE
// 0x01edcc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyBonePutterBounceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x01edce0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyBonePutterBounceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x01edd20 _ZNKSt3__110__function6__funcIZN10UpdateList3addI21EnemyBonePutterBounceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x01edd80 _ZNKSt3__110__function6__funcIZN10UpdateList3addI21EnemyBonePutterBounceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x01eddc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyBonePutterBounceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x01eddd0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyBonePutterBounceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x01ede00 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyBonePutterBounceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x01ee3e0 _ZN12Type_1cae5e09checkTypeEPK8TypeInfo
// 0x01f3b30 _ZNSt3__120__shared_ptr_emplaceI21EnemyBonePutterBounceNS_9allocatorIS1_EEED2Ev
// 0x01f3b60 _ZNSt3__120__shared_ptr_emplaceI21EnemyBonePutterBounceNS_9allocatorIS1_EEED0Ev
// 0x01f3ba0 _ZNSt3__120__shared_ptr_emplaceI21EnemyBonePutterBounceNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x01f3bb0 _ZNSt3__120__shared_ptr_emplaceI21EnemyBonePutterBounceNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae5f0 : Type_1cab400 {
    Type_1cae5f0();
    TYPE_INFO(Type_1cae5f0, Type_1cab400);
};

struct Type_1cae5e0 : Type_1cae5f0 {
    Type_1cae5e0() {}
    TYPE_INFO(Type_1cae5e0, Type_1cae5f0);
};

struct EnemyBonePutterBounce final : Type_1cae5e0 {
    EnemyBonePutterBounce();
    explicit EnemyBonePutterBounce(const ActorInit& init);  // 0x01e9150
    TYPE_INFO(EnemyBonePutterBounce, Type_1cae5e0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyBonePutterBounce() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1410];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyBonePutterBounce, EnemyBonePutterBounce>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyBonePutterBounce::EnemyBonePutterBounce() {}
DEFINE_REGISTER_SELF(EnemyBonePutterBounce)
