// 0x0228020 _Z11createActorIL9ActorKind183E11EnemyBubbleENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0228160 _ZN12ActorFactory6createI11EnemyBubbleEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0228590 _ZNSt3__110shared_ptrI11EnemyBubbleED2Ev
// 0x02285f0 _Z9makeActorI11EnemyBubbleENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0228690 _ZNSt3__110shared_ptrI11EnemyBubbleE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x022b0b0 _ZNK11EnemyBubble6isTypeEPK8TypeInfo
// 0x022b100 _ZNK11EnemyBubble8typeInfoEv
// 0x022b120 _ZN11EnemyBubble12registerSelfEv
// 0x022c010 _Z6lockAsI11EnemyBubble11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x022c140 _ZN10UpdateList3addI11EnemyBubbleEEvRKNSt3__110shared_ptrIT_EE
// 0x022c250 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x022c270 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x022c2b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x022c310 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x022c350 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x022c360 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x022c390 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x022c600 _ZN11EnemyBubble14staticTypeInfoEv
// 0x022c650 _ZNK15DerivedTypeInfoI12Type_1cae7a0E9isDerivedEPK8TypeInfo
// 0x022c6a0 _ZN12Type_1cae7a014staticTypeInfoEv
// 0x022c790 _ZN12Type_1cae7a09checkTypeEPK8TypeInfo
// 0x0230fa0 _ZNSt3__120__shared_ptr_emplaceI11EnemyBubbleNS_9allocatorIS1_EEED2Ev
// 0x0230fd0 _ZNSt3__120__shared_ptr_emplaceI11EnemyBubbleNS_9allocatorIS1_EEED0Ev
// 0x0231010 _ZNSt3__120__shared_ptr_emplaceI11EnemyBubbleNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0231020 _ZNSt3__120__shared_ptr_emplaceI11EnemyBubbleNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae7b0 : Type_1cab400 {
    Type_1cae7b0();
    TYPE_INFO(Type_1cae7b0, Type_1cab400);
};

struct Type_1cae7a0 : Type_1cae7b0 {
    Type_1cae7a0() {}
    TYPE_INFO(Type_1cae7a0, Type_1cae7b0);
};

struct EnemyBubble final : Type_1cae7a0 {
    EnemyBubble();
    explicit EnemyBubble(const ActorInit& init);  // 0x02287c0
    TYPE_INFO(EnemyBubble, Type_1cae7a0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyBubble() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1320];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyBubble, EnemyBubble>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyBubble::EnemyBubble() {}
DEFINE_REGISTER_SELF(EnemyBubble)
