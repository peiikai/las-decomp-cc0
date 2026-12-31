// 0x03dd260 _Z11createActorIL9ActorKind88E17EnemyHiploopHoverENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x03dd3a0 _ZN12ActorFactory6createI17EnemyHiploopHoverEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x03dd7d0 _ZNSt3__110shared_ptrI17EnemyHiploopHoverED2Ev
// 0x03dd830 _Z9makeActorI17EnemyHiploopHoverENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x03dd8d0 _ZNSt3__110shared_ptrI17EnemyHiploopHoverE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x03e4a30 _ZNK17EnemyHiploopHover6isTypeEPK8TypeInfo
// 0x03e4a80 _ZNK17EnemyHiploopHover8typeInfoEv
// 0x03e4aa0 _ZN17EnemyHiploopHover12registerSelfEv
// 0x03e6800 _ZN17EnemyHiploopHover14staticTypeInfoEv
// 0x03e6850 _ZNK15DerivedTypeInfoI12Type_1caf570E9isDerivedEPK8TypeInfo
// 0x03e68a0 _ZN12Type_1caf57014staticTypeInfoEv
// 0x03e6940 _ZN10UpdateList3addI17EnemyHiploopHoverEEvRKNSt3__110shared_ptrIT_EE
// 0x03e6a50 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyHiploopHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x03e6a70 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyHiploopHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x03e6ab0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17EnemyHiploopHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x03e6b10 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17EnemyHiploopHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x03e6b50 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyHiploopHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x03e6b60 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyHiploopHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x03e6b90 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyHiploopHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x03e6e50 _ZN12Type_1caf5709checkTypeEPK8TypeInfo
// 0x03f5180 _ZNSt3__120__shared_ptr_emplaceI17EnemyHiploopHoverNS_9allocatorIS1_EEED2Ev
// 0x03f51b0 _ZNSt3__120__shared_ptr_emplaceI17EnemyHiploopHoverNS_9allocatorIS1_EEED0Ev
// 0x03f51f0 _ZNSt3__120__shared_ptr_emplaceI17EnemyHiploopHoverNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x03f5200 _ZNSt3__120__shared_ptr_emplaceI17EnemyHiploopHoverNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf550 : Type_1cab400 {
    Type_1caf550();
    TYPE_INFO(Type_1caf550, Type_1cab400);
};

struct Type_1caf570 : Type_1caf550 {
    Type_1caf570() {}
    TYPE_INFO(Type_1caf570, Type_1caf550);
};

struct EnemyHiploopHover final : Type_1caf570 {
    EnemyHiploopHover();
    explicit EnemyHiploopHover(const ActorInit& init);  // 0x03dda00
    TYPE_INFO(EnemyHiploopHover, Type_1caf570);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyHiploopHover() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1750];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyHiploopHover, EnemyHiploopHover>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyHiploopHover::EnemyHiploopHover() {}
DEFINE_REGISTER_SELF(EnemyHiploopHover)
