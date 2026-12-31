// 0x0728c50 _Z11createActorIL9ActorKind94E15EnemyTurtleRockENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0728d80 _ZN12ActorFactory6createI15EnemyTurtleRockEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0729230 _Z9makeActorI15EnemyTurtleRockENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x07292d0 _ZNSt3__110shared_ptrI15EnemyTurtleRockE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0731020 _ZNK15EnemyTurtleRock6isTypeEPK8TypeInfo
// 0x0731110 _ZNK15EnemyTurtleRock8typeInfoEv
// 0x0731170 _ZN15EnemyTurtleRock12registerSelfEv
// 0x0733a10 _Z6lockAsI15EnemyTurtleRock11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0733b70 _ZN10UpdateList3addI15EnemyTurtleRockEEvRKNSt3__110shared_ptrIT_EE
// 0x0733cd0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyTurtleRockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0733d40 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyTurtleRockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0733db0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15EnemyTurtleRockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0733e10 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15EnemyTurtleRockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0733e50 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyTurtleRockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0733eb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyTurtleRockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0733f10 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyTurtleRockEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0733f60 _ZNK15DerivedTypeInfoI12Type_1cb1570E9isDerivedEPK8TypeInfo
// 0x0749b00 _ZNSt3__120__shared_ptr_emplaceI15EnemyTurtleRockNS_9allocatorIS1_EEED2Ev
// 0x0749b30 _ZNSt3__120__shared_ptr_emplaceI15EnemyTurtleRockNS_9allocatorIS1_EEED0Ev
// 0x0749b70 _ZNSt3__120__shared_ptr_emplaceI15EnemyTurtleRockNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0749b80 _ZNSt3__120__shared_ptr_emplaceI15EnemyTurtleRockNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb1550 : Type_1cab400 {
    Type_1cb1550();
    TYPE_INFO(Type_1cb1550, Type_1cab400);
};

struct Type_1cb1570 : Type_1cb1550 {
    Type_1cb1570() {}
    TYPE_INFO(Type_1cb1570, Type_1cb1550);
};

struct EnemyTurtleRock final : Type_1cb1570 {
    EnemyTurtleRock();
    explicit EnemyTurtleRock(const ActorInit& init);  // 0x0729400
    TYPE_INFO(EnemyTurtleRock, Type_1cb1570);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyTurtleRock() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1ae0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyTurtleRock, EnemyTurtleRock>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyTurtleRock::EnemyTurtleRock() {}
DEFINE_REGISTER_SELF(EnemyTurtleRock)
