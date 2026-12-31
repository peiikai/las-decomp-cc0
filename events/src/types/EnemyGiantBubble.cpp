// 0x036ef10 _Z11createActorIL9ActorKind298E16EnemyGiantBubbleENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x036f050 _ZN12ActorFactory6createI16EnemyGiantBubbleEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x036f480 _ZNSt3__110shared_ptrI16EnemyGiantBubbleED2Ev
// 0x036f4e0 _Z9makeActorI16EnemyGiantBubbleENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x036f580 _ZNSt3__110shared_ptrI16EnemyGiantBubbleE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x03704f0 _ZNK16EnemyGiantBubble6isTypeEPK8TypeInfo
// 0x0370540 _ZNK16EnemyGiantBubble8typeInfoEv
// 0x0370560 _ZN16EnemyGiantBubble12registerSelfEv
// 0x0371290 _Z6lockAsI16EnemyGiantBubble11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03713c0 _ZN10UpdateList3addI16EnemyGiantBubbleEEvRKNSt3__110shared_ptrIT_EE
// 0x03714d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyGiantBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x03714f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyGiantBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0371530 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyGiantBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0371590 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyGiantBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x03715d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyGiantBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x03715e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyGiantBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0371610 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyGiantBubbleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0371830 _ZN16EnemyGiantBubble14staticTypeInfoEv
// 0x0371880 _ZNK15DerivedTypeInfoI12Type_1caf1f8E9isDerivedEPK8TypeInfo
// 0x03718d0 _ZN12Type_1caf1f814staticTypeInfoEv
// 0x03719c0 _ZN12Type_1caf1f89checkTypeEPK8TypeInfo
// 0x0376960 _ZNSt3__120__shared_ptr_emplaceI16EnemyGiantBubbleNS_9allocatorIS1_EEED2Ev
// 0x0376990 _ZNSt3__120__shared_ptr_emplaceI16EnemyGiantBubbleNS_9allocatorIS1_EEED0Ev
// 0x03769d0 _ZNSt3__120__shared_ptr_emplaceI16EnemyGiantBubbleNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x03769e0 _ZNSt3__120__shared_ptr_emplaceI16EnemyGiantBubbleNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf208 : Type_1cab400 {
    Type_1caf208();
    TYPE_INFO(Type_1caf208, Type_1cab400);
};

struct Type_1caf1f8 : Type_1caf208 {
    Type_1caf1f8() {}
    TYPE_INFO(Type_1caf1f8, Type_1caf208);
};

struct EnemyGiantBubble final : Type_1caf1f8 {
    EnemyGiantBubble();
    explicit EnemyGiantBubble(const ActorInit& init);  // 0x036f6b0
    TYPE_INFO(EnemyGiantBubble, Type_1caf1f8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyGiantBubble() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x10b0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyGiantBubble, EnemyGiantBubble>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyGiantBubble::EnemyGiantBubble() {}
DEFINE_REGISTER_SELF(EnemyGiantBubble)
