// 0x0478640 _Z11createActorIL9ActorKind87E12EnemyLanmolaENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0478780 _ZN12ActorFactory6createI12EnemyLanmolaEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0478bb0 _ZNSt3__110shared_ptrI12EnemyLanmolaED2Ev
// 0x0478c10 _Z9makeActorI12EnemyLanmolaENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0478cb0 _ZNSt3__110shared_ptrI12EnemyLanmolaE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x047c500 _ZNK12EnemyLanmola6isTypeEPK8TypeInfo
// 0x047c550 _ZNK12EnemyLanmola8typeInfoEv
// 0x047c570 _ZN12EnemyLanmola12registerSelfEv
// 0x047d390 _Z6lockAsI12EnemyLanmola11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x047d4c0 _ZN10UpdateList3addI12EnemyLanmolaEEvRKNSt3__110shared_ptrIT_EE
// 0x047d5d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x047d5f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x047d630 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x047d690 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x047d6d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x047d6e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x047d710 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x047dfa0 _ZN12EnemyLanmola14staticTypeInfoEv
// 0x047dff0 _ZNK15DerivedTypeInfoI12Type_1cafc20E9isDerivedEPK8TypeInfo
// 0x047e040 _ZN12Type_1cafc2014staticTypeInfoEv
// 0x047e130 _ZN12Type_1cafc209checkTypeEPK8TypeInfo
// 0x0495e50 _ZNSt3__120__shared_ptr_emplaceI12EnemyLanmolaNS_9allocatorIS1_EEED2Ev
// 0x0495e80 _ZNSt3__120__shared_ptr_emplaceI12EnemyLanmolaNS_9allocatorIS1_EEED0Ev
// 0x0495ec0 _ZNSt3__120__shared_ptr_emplaceI12EnemyLanmolaNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0495ed0 _ZNSt3__120__shared_ptr_emplaceI12EnemyLanmolaNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cafc30 : Type_1cab400 {
    Type_1cafc30();
    TYPE_INFO(Type_1cafc30, Type_1cab400);
};

struct Type_1cafc20 : Type_1cafc30 {
    Type_1cafc20() {}
    TYPE_INFO(Type_1cafc20, Type_1cafc30);
};

struct EnemyLanmola final : Type_1cafc20 {
    EnemyLanmola();
    explicit EnemyLanmola(const ActorInit& init);  // 0x0478de0
    TYPE_INFO(EnemyLanmola, Type_1cafc20);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyLanmola() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x14f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyLanmola, EnemyLanmola>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyLanmola::EnemyLanmola() {}
DEFINE_REGISTER_SELF(EnemyLanmola)
