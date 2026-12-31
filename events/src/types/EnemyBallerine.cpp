// 0x01b0620 _Z11createActorIL9ActorKind68E14EnemyBallerineENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x01b0760 _ZN12ActorFactory6createI14EnemyBallerineEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x01b0b90 _ZNSt3__110shared_ptrI14EnemyBallerineED2Ev
// 0x01b0bf0 _Z9makeActorI14EnemyBallerineENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x01b0c90 _ZNSt3__110shared_ptrI14EnemyBallerineE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x01b3760 _ZNK14EnemyBallerine6isTypeEPK8TypeInfo
// 0x01b37b0 _ZNK14EnemyBallerine8typeInfoEv
// 0x01b37d0 _ZN14EnemyBallerine12registerSelfEv
// 0x01b4430 _Z6lockAsI14EnemyBallerine11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01b4560 _ZN10UpdateList3addI14EnemyBallerineEEvRKNSt3__110shared_ptrIT_EE
// 0x01b46a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBallerineEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x01b46c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBallerineEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x01b4700 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyBallerineEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x01b4760 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyBallerineEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x01b47a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBallerineEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x01b47b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBallerineEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x01b47e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBallerineEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x01b4d20 _ZN14EnemyBallerine14staticTypeInfoEv
// 0x01b4d70 _ZNK15DerivedTypeInfoI12Type_1cae338E9isDerivedEPK8TypeInfo
// 0x01b4dc0 _ZN12Type_1cae33814staticTypeInfoEv
// 0x01b4eb0 _ZN12Type_1cae3389checkTypeEPK8TypeInfo
// 0x01b9dd0 _ZNSt3__120__shared_ptr_emplaceI14EnemyBallerineNS_9allocatorIS1_EEED2Ev
// 0x01b9e00 _ZNSt3__120__shared_ptr_emplaceI14EnemyBallerineNS_9allocatorIS1_EEED0Ev
// 0x01b9e40 _ZNSt3__120__shared_ptr_emplaceI14EnemyBallerineNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x01b9e50 _ZNSt3__120__shared_ptr_emplaceI14EnemyBallerineNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae348 : Type_1cab400 {
    Type_1cae348();
    TYPE_INFO(Type_1cae348, Type_1cab400);
};

struct Type_1cae338 : Type_1cae348 {
    Type_1cae338() {}
    TYPE_INFO(Type_1cae338, Type_1cae348);
};

struct EnemyBallerine : Type_1cae338 {
    EnemyBallerine();
    explicit EnemyBallerine(const ActorInit& init);  // 0x01b0dc0
    TYPE_INFO(EnemyBallerine, Type_1cae338);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyBallerine() override;
    void update();
    char _b0[0x1310];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyBallerine, EnemyBallerine>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyBallerine::EnemyBallerine() {}
DEFINE_REGISTER_SELF(EnemyBallerine)
