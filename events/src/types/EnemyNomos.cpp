// 0x0542560 _Z11createActorIL9ActorKind11E10EnemyNomosENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x05426a0 _ZN12ActorFactory6createI10EnemyNomosEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0542ad0 _ZNSt3__110shared_ptrI10EnemyNomosED2Ev
// 0x0542b30 _Z9makeActorI10EnemyNomosENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0542bd0 _ZNSt3__110shared_ptrI10EnemyNomosE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0547870 _ZNK10EnemyNomos6isTypeEPK8TypeInfo
// 0x05478c0 _ZNK10EnemyNomos8typeInfoEv
// 0x05478e0 _ZN10EnemyNomos12registerSelfEv
// 0x0547f60 _Z6lockAsI10EnemyNomos11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0548090 _ZN10UpdateList3addI10EnemyNomosEEvRKNSt3__110shared_ptrIT_EE
// 0x05481a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyNomosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x05481c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyNomosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0548200 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyNomosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0548260 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyNomosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x05482a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyNomosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x05482b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyNomosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x05482e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyNomosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0548780 _ZN10EnemyNomos14staticTypeInfoEv
// 0x05487d0 _ZNK15DerivedTypeInfoI12Type_1cb0050E9isDerivedEPK8TypeInfo
// 0x0548820 _ZN12Type_1cb005014staticTypeInfoEv
// 0x05488c0 _ZN12Type_1cb00509checkTypeEPK8TypeInfo
// 0x054e010 _ZNSt3__120__shared_ptr_emplaceI10EnemyNomosNS_9allocatorIS1_EEED2Ev
// 0x054e040 _ZNSt3__120__shared_ptr_emplaceI10EnemyNomosNS_9allocatorIS1_EEED0Ev
// 0x054e080 _ZNSt3__120__shared_ptr_emplaceI10EnemyNomosNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x054e090 _ZNSt3__120__shared_ptr_emplaceI10EnemyNomosNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0030 : Type_1cab400 {
    Type_1cb0030();
    TYPE_INFO(Type_1cb0030, Type_1cab400);
};

struct Type_1cb0050 : Type_1cb0030 {
    Type_1cb0050() {}
    TYPE_INFO(Type_1cb0050, Type_1cb0030);
};

struct EnemyNomos final : Type_1cb0050 {
    EnemyNomos();
    explicit EnemyNomos(const ActorInit& init);  // 0x0542d00
    TYPE_INFO(EnemyNomos, Type_1cb0050);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyNomos() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1480];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyNomos, EnemyNomos>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyNomos::EnemyNomos() {}
DEFINE_REGISTER_SELF(EnemyNomos)
