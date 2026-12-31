// 0x0356c10 _Z11createActorIL9ActorKind71E10EnemyGessoENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0356d50 _ZN12ActorFactory6createI10EnemyGessoEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0357180 _ZNSt3__110shared_ptrI10EnemyGessoED2Ev
// 0x03571e0 _Z9makeActorI10EnemyGessoENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0357280 _ZNSt3__110shared_ptrI10EnemyGessoE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0359510 _ZNK10EnemyGesso6isTypeEPK8TypeInfo
// 0x0359560 _ZNK10EnemyGesso8typeInfoEv
// 0x0359580 _ZN10EnemyGesso12registerSelfEv
// 0x0359980 _Z6lockAsI10EnemyGesso11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0359ab0 _ZN10UpdateList3addI10EnemyGessoEEvRKNSt3__110shared_ptrIT_EE
// 0x0359bc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0359be0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0359c20 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0359c80 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0359cc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0359cd0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0359d00 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0359f60 _ZN10EnemyGesso14staticTypeInfoEv
// 0x0359fb0 _ZNK15DerivedTypeInfoI12Type_1caf108E9isDerivedEPK8TypeInfo
// 0x035a000 _ZN12Type_1caf10814staticTypeInfoEv
// 0x035a0a0 _ZN12Type_1caf1089checkTypeEPK8TypeInfo
// 0x0361ac0 _ZNSt3__120__shared_ptr_emplaceI10EnemyGessoNS_9allocatorIS1_EEED2Ev
// 0x0361af0 _ZNSt3__120__shared_ptr_emplaceI10EnemyGessoNS_9allocatorIS1_EEED0Ev
// 0x0361b30 _ZNSt3__120__shared_ptr_emplaceI10EnemyGessoNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0361b40 _ZNSt3__120__shared_ptr_emplaceI10EnemyGessoNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf0e8 : Type_1cab400 {
    Type_1caf0e8();
    TYPE_INFO(Type_1caf0e8, Type_1cab400);
};

struct Type_1caf108 : Type_1caf0e8 {
    Type_1caf108() {}
    TYPE_INFO(Type_1caf108, Type_1caf0e8);
};

struct EnemyGesso final : Type_1caf108 {
    EnemyGesso();
    explicit EnemyGesso(const ActorInit& init);  // 0x03573b0
    TYPE_INFO(EnemyGesso, Type_1caf108);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyGesso() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x13f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyGesso, EnemyGesso>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyGesso::EnemyGesso() {}
DEFINE_REGISTER_SELF(EnemyGesso)
