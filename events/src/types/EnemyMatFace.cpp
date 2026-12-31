// 0x0079d20 _ZNSt3__110shared_ptrI12EnemyMatFaceED2Ev
// 0x007b820 _ZN12EnemyMatFace14staticTypeInfoEv
// 0x007b870 _ZNK15DerivedTypeInfoI12Type_1cab760E9isDerivedEPK8TypeInfo
// 0x007b8c0 _ZN12Type_1cab76014staticTypeInfoEv
// 0x04cbb20 _Z11createActorIL9ActorKind104E12EnemyMatFaceENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x04cbc60 _ZN12ActorFactory6createI12EnemyMatFaceEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x04cc090 _Z9makeActorI12EnemyMatFaceENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x04cc130 _ZNSt3__110shared_ptrI12EnemyMatFaceE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x04d1220 _ZNSt3__120__shared_ptr_emplaceI12EnemyMatFaceNS_9allocatorIS1_EEED2Ev
// 0x04d1250 _ZNSt3__120__shared_ptr_emplaceI12EnemyMatFaceNS_9allocatorIS1_EEED0Ev
// 0x04d1290 _ZNSt3__120__shared_ptr_emplaceI12EnemyMatFaceNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x04d12a0 _ZNSt3__120__shared_ptr_emplaceI12EnemyMatFaceNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x04d3440 _Z6lockAsI12EnemyMatFace11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04e26d0 _ZNK12EnemyMatFace6isTypeEPK8TypeInfo
// 0x04e2720 _ZN12Type_1cab7609checkTypeEPK8TypeInfo
// 0x04e28b0 _ZNK12EnemyMatFace8typeInfoEv
// 0x04e28d0 _ZN12EnemyMatFace12registerSelfEv
// 0x04e29a0 _ZN10UpdateList3addI12EnemyMatFaceEEvRKNSt3__110shared_ptrIT_EE
// 0x04e2ab0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyMatFaceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x04e2ad0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyMatFaceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x04e2b10 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyMatFaceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x04e2b70 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyMatFaceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x04e2bb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyMatFaceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x04e2bc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyMatFaceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x04e2bf0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyMatFaceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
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

struct Type_1cab770 : Type_1cab400 {
    Type_1cab770();
    TYPE_INFO(Type_1cab770, Type_1cab400);
};

struct Type_1cab760 : Type_1cab770 {
    Type_1cab760() {}
    TYPE_INFO(Type_1cab760, Type_1cab770);
};

struct EnemyMatFace final : Type_1cab760 {
    EnemyMatFace();
    explicit EnemyMatFace(const ActorInit& init);  // 0x04cc260
    TYPE_INFO(EnemyMatFace, Type_1cab760);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyMatFace() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1710];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyMatFace, EnemyMatFace>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyMatFace::EnemyMatFace() {}
DEFINE_REGISTER_SELF(EnemyMatFace)
