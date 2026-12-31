// 0x0565530 _Z11createActorIL9ActorKind36E9EnemyPawnENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0565670 _ZN12ActorFactory6createI9EnemyPawnEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0565aa0 _ZNSt3__110shared_ptrI9EnemyPawnED2Ev
// 0x0565b00 _Z9makeActorI9EnemyPawnENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0565ba0 _ZNSt3__110shared_ptrI9EnemyPawnE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0569540 _ZNK9EnemyPawn6isTypeEPK8TypeInfo
// 0x0569590 _ZNK9EnemyPawn8typeInfoEv
// 0x05695b0 _ZN9EnemyPawn12registerSelfEv
// 0x0569a00 _Z6lockAsI9EnemyPawn11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0569b30 _ZN10UpdateList3addI9EnemyPawnEEvRKNSt3__110shared_ptrIT_EE
// 0x0569c40 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0569c60 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0569ca0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9EnemyPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0569d00 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9EnemyPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0569d40 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0569d50 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0569d80 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyPawnEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x056a0c0 _ZN9EnemyPawn14staticTypeInfoEv
// 0x056a110 _ZNK15DerivedTypeInfoI12Type_1cb0148E9isDerivedEPK8TypeInfo
// 0x056a160 _ZN12Type_1cb014814staticTypeInfoEv
// 0x056a200 _ZN12Type_1cb01489checkTypeEPK8TypeInfo
// 0x056f1f0 _ZNSt3__120__shared_ptr_emplaceI9EnemyPawnNS_9allocatorIS1_EEED2Ev
// 0x056f220 _ZNSt3__120__shared_ptr_emplaceI9EnemyPawnNS_9allocatorIS1_EEED0Ev
// 0x056f260 _ZNSt3__120__shared_ptr_emplaceI9EnemyPawnNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x056f270 _ZNSt3__120__shared_ptr_emplaceI9EnemyPawnNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0128 : Type_1cab400 {
    Type_1cb0128();
    TYPE_INFO(Type_1cb0128, Type_1cab400);
};

struct Type_1cb0148 : Type_1cb0128 {
    Type_1cb0148() {}
    TYPE_INFO(Type_1cb0148, Type_1cb0128);
};

struct EnemyPawn final : Type_1cb0148 {
    EnemyPawn();
    explicit EnemyPawn(const ActorInit& init);  // 0x0565cd0
    TYPE_INFO(EnemyPawn, Type_1cb0148);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPawn() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1390];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPawn, EnemyPawn>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPawn::EnemyPawn() {}
DEFINE_REGISTER_SELF(EnemyPawn)
