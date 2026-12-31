// 0x04ae7e0 _Z11createActorIL9ActorKind89E18EnemyMasterStalfonENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x04ae920 _ZN12ActorFactory6createI18EnemyMasterStalfonEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x04aed50 _ZNSt3__110shared_ptrI18EnemyMasterStalfonED2Ev
// 0x04aedb0 _Z9makeActorI18EnemyMasterStalfonENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x04aee50 _ZNSt3__110shared_ptrI18EnemyMasterStalfonE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x04b8a90 _ZNK18EnemyMasterStalfon6isTypeEPK8TypeInfo
// 0x04b8ae0 _ZNK18EnemyMasterStalfon8typeInfoEv
// 0x04b8b00 _ZN18EnemyMasterStalfon12registerSelfEv
// 0x04b9da0 _Z6lockAsI18EnemyMasterStalfon11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04baa30 _ZN18EnemyMasterStalfon14staticTypeInfoEv
// 0x04baa80 _ZNK15DerivedTypeInfoI12Type_1cafd60E9isDerivedEPK8TypeInfo
// 0x04baad0 _ZN12Type_1cafd6014staticTypeInfoEv
// 0x04bab70 _ZN10UpdateList3addI18EnemyMasterStalfonEEvRKNSt3__110shared_ptrIT_EE
// 0x04bac80 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyMasterStalfonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x04baca0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyMasterStalfonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x04bace0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyMasterStalfonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x04bad40 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyMasterStalfonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x04bad80 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyMasterStalfonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x04bad90 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyMasterStalfonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x04badc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyMasterStalfonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x04bb7f0 _ZN12Type_1cafd609checkTypeEPK8TypeInfo
// 0x04cb8c0 _ZNSt3__120__shared_ptr_emplaceI18EnemyMasterStalfonNS_9allocatorIS1_EEED2Ev
// 0x04cb8f0 _ZNSt3__120__shared_ptr_emplaceI18EnemyMasterStalfonNS_9allocatorIS1_EEED0Ev
// 0x04cb930 _ZNSt3__120__shared_ptr_emplaceI18EnemyMasterStalfonNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x04cb940 _ZNSt3__120__shared_ptr_emplaceI18EnemyMasterStalfonNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cafd40 : Type_1cab400 {
    Type_1cafd40();
    TYPE_INFO(Type_1cafd40, Type_1cab400);
};

struct Type_1cafd60 : Type_1cafd40 {
    Type_1cafd60() {}
    TYPE_INFO(Type_1cafd60, Type_1cafd40);
};

struct EnemyMasterStalfon final : Type_1cafd60 {
    EnemyMasterStalfon();
    explicit EnemyMasterStalfon(const ActorInit& init);  // 0x04aef80
    TYPE_INFO(EnemyMasterStalfon, Type_1cafd60);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyMasterStalfon() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1730];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyMasterStalfon, EnemyMasterStalfon>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyMasterStalfon::EnemyMasterStalfon() {}
DEFINE_REGISTER_SELF(EnemyMasterStalfon)
