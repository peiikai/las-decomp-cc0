// 0x044afb0 _Z11createActorIL9ActorKind52E10EnemyKeeseENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x044b0f0 _ZN12ActorFactory6createI10EnemyKeeseEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x044b520 _ZNSt3__110shared_ptrI10EnemyKeeseED2Ev
// 0x044b580 _Z9makeActorI10EnemyKeeseENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x044b620 _ZNSt3__110shared_ptrI10EnemyKeeseE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x044ef30 _ZNK10EnemyKeese6isTypeEPK8TypeInfo
// 0x044ef80 _ZNK10EnemyKeese8typeInfoEv
// 0x044efa0 _ZN10EnemyKeese12registerSelfEv
// 0x044f4e0 _Z6lockAsI10EnemyKeese11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x044f610 _ZN10UpdateList3addI10EnemyKeeseEEvRKNSt3__110shared_ptrIT_EE
// 0x044f720 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKeeseEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x044f740 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKeeseEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x044f780 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyKeeseEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x044f7e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyKeeseEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x044f820 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKeeseEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x044f830 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKeeseEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x044f860 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyKeeseEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x044fb00 _ZN10EnemyKeese14staticTypeInfoEv
// 0x044fb50 _ZNK15DerivedTypeInfoI12Type_1cafad8E9isDerivedEPK8TypeInfo
// 0x044fba0 _ZN12Type_1cafad814staticTypeInfoEv
// 0x044fc40 _ZN12Type_1cafad89checkTypeEPK8TypeInfo
// 0x0454b00 _ZNSt3__120__shared_ptr_emplaceI10EnemyKeeseNS_9allocatorIS1_EEED2Ev
// 0x0454b30 _ZNSt3__120__shared_ptr_emplaceI10EnemyKeeseNS_9allocatorIS1_EEED0Ev
// 0x0454b70 _ZNSt3__120__shared_ptr_emplaceI10EnemyKeeseNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0454b80 _ZNSt3__120__shared_ptr_emplaceI10EnemyKeeseNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cafab8 : Type_1cab400 {
    Type_1cafab8();
    TYPE_INFO(Type_1cafab8, Type_1cab400);
};

struct Type_1cafad8 : Type_1cafab8 {
    Type_1cafad8() {}
    TYPE_INFO(Type_1cafad8, Type_1cafab8);
};

struct EnemyKeese final : Type_1cafad8 {
    EnemyKeese();
    explicit EnemyKeese(const ActorInit& init);  // 0x044b750
    TYPE_INFO(EnemyKeese, Type_1cafad8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyKeese() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1440];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyKeese, EnemyKeese>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyKeese::EnemyKeese() {}
DEFINE_REGISTER_SELF(EnemyKeese)
