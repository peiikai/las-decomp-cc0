// 0x06ae8f0 _Z11createActorIL9ActorKind61E10EnemySparkENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x06aea30 _ZN12ActorFactory6createI10EnemySparkEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x06aee60 _ZNSt3__110shared_ptrI10EnemySparkED2Ev
// 0x06aeec0 _Z9makeActorI10EnemySparkENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x06aef60 _ZNSt3__110shared_ptrI10EnemySparkE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x06b1a80 _ZNK10EnemySpark6isTypeEPK8TypeInfo
// 0x06b1ad0 _ZNK10EnemySpark8typeInfoEv
// 0x06b1af0 _ZN10EnemySpark12registerSelfEv
// 0x06b26f0 _Z6lockAsI10EnemySpark11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06b2820 _ZN10UpdateList3addI10EnemySparkEEvRKNSt3__110shared_ptrIT_EE
// 0x06b2930 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemySparkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x06b2950 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemySparkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06b2990 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemySparkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x06b29f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemySparkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x06b2a30 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemySparkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06b2a40 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemySparkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x06b2a70 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemySparkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x06b2c80 _ZN10EnemySpark14staticTypeInfoEv
// 0x06b2cd0 _ZNK15DerivedTypeInfoI12Type_1cb1010E9isDerivedEPK8TypeInfo
// 0x06b2d20 _ZN12Type_1cb101014staticTypeInfoEv
// 0x06b2e10 _ZN12Type_1cb10109checkTypeEPK8TypeInfo
// 0x06b6fa0 _ZNSt3__120__shared_ptr_emplaceI10EnemySparkNS_9allocatorIS1_EEED2Ev
// 0x06b6fd0 _ZNSt3__120__shared_ptr_emplaceI10EnemySparkNS_9allocatorIS1_EEED0Ev
// 0x06b7010 _ZNSt3__120__shared_ptr_emplaceI10EnemySparkNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06b7020 _ZNSt3__120__shared_ptr_emplaceI10EnemySparkNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb1020 : Type_1cab400 {
    Type_1cb1020();
    TYPE_INFO(Type_1cb1020, Type_1cab400);
};

struct Type_1cb1010 : Type_1cb1020 {
    Type_1cb1010() {}
    TYPE_INFO(Type_1cb1010, Type_1cb1020);
};

struct EnemySpark final : Type_1cb1010 {
    EnemySpark();
    explicit EnemySpark(const ActorInit& init);  // 0x06af090
    TYPE_INFO(EnemySpark, Type_1cb1010);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemySpark() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1320];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemySpark, EnemySpark>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemySpark::EnemySpark() {}
DEFINE_REGISTER_SELF(EnemySpark)
