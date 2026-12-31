// 0x0263800 _Z11createActorIL9ActorKind91E14EnemyDeguArmosENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0263940 _ZN12ActorFactory6createI14EnemyDeguArmosEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0263d70 _ZNSt3__110shared_ptrI14EnemyDeguArmosED2Ev
// 0x0263dd0 _Z9makeActorI14EnemyDeguArmosENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0263e70 _ZNSt3__110shared_ptrI14EnemyDeguArmosE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x026a6d0 _ZNK14EnemyDeguArmos6isTypeEPK8TypeInfo
// 0x026a720 _ZNK14EnemyDeguArmos8typeInfoEv
// 0x026a740 _ZN14EnemyDeguArmos12registerSelfEv
// 0x026cef0 _ZN14EnemyDeguArmos14staticTypeInfoEv
// 0x026cf40 _ZNK15DerivedTypeInfoI12Type_1cae9b0E9isDerivedEPK8TypeInfo
// 0x026cf90 _ZN12Type_1cae9b014staticTypeInfoEv
// 0x026d030 _ZN10UpdateList3addI14EnemyDeguArmosEEvRKNSt3__110shared_ptrIT_EE
// 0x026d140 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguArmosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x026d160 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguArmosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x026d1a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguArmosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x026d200 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguArmosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x026d240 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguArmosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x026d250 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguArmosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x026d280 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyDeguArmosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x026d5f0 _ZN12Type_1cae9b09checkTypeEPK8TypeInfo
// 0x02790c0 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeguArmosNS_9allocatorIS1_EEED2Ev
// 0x02790f0 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeguArmosNS_9allocatorIS1_EEED0Ev
// 0x0279130 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeguArmosNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0279140 _ZNSt3__120__shared_ptr_emplaceI14EnemyDeguArmosNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae990 : Type_1cab400 {
    Type_1cae990();
    TYPE_INFO(Type_1cae990, Type_1cab400);
};

struct Type_1cae9b0 : Type_1cae990 {
    Type_1cae9b0() {}
    TYPE_INFO(Type_1cae9b0, Type_1cae990);
};

struct EnemyDeguArmos final : Type_1cae9b0 {
    EnemyDeguArmos();
    explicit EnemyDeguArmos(const ActorInit& init);  // 0x0263fa0
    TYPE_INFO(EnemyDeguArmos, Type_1cae9b0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDeguArmos() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1730];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDeguArmos, EnemyDeguArmos>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDeguArmos::EnemyDeguArmos() {}
DEFINE_REGISTER_SELF(EnemyDeguArmos)
