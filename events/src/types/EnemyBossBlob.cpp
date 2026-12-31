// 0x020cdd0 _Z11createActorIL9ActorKind97E13EnemyBossBlobENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x020cf10 _ZN12ActorFactory6createI13EnemyBossBlobEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x020d340 _ZNSt3__110shared_ptrI13EnemyBossBlobED2Ev
// 0x020d3a0 _Z9makeActorI13EnemyBossBlobENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x020d440 _ZNSt3__110shared_ptrI13EnemyBossBlobE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0211d90 _ZNK13EnemyBossBlob6isTypeEPK8TypeInfo
// 0x0211de0 _ZNK13EnemyBossBlob8typeInfoEv
// 0x0211e00 _ZN13EnemyBossBlob12registerSelfEv
// 0x02135e0 _ZN13EnemyBossBlob14staticTypeInfoEv
// 0x0213630 _ZNK15DerivedTypeInfoI12Type_1cae730E9isDerivedEPK8TypeInfo
// 0x0213680 _ZN12Type_1cae73014staticTypeInfoEv
// 0x0213720 _ZN10UpdateList3addI13EnemyBossBlobEEvRKNSt3__110shared_ptrIT_EE
// 0x0213830 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossBlobEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0213850 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossBlobEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0213890 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossBlobEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x02138f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossBlobEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0213930 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossBlobEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0213940 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossBlobEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0213970 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossBlobEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0213c40 _ZN12Type_1cae7309checkTypeEPK8TypeInfo
// 0x0227f90 _ZNSt3__120__shared_ptr_emplaceI13EnemyBossBlobNS_9allocatorIS1_EEED2Ev
// 0x0227fc0 _ZNSt3__120__shared_ptr_emplaceI13EnemyBossBlobNS_9allocatorIS1_EEED0Ev
// 0x0228000 _ZNSt3__120__shared_ptr_emplaceI13EnemyBossBlobNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0228010 _ZNSt3__120__shared_ptr_emplaceI13EnemyBossBlobNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae710 : Type_1cab400 {
    Type_1cae710();
    TYPE_INFO(Type_1cae710, Type_1cab400);
};

struct Type_1cae730 : Type_1cae710 {
    Type_1cae730() {}
    TYPE_INFO(Type_1cae730, Type_1cae710);
};

struct EnemyBossBlob final : Type_1cae730 {
    EnemyBossBlob();
    explicit EnemyBossBlob(const ActorInit& init);  // 0x020d570
    TYPE_INFO(EnemyBossBlob, Type_1cae730);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyBossBlob() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x18b0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyBossBlob, EnemyBossBlob>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyBossBlob::EnemyBossBlob() {}
DEFINE_REGISTER_SELF(EnemyBossBlob)
