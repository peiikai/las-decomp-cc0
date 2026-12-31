// 0x04e2dd0 _Z11createActorIL9ActorKind95E15EnemyMightPunchENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x04e2f10 _ZN12ActorFactory6createI15EnemyMightPunchEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x04e3340 _ZNSt3__110shared_ptrI15EnemyMightPunchED2Ev
// 0x04e33a0 _Z9makeActorI15EnemyMightPunchENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x04e3440 _ZNSt3__110shared_ptrI15EnemyMightPunchE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x04eb650 _ZNK15EnemyMightPunch6isTypeEPK8TypeInfo
// 0x04eb6a0 _ZNK15EnemyMightPunch8typeInfoEv
// 0x04eb6c0 _ZN15EnemyMightPunch12registerSelfEv
// 0x04ecd50 _Z6lockAsI15EnemyMightPunch11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04ed9b0 _ZN15EnemyMightPunch14staticTypeInfoEv
// 0x04eda00 _ZNK15DerivedTypeInfoI12Type_1cafe40E9isDerivedEPK8TypeInfo
// 0x04eda50 _ZN12Type_1cafe4014staticTypeInfoEv
// 0x04edaf0 _ZN10UpdateList3addI15EnemyMightPunchEEvRKNSt3__110shared_ptrIT_EE
// 0x04edc00 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyMightPunchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x04edc20 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyMightPunchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x04edc60 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15EnemyMightPunchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x04edcc0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15EnemyMightPunchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x04edd00 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyMightPunchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x04edd10 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyMightPunchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x04edd40 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyMightPunchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x04ee6f0 _ZN12Type_1cafe409checkTypeEPK8TypeInfo
// 0x04fba00 _ZNSt3__120__shared_ptr_emplaceI15EnemyMightPunchNS_9allocatorIS1_EEED2Ev
// 0x04fba30 _ZNSt3__120__shared_ptr_emplaceI15EnemyMightPunchNS_9allocatorIS1_EEED0Ev
// 0x04fba70 _ZNSt3__120__shared_ptr_emplaceI15EnemyMightPunchNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x04fba80 _ZNSt3__120__shared_ptr_emplaceI15EnemyMightPunchNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cafe20 : Type_1cab400 {
    Type_1cafe20();
    TYPE_INFO(Type_1cafe20, Type_1cab400);
};

struct Type_1cafe40 : Type_1cafe20 {
    Type_1cafe40() {}
    TYPE_INFO(Type_1cafe40, Type_1cafe20);
};

struct EnemyMightPunch final : Type_1cafe40 {
    EnemyMightPunch();
    explicit EnemyMightPunch(const ActorInit& init);  // 0x04e3570
    TYPE_INFO(EnemyMightPunch, Type_1cafe40);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyMightPunch() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x14a0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyMightPunch, EnemyMightPunch>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyMightPunch::EnemyMightPunch() {}
DEFINE_REGISTER_SELF(EnemyMightPunch)
