// 0x0093d60 _ZNK15DerivedTypeInfoI12Type_1cab898E9isDerivedEPK8TypeInfo
// 0x07b8ef0 _Z11createActorIL9ActorKind25E13EnemyZoroZoroENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x07b9020 _ZN12ActorFactory6createI13EnemyZoroZoroEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x07b94d0 _Z9makeActorI13EnemyZoroZoroENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x07b9570 _ZNSt3__110shared_ptrI13EnemyZoroZoroE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x07bc6b0 _ZNK13EnemyZoroZoro6isTypeEPK8TypeInfo
// 0x07bc7a0 _ZNK13EnemyZoroZoro8typeInfoEv
// 0x07bc800 _ZN13EnemyZoroZoro12registerSelfEv
// 0x07bd220 _Z6lockAsI13EnemyZoroZoro11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x07bd380 _ZN10UpdateList3addI13EnemyZoroZoroEEvRKNSt3__110shared_ptrIT_EE
// 0x07bd4e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyZoroZoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x07bd550 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyZoroZoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x07bd5c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyZoroZoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x07bd620 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyZoroZoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x07bd660 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyZoroZoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x07bd6c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyZoroZoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x07bd720 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyZoroZoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x07c2ea0 _ZNSt3__120__shared_ptr_emplaceI13EnemyZoroZoroNS_9allocatorIS1_EEED2Ev
// 0x07c2ed0 _ZNSt3__120__shared_ptr_emplaceI13EnemyZoroZoroNS_9allocatorIS1_EEED0Ev
// 0x07c2f10 _ZNSt3__120__shared_ptr_emplaceI13EnemyZoroZoroNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x07c2f20 _ZNSt3__120__shared_ptr_emplaceI13EnemyZoroZoroNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cab8a8 : Type_1cab400 {
    Type_1cab8a8();
    TYPE_INFO(Type_1cab8a8, Type_1cab400);
};

struct Type_1cab898 : Type_1cab8a8 {
    Type_1cab898() {}
    TYPE_INFO(Type_1cab898, Type_1cab8a8);
};

struct EnemyZoroZoro final : Type_1cab898 {
    EnemyZoroZoro();
    explicit EnemyZoroZoro(const ActorInit& init);  // 0x07b96a0
    TYPE_INFO(EnemyZoroZoro, Type_1cab898);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyZoroZoro() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1490];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyZoroZoro, EnemyZoroZoro>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyZoroZoro::EnemyZoroZoro() {}
DEFINE_REGISTER_SELF(EnemyZoroZoro)
