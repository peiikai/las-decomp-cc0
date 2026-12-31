// 0x06e3c40 _Z11createActorIL9ActorKind74E18EnemyStretchyGhostENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x06e3d80 _ZN12ActorFactory6createI18EnemyStretchyGhostEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x06e41b0 _ZNSt3__110shared_ptrI18EnemyStretchyGhostED2Ev
// 0x06e4210 _Z9makeActorI18EnemyStretchyGhostENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x06e42b0 _ZNSt3__110shared_ptrI18EnemyStretchyGhostE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x06e5310 _ZNK18EnemyStretchyGhost6isTypeEPK8TypeInfo
// 0x06e5360 _ZNK18EnemyStretchyGhost8typeInfoEv
// 0x06e5380 _ZN18EnemyStretchyGhost12registerSelfEv
// 0x06e5f50 _Z6lockAsI18EnemyStretchyGhost11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06e6080 _ZN10UpdateList3addI18EnemyStretchyGhostEEvRKNSt3__110shared_ptrIT_EE
// 0x06e6190 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStretchyGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x06e61b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStretchyGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06e61f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyStretchyGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x06e6250 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyStretchyGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x06e6290 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStretchyGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06e62a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStretchyGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x06e62d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStretchyGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x06e6510 _ZN18EnemyStretchyGhost14staticTypeInfoEv
// 0x06e6560 _ZNK15DerivedTypeInfoI12Type_1cb1230E9isDerivedEPK8TypeInfo
// 0x06e65b0 _ZN12Type_1cb123014staticTypeInfoEv
// 0x06e66a0 _ZN12Type_1cb12309checkTypeEPK8TypeInfo
// 0x06ef820 _ZNSt3__120__shared_ptr_emplaceI18EnemyStretchyGhostNS_9allocatorIS1_EEED2Ev
// 0x06ef850 _ZNSt3__120__shared_ptr_emplaceI18EnemyStretchyGhostNS_9allocatorIS1_EEED0Ev
// 0x06ef890 _ZNSt3__120__shared_ptr_emplaceI18EnemyStretchyGhostNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06ef8a0 _ZNSt3__120__shared_ptr_emplaceI18EnemyStretchyGhostNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x06ef8b0 _Z11createActorIL9ActorKind75E18EnemyStretchyGhostENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x06ef9f0 _Z11createActorIL9ActorKind76E18EnemyStretchyGhostENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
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

struct Type_1cb1240 : Type_1cab400 {
    Type_1cb1240();
    TYPE_INFO(Type_1cb1240, Type_1cab400);
};

struct Type_1cb1230 : Type_1cb1240 {
    Type_1cb1230() {}
    TYPE_INFO(Type_1cb1230, Type_1cb1240);
};

struct EnemyStretchyGhost final : Type_1cb1230 {
    EnemyStretchyGhost();
    explicit EnemyStretchyGhost(const ActorInit& init);  // 0x06e43e0
    TYPE_INFO(EnemyStretchyGhost, Type_1cb1230);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyStretchyGhost() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x14f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyStretchyGhostGreen, EnemyStretchyGhost>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyStretchyGhostRed, EnemyStretchyGhost>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyStretchyGhostBlue, EnemyStretchyGhost>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyStretchyGhost::EnemyStretchyGhost() {}
DEFINE_REGISTER_SELF(EnemyStretchyGhost)
