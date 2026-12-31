// 0x0293d30 _Z11createActorIL9ActorKind99E13EnemyDeguTailENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0293e70 _ZN12ActorFactory6createI13EnemyDeguTailEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x02942a0 _ZNSt3__110shared_ptrI13EnemyDeguTailED2Ev
// 0x0294300 _Z9makeActorI13EnemyDeguTailENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x02943a0 _ZNSt3__110shared_ptrI13EnemyDeguTailE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x029e6a0 _ZNK13EnemyDeguTail6isTypeEPK8TypeInfo
// 0x029e6f0 _ZNK13EnemyDeguTail8typeInfoEv
// 0x029e710 _ZN13EnemyDeguTail12registerSelfEv
// 0x02a1480 _ZN10UpdateList3addI13EnemyDeguTailEEvRKNSt3__110shared_ptrIT_EE
// 0x02a1590 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyDeguTailEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x02a15b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyDeguTailEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x02a15f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyDeguTailEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x02a1650 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyDeguTailEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x02a1690 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyDeguTailEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x02a16a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyDeguTailEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x02a16d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyDeguTailEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x02a3c50 _ZN13EnemyDeguTail14staticTypeInfoEv
// 0x02a3ca0 _ZNK15DerivedTypeInfoI12Type_1caeca8E9isDerivedEPK8TypeInfo
// 0x02a3cf0 _ZN12Type_1caeca814staticTypeInfoEv
// 0x02a3de0 _ZN12Type_1caeca89checkTypeEPK8TypeInfo
// 0x02b6c90 _ZNSt3__120__shared_ptr_emplaceI13EnemyDeguTailNS_9allocatorIS1_EEED2Ev
// 0x02b6cc0 _ZNSt3__120__shared_ptr_emplaceI13EnemyDeguTailNS_9allocatorIS1_EEED0Ev
// 0x02b6d00 _ZNSt3__120__shared_ptr_emplaceI13EnemyDeguTailNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x02b6d10 _ZNSt3__120__shared_ptr_emplaceI13EnemyDeguTailNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x02b6d20 _Z11createActorIL9ActorKind109E13EnemyDeguTailENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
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

struct Type_1caecb8 : Type_1cab400 {
    Type_1caecb8();
    TYPE_INFO(Type_1caecb8, Type_1cab400);
};

struct Type_1caeca8 : Type_1caecb8 {
    Type_1caeca8() {}
    TYPE_INFO(Type_1caeca8, Type_1caecb8);
};

struct EnemyDeguTail final : Type_1caeca8 {
    EnemyDeguTail();
    explicit EnemyDeguTail(const ActorInit& init);  // 0x02944d0
    TYPE_INFO(EnemyDeguTail, Type_1caeca8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDeguTail() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x2cc0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDeguTail, EnemyDeguTail>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyShadowDeguTail, EnemyDeguTail>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDeguTail::EnemyDeguTail() {}
DEFINE_REGISTER_SELF(EnemyDeguTail)
