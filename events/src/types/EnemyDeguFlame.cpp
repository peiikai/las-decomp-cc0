// 0x0279320 _Z11createActorIL9ActorKind106E14EnemyDeguFlameENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0279460 _ZN12ActorFactory6createI14EnemyDeguFlameEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0279890 _ZNSt3__110shared_ptrI14EnemyDeguFlameED2Ev
// 0x02798f0 _Z9makeActorI14EnemyDeguFlameENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0279990 _ZNSt3__110shared_ptrI14EnemyDeguFlameE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x027e2c0 _ZNK14EnemyDeguFlame6isTypeEPK8TypeInfo
// 0x027e310 _ZNK14EnemyDeguFlame8typeInfoEv
// 0x027e330 _ZN14EnemyDeguFlame12registerSelfEv
// 0x027f2a0 _ZN10UpdateList3addI14EnemyDeguFlameEEvRKNSt3__110shared_ptrIT_EE
// 0x027f3b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguFlameEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x027f3d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguFlameEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x027f410 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguFlameEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x027f470 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguFlameEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x027f4b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguFlameEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x027f4c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguFlameEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x027f4f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguFlameEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x027fc20 _ZN14EnemyDeguFlame14staticTypeInfoEv
// 0x027fc70 _ZNK15DerivedTypeInfoI12Type_1caebe0E9isDerivedEPK8TypeInfo
// 0x027fcc0 _ZN12Type_1caebe014staticTypeInfoEv
// 0x027fd60 _ZN12Type_1caebe09checkTypeEPK8TypeInfo
// 0x0293ad0 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeguFlameNS_9allocatorIS1_EEED2Ev
// 0x0293b00 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeguFlameNS_9allocatorIS1_EEED0Ev
// 0x0293b40 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeguFlameNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0293b50 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeguFlameNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caebb0 : Type_1cab400 {
    Type_1caebb0();
    TYPE_INFO(Type_1caebb0, Type_1cab400);
};

struct Type_1caebe0 : Type_1caebb0 {
    Type_1caebe0() {}
    TYPE_INFO(Type_1caebe0, Type_1caebb0);
};

struct EnemyDeguFlame final : Type_1caebe0 {
    EnemyDeguFlame();
    explicit EnemyDeguFlame(const ActorInit& init);  // 0x0279ac0
    TYPE_INFO(EnemyDeguFlame, Type_1caebe0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDeguFlame() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x16f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDeguFlame, EnemyDeguFlame>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDeguFlame::EnemyDeguFlame() {}
DEFINE_REGISTER_SELF(EnemyDeguFlame)
