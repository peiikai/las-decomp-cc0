// 0x075bc70 _Z11createActorIL9ActorKind38E9EnemyVireENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x075bdb0 _ZN12ActorFactory6createI9EnemyVireEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x075c1e0 _ZNSt3__110shared_ptrI9EnemyVireED2Ev
// 0x075c240 _Z9makeActorI9EnemyVireENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x075c2e0 _ZNSt3__110shared_ptrI9EnemyVireE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0760190 _ZNK9EnemyVire6isTypeEPK8TypeInfo
// 0x07601e0 _ZNK9EnemyVire8typeInfoEv
// 0x0760200 _ZN9EnemyVire12registerSelfEv
// 0x0761a80 _Z6lockAsI9EnemyVire11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0761bb0 _ZN9EnemyVire14staticTypeInfoEv
// 0x0761c00 _ZNK15DerivedTypeInfoI12Type_1cb1600E9isDerivedEPK8TypeInfo
// 0x0761c50 _ZN12Type_1cb160014staticTypeInfoEv
// 0x07637b0 _ZN10UpdateList3addI9EnemyVireEEvRKNSt3__110shared_ptrIT_EE
// 0x07638f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyVireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0763910 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyVireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0763950 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9EnemyVireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x07639b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9EnemyVireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x07639f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyVireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0763a00 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyVireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0763a30 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyVireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0765380 _ZN12Type_1cb16009checkTypeEPK8TypeInfo
// 0x0771890 _ZNSt3__120__shared_ptr_emplaceI9EnemyVireNS_9allocatorIS1_EEED2Ev
// 0x07718c0 _ZNSt3__120__shared_ptr_emplaceI9EnemyVireNS_9allocatorIS1_EEED0Ev
// 0x0771900 _ZNSt3__120__shared_ptr_emplaceI9EnemyVireNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0771910 _ZNSt3__120__shared_ptr_emplaceI9EnemyVireNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb15e0 : Type_1cab400 {
    Type_1cb15e0();
    TYPE_INFO(Type_1cb15e0, Type_1cab400);
};

struct Type_1cb1600 : Type_1cb15e0 {
    Type_1cb1600() {}
    TYPE_INFO(Type_1cb1600, Type_1cb15e0);
};

struct EnemyVire : Type_1cb1600 {
    EnemyVire();
    explicit EnemyVire(const ActorInit& init);  // 0x075c410
    TYPE_INFO(EnemyVire, Type_1cb1600);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyVire() override;
    void update();
    char _b0[0x1830];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyVire, EnemyVire>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyVire::EnemyVire() {}
DEFINE_REGISTER_SELF(EnemyVire)
