// 0x01f3d60 _Z11createActorIL9ActorKind82E13EnemyBossblinENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x01f3ea0 _ZN12ActorFactory6createI13EnemyBossblinEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x01f42d0 _ZNSt3__110shared_ptrI13EnemyBossblinED2Ev
// 0x01f4330 _Z9makeActorI13EnemyBossblinENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x01f43d0 _ZNSt3__110shared_ptrI13EnemyBossblinE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x01fb9b0 _ZNK13EnemyBossblin6isTypeEPK8TypeInfo
// 0x01fba00 _ZNK13EnemyBossblin8typeInfoEv
// 0x01fba20 _ZN13EnemyBossblin12registerSelfEv
// 0x01fc370 _ZN10UpdateList3addI13EnemyBossblinEEvRKNSt3__110shared_ptrIT_EE
// 0x01fc480 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossblinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x01fc4a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossblinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x01fc4e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossblinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x01fc540 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossblinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x01fc580 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossblinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x01fc590 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossblinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x01fc5c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyBossblinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x01fcbf0 _ZN13EnemyBossblin14staticTypeInfoEv
// 0x01fcc40 _ZNK15DerivedTypeInfoI12Type_1cae680E9isDerivedEPK8TypeInfo
// 0x01fcc90 _ZN12Type_1cae68014staticTypeInfoEv
// 0x01fcd30 _ZN12Type_1cae6809checkTypeEPK8TypeInfo
// 0x020cba0 _ZNSt3__120__shared_ptr_emplaceI13EnemyBossblinNS_9allocatorIS1_EEED2Ev
// 0x020cbd0 _ZNSt3__120__shared_ptr_emplaceI13EnemyBossblinNS_9allocatorIS1_EEED0Ev
// 0x020cc10 _ZNSt3__120__shared_ptr_emplaceI13EnemyBossblinNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x020cc20 _ZNSt3__120__shared_ptr_emplaceI13EnemyBossblinNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae660 : Type_1cab400 {
    Type_1cae660();
    TYPE_INFO(Type_1cae660, Type_1cab400);
};

struct Type_1cae680 : Type_1cae660 {
    Type_1cae680() {}
    TYPE_INFO(Type_1cae680, Type_1cae660);
};

struct EnemyBossblin final : Type_1cae680 {
    EnemyBossblin();
    explicit EnemyBossblin(const ActorInit& init);  // 0x01f4500
    TYPE_INFO(EnemyBossblin, Type_1cae680);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyBossblin() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1910];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyBossblin, EnemyBossblin>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyBossblin::EnemyBossblin() {}
DEFINE_REGISTER_SELF(EnemyBossblin)
