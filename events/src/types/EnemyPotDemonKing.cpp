// 0x05d8130 _Z11createActorIL9ActorKind100E17EnemyPotDemonKingENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x05d8270 _ZN12ActorFactory6createI17EnemyPotDemonKingEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x05d86a0 _ZNSt3__110shared_ptrI17EnemyPotDemonKingED2Ev
// 0x05d8700 _Z9makeActorI17EnemyPotDemonKingENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x05d87a0 _ZNSt3__110shared_ptrI17EnemyPotDemonKingE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x05ddd00 _ZNK17EnemyPotDemonKing6isTypeEPK8TypeInfo
// 0x05ddd50 _ZNK17EnemyPotDemonKing8typeInfoEv
// 0x05ddd70 _ZN17EnemyPotDemonKing12registerSelfEv
// 0x05dfd50 _Z6lockAsI17EnemyPotDemonKing11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05dfe80 _ZN10UpdateList3addI17EnemyPotDemonKingEEvRKNSt3__110shared_ptrIT_EE
// 0x05dff90 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyPotDemonKingEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x05dffb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyPotDemonKingEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x05dfff0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17EnemyPotDemonKingEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x05e0050 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17EnemyPotDemonKingEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x05e0090 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyPotDemonKingEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x05e00a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyPotDemonKingEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x05e00d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyPotDemonKingEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x05e0440 _ZN17EnemyPotDemonKing14staticTypeInfoEv
// 0x05e0490 _ZNK15DerivedTypeInfoI12Type_1cb07f0E9isDerivedEPK8TypeInfo
// 0x05e04e0 _ZN12Type_1cb07f014staticTypeInfoEv
// 0x05e0580 _ZN12Type_1cb07f09checkTypeEPK8TypeInfo
// 0x05fad50 _ZNSt3__120__shared_ptr_emplaceI17EnemyPotDemonKingNS_9allocatorIS1_EEED2Ev
// 0x05fad80 _ZNSt3__120__shared_ptr_emplaceI17EnemyPotDemonKingNS_9allocatorIS1_EEED0Ev
// 0x05fadc0 _ZNSt3__120__shared_ptr_emplaceI17EnemyPotDemonKingNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x05fadd0 _ZNSt3__120__shared_ptr_emplaceI17EnemyPotDemonKingNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0790 : Type_1cab400 {
    Type_1cb0790();
    TYPE_INFO(Type_1cb0790, Type_1cab400);
};

struct Type_1cb07f0 : Type_1cb0790 {
    Type_1cb07f0() {}
    TYPE_INFO(Type_1cb07f0, Type_1cb0790);
};

struct EnemyPotDemonKing final : Type_1cb07f0 {
    EnemyPotDemonKing();
    explicit EnemyPotDemonKing(const ActorInit& init);  // 0x05d88d0
    TYPE_INFO(EnemyPotDemonKing, Type_1cb07f0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPotDemonKing() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1bc0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPotDemonKing, EnemyPotDemonKing>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPotDemonKing::EnemyPotDemonKing() {}
DEFINE_REGISTER_SELF(EnemyPotDemonKing)
