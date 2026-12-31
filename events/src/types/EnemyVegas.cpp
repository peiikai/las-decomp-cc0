// 0x0751590 _Z11createActorIL9ActorKind41E10EnemyVegasENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x07516d0 _ZN12ActorFactory6createI10EnemyVegasEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0751b00 _ZNSt3__110shared_ptrI10EnemyVegasED2Ev
// 0x0751b60 _Z9makeActorI10EnemyVegasENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0751c00 _ZNSt3__110shared_ptrI10EnemyVegasE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0754d80 _ZNK10EnemyVegas6isTypeEPK8TypeInfo
// 0x0754dd0 _ZNK10EnemyVegas8typeInfoEv
// 0x0754df0 _ZN10EnemyVegas12registerSelfEv
// 0x0755ca0 _Z6lockAsI10EnemyVegas11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0755dd0 _ZN10UpdateList3addI10EnemyVegasEEvRKNSt3__110shared_ptrIT_EE
// 0x0755ee0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyVegasEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0755f00 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyVegasEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0755f40 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyVegasEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0755fa0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyVegasEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0755fe0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyVegasEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0755ff0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyVegasEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0756020 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyVegasEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0756320 _ZN10EnemyVegas14staticTypeInfoEv
// 0x0756370 _ZNK15DerivedTypeInfoI12Type_1cb15b0E9isDerivedEPK8TypeInfo
// 0x07563c0 _ZN12Type_1cb15b014staticTypeInfoEv
// 0x07564b0 _ZN12Type_1cb15b09checkTypeEPK8TypeInfo
// 0x075bbe0 _ZNSt3__120__shared_ptr_emplaceI10EnemyVegasNS_9allocatorIS1_EEED2Ev
// 0x075bc10 _ZNSt3__120__shared_ptr_emplaceI10EnemyVegasNS_9allocatorIS1_EEED0Ev
// 0x075bc50 _ZNSt3__120__shared_ptr_emplaceI10EnemyVegasNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x075bc60 _ZNSt3__120__shared_ptr_emplaceI10EnemyVegasNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb15c0 : Type_1cab400 {
    Type_1cb15c0();
    TYPE_INFO(Type_1cb15c0, Type_1cab400);
};

struct Type_1cb15b0 : Type_1cb15c0 {
    Type_1cb15b0() {}
    TYPE_INFO(Type_1cb15b0, Type_1cb15c0);
};

struct EnemyVegas final : Type_1cb15b0 {
    EnemyVegas();
    explicit EnemyVegas(const ActorInit& init);  // 0x0751d30
    TYPE_INFO(EnemyVegas, Type_1cb15b0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyVegas() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x14b0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyVegas, EnemyVegas>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyVegas::EnemyVegas() {}
DEFINE_REGISTER_SELF(EnemyVegas)
