// 0x0313910 _Z11createActorIL9ActorKind86E12EnemyDodongoENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0313a50 _ZN12ActorFactory6createI12EnemyDodongoEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0313e80 _ZNSt3__110shared_ptrI12EnemyDodongoED2Ev
// 0x0313ee0 _Z9makeActorI12EnemyDodongoENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0313f80 _ZNSt3__110shared_ptrI12EnemyDodongoE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0317910 _ZNK12EnemyDodongo6isTypeEPK8TypeInfo
// 0x0317960 _ZNK12EnemyDodongo8typeInfoEv
// 0x0317980 _ZN12EnemyDodongo12registerSelfEv
// 0x0319de0 _ZN12EnemyDodongo14staticTypeInfoEv
// 0x0319e30 _ZNK15DerivedTypeInfoI12Type_1caeec0E9isDerivedEPK8TypeInfo
// 0x0319e80 _ZN12Type_1caeec014staticTypeInfoEv
// 0x031a260 _Z6lockAsI12EnemyDodongo11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x031a390 _ZN10UpdateList3addI12EnemyDodongoEEvRKNSt3__110shared_ptrIT_EE
// 0x031a4a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDodongoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x031a4c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDodongoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x031a500 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyDodongoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x031a560 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyDodongoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x031a5a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDodongoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x031a5b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDodongoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x031a5e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDodongoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x031a860 _ZN12Type_1caeec09checkTypeEPK8TypeInfo
// 0x032fef0 _ZNSt3__120__shared_ptr_emplaceI12EnemyDodongoNS_9allocatorIS1_EEED2Ev
// 0x032ff20 _ZNSt3__120__shared_ptr_emplaceI12EnemyDodongoNS_9allocatorIS1_EEED0Ev
// 0x032ff60 _ZNSt3__120__shared_ptr_emplaceI12EnemyDodongoNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x032ff70 _ZNSt3__120__shared_ptr_emplaceI12EnemyDodongoNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caeed0 : Type_1cab400 {
    Type_1caeed0();
    TYPE_INFO(Type_1caeed0, Type_1cab400);
};

struct Type_1caeec0 : Type_1caeed0 {
    Type_1caeec0() {}
    TYPE_INFO(Type_1caeec0, Type_1caeed0);
};

struct EnemyDodongo final : Type_1caeec0 {
    EnemyDodongo();
    explicit EnemyDodongo(const ActorInit& init);  // 0x03140b0
    TYPE_INFO(EnemyDodongo, Type_1caeec0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDodongo() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x16f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDodongo, EnemyDodongo>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDodongo::EnemyDodongo() {}
DEFINE_REGISTER_SELF(EnemyDodongo)
