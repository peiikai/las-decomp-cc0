// 0x0330150 _Z11createActorIL9ActorKind98E12EnemyDonPawnENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0330290 _ZN12ActorFactory6createI12EnemyDonPawnEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x03306c0 _ZNSt3__110shared_ptrI12EnemyDonPawnED2Ev
// 0x0330720 _Z9makeActorI12EnemyDonPawnENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x03307c0 _ZNSt3__110shared_ptrI12EnemyDonPawnE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0335220 _ZNK12EnemyDonPawn6isTypeEPK8TypeInfo
// 0x0335270 _ZNK12EnemyDonPawn8typeInfoEv
// 0x0335290 _ZN12EnemyDonPawn12registerSelfEv
// 0x03364b0 _Z6lockAsI12EnemyDonPawn11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03365e0 _ZN12EnemyDonPawn14staticTypeInfoEv
// 0x0336630 _ZNK15DerivedTypeInfoI12Type_1caefd0E9isDerivedEPK8TypeInfo
// 0x0336680 _ZN12Type_1caefd014staticTypeInfoEv
// 0x0336720 _ZN10UpdateList3addI12EnemyDonPawnEEvRKNSt3__110shared_ptrIT_EE
// 0x0336830 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDonPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0336850 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDonPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0336890 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyDonPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x03368f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyDonPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0336930 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDonPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0336940 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDonPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0336970 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDonPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0339cf0 _ZN12Type_1caefd09checkTypeEPK8TypeInfo
// 0x034a460 _ZNSt3__120__shared_ptr_emplaceI12EnemyDonPawnNS_9allocatorIS1_EEED2Ev
// 0x034a490 _ZNSt3__120__shared_ptr_emplaceI12EnemyDonPawnNS_9allocatorIS1_EEED0Ev
// 0x034a4d0 _ZNSt3__120__shared_ptr_emplaceI12EnemyDonPawnNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x034a4e0 _ZNSt3__120__shared_ptr_emplaceI12EnemyDonPawnNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caefb0 : Type_1cab400 {
    Type_1caefb0();
    TYPE_INFO(Type_1caefb0, Type_1cab400);
};

struct Type_1caefd0 : Type_1caefb0 {
    Type_1caefd0() {}
    TYPE_INFO(Type_1caefd0, Type_1caefb0);
};

struct EnemyDonPawn final : Type_1caefd0 {
    EnemyDonPawn();
    explicit EnemyDonPawn(const ActorInit& init);  // 0x03308f0
    TYPE_INFO(EnemyDonPawn, Type_1caefd0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDonPawn() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x15f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDonPawn, EnemyDonPawn>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDonPawn::EnemyDonPawn() {}
DEFINE_REGISTER_SELF(EnemyDonPawn)
