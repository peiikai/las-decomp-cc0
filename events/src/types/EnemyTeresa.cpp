// 0x07076e0 _Z11createActorIL9ActorKind80E11EnemyTeresaENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0707820 _ZN12ActorFactory6createI11EnemyTeresaEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0707c50 _ZNSt3__110shared_ptrI11EnemyTeresaED2Ev
// 0x0707cb0 _Z9makeActorI11EnemyTeresaENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0707d50 _ZNSt3__110shared_ptrI11EnemyTeresaE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0709f80 _ZNK11EnemyTeresa6isTypeEPK8TypeInfo
// 0x0709fd0 _ZNK11EnemyTeresa8typeInfoEv
// 0x0709ff0 _ZN11EnemyTeresa12registerSelfEv
// 0x070a630 _Z6lockAsI11EnemyTeresa11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x070a760 _ZN10UpdateList3addI11EnemyTeresaEEvRKNSt3__110shared_ptrIT_EE
// 0x070a870 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTeresaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x070a890 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTeresaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x070a8d0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyTeresaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x070a930 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyTeresaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x070a970 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTeresaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x070a980 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTeresaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x070a9b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTeresaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x070ac10 _ZN11EnemyTeresa14staticTypeInfoEv
// 0x070ac60 _ZNK15DerivedTypeInfoI12Type_1cb1300E9isDerivedEPK8TypeInfo
// 0x070acb0 _ZN12Type_1cb130014staticTypeInfoEv
// 0x070ad50 _ZN12Type_1cb13009checkTypeEPK8TypeInfo
// 0x0714700 _ZNSt3__120__shared_ptr_emplaceI11EnemyTeresaNS_9allocatorIS1_EEED2Ev
// 0x0714730 _ZNSt3__120__shared_ptr_emplaceI11EnemyTeresaNS_9allocatorIS1_EEED0Ev
// 0x0714770 _ZNSt3__120__shared_ptr_emplaceI11EnemyTeresaNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0714780 _ZNSt3__120__shared_ptr_emplaceI11EnemyTeresaNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb12e0 : Type_1cab400 {
    Type_1cb12e0();
    TYPE_INFO(Type_1cb12e0, Type_1cab400);
};

struct Type_1cb1300 : Type_1cb12e0 {
    Type_1cb1300() {}
    TYPE_INFO(Type_1cb1300, Type_1cb12e0);
};

struct EnemyTeresa final : Type_1cb1300 {
    EnemyTeresa();
    explicit EnemyTeresa(const ActorInit& init);  // 0x0707e80
    TYPE_INFO(EnemyTeresa, Type_1cb1300);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyTeresa() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x14d0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyTeresa, EnemyTeresa>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyTeresa::EnemyTeresa() {}
DEFINE_REGISTER_SELF(EnemyTeresa)
