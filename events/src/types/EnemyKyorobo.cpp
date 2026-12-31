// 0x046e090 _Z11createActorIL9ActorKind66E12EnemyKyoroboENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x046e1d0 _ZN12ActorFactory6createI12EnemyKyoroboEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x046e600 _ZNSt3__110shared_ptrI12EnemyKyoroboED2Ev
// 0x046e660 _Z9makeActorI12EnemyKyoroboENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x046e700 _ZNSt3__110shared_ptrI12EnemyKyoroboE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x04726a0 _ZNK12EnemyKyorobo6isTypeEPK8TypeInfo
// 0x04726f0 _ZNK12EnemyKyorobo8typeInfoEv
// 0x0472710 _ZN12EnemyKyorobo12registerSelfEv
// 0x0472a90 _Z6lockAsI12EnemyKyorobo11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0472bc0 _ZN10UpdateList3addI12EnemyKyoroboEEvRKNSt3__110shared_ptrIT_EE
// 0x0472d00 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyKyoroboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0472d20 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyKyoroboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0472d60 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyKyoroboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0472dc0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyKyoroboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0472e00 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyKyoroboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0472e10 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyKyoroboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0472e40 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyKyoroboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x04730e0 _ZN12EnemyKyorobo14staticTypeInfoEv
// 0x0473130 _ZNK15DerivedTypeInfoI12Type_1cafba8E9isDerivedEPK8TypeInfo
// 0x0473180 _ZN12Type_1cafba814staticTypeInfoEv
// 0x0473220 _ZN12Type_1cafba89checkTypeEPK8TypeInfo
// 0x0478410 _ZNSt3__120__shared_ptr_emplaceI12EnemyKyoroboNS_9allocatorIS1_EEED2Ev
// 0x0478440 _ZNSt3__120__shared_ptr_emplaceI12EnemyKyoroboNS_9allocatorIS1_EEED0Ev
// 0x0478480 _ZNSt3__120__shared_ptr_emplaceI12EnemyKyoroboNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0478490 _ZNSt3__120__shared_ptr_emplaceI12EnemyKyoroboNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cafb88 : Type_1cab400 {
    Type_1cafb88();
    TYPE_INFO(Type_1cafb88, Type_1cab400);
};

struct Type_1cafba8 : Type_1cafb88 {
    Type_1cafba8() {}
    TYPE_INFO(Type_1cafba8, Type_1cafb88);
};

struct EnemyKyorobo : Type_1cafba8 {
    EnemyKyorobo();
    explicit EnemyKyorobo(const ActorInit& init);  // 0x046e830
    TYPE_INFO(EnemyKyorobo, Type_1cafba8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyKyorobo() override;
    void update();
    char _b0[0x1480];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyKyorobo, EnemyKyorobo>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyKyorobo::EnemyKyorobo() {}
DEFINE_REGISTER_SELF(EnemyKyorobo)
