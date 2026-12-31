// 0x0381420 _Z11createActorIL9ActorKind90E10EnemyGohmaENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0381560 _ZN12ActorFactory6createI10EnemyGohmaEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0381990 _ZNSt3__110shared_ptrI10EnemyGohmaED2Ev
// 0x03819f0 _Z9makeActorI10EnemyGohmaENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0381a90 _ZNSt3__110shared_ptrI10EnemyGohmaE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x038b460 _ZNK10EnemyGohma6isTypeEPK8TypeInfo
// 0x038b4b0 _ZNK10EnemyGohma8typeInfoEv
// 0x038b4d0 _ZN10EnemyGohma12registerSelfEv
// 0x038c9e0 _Z6lockAsI10EnemyGohma11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x038d9f0 _ZN10EnemyGohma14staticTypeInfoEv
// 0x038da40 _ZNK15DerivedTypeInfoI12Type_1caf310E9isDerivedEPK8TypeInfo
// 0x038da90 _ZN12Type_1caf31014staticTypeInfoEv
// 0x038db30 _ZN10UpdateList3addI10EnemyGohmaEEvRKNSt3__110shared_ptrIT_EE
// 0x038dc40 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGohmaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x038dc60 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGohmaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x038dca0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyGohmaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x038dd00 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyGohmaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x038dd40 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGohmaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x038dd50 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGohmaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x038dd80 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGohmaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x038e6e0 _ZN12Type_1caf3109checkTypeEPK8TypeInfo
// 0x039e540 _ZNSt3__120__shared_ptr_emplaceI10EnemyGohmaNS_9allocatorIS1_EEED2Ev
// 0x039e570 _ZNSt3__120__shared_ptr_emplaceI10EnemyGohmaNS_9allocatorIS1_EEED0Ev
// 0x039e5b0 _ZNSt3__120__shared_ptr_emplaceI10EnemyGohmaNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x039e5c0 _ZNSt3__120__shared_ptr_emplaceI10EnemyGohmaNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf2f0 : Type_1cab400 {
    Type_1caf2f0();
    TYPE_INFO(Type_1caf2f0, Type_1cab400);
};

struct Type_1caf310 : Type_1caf2f0 {
    Type_1caf310() {}
    TYPE_INFO(Type_1caf310, Type_1caf2f0);
};

struct EnemyGohma final : Type_1caf310 {
    EnemyGohma();
    explicit EnemyGohma(const ActorInit& init);  // 0x0381bc0
    TYPE_INFO(EnemyGohma, Type_1caf310);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyGohma() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1780];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyGohma, EnemyGohma>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyGohma::EnemyGohma() {}
DEFINE_REGISTER_SELF(EnemyGohma)
