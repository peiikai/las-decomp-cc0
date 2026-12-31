// 0x06a3c40 _Z11createActorIL9ActorKind85E20EnemySoldierIronBallENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x06a3d80 _ZN12ActorFactory6createI20EnemySoldierIronBallEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x06a41b0 _ZNSt3__110shared_ptrI20EnemySoldierIronBallED2Ev
// 0x06a4210 _Z9makeActorI20EnemySoldierIronBallENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x06a42b0 _ZNSt3__110shared_ptrI20EnemySoldierIronBallE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x06a8240 _ZNK20EnemySoldierIronBall6isTypeEPK8TypeInfo
// 0x06a8290 _ZNK20EnemySoldierIronBall8typeInfoEv
// 0x06a82b0 _ZN20EnemySoldierIronBall12registerSelfEv
// 0x06a89c0 _Z6lockAsI20EnemySoldierIronBall11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06a8af0 _ZN10UpdateList3addI20EnemySoldierIronBallEEvRKNSt3__110shared_ptrIT_EE
// 0x06a8c30 _ZNSt3__110__function6__funcIZN10UpdateList3addI20EnemySoldierIronBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x06a8c50 _ZNSt3__110__function6__funcIZN10UpdateList3addI20EnemySoldierIronBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06a8c90 _ZNKSt3__110__function6__funcIZN10UpdateList3addI20EnemySoldierIronBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x06a8cf0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI20EnemySoldierIronBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x06a8d30 _ZNSt3__110__function6__funcIZN10UpdateList3addI20EnemySoldierIronBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06a8d40 _ZNSt3__110__function6__funcIZN10UpdateList3addI20EnemySoldierIronBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x06a8d70 _ZNSt3__110__function6__funcIZN10UpdateList3addI20EnemySoldierIronBallEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x06a9000 _ZN20EnemySoldierIronBall14staticTypeInfoEv
// 0x06a9050 _ZNK15DerivedTypeInfoI12Type_1cb0fd0E9isDerivedEPK8TypeInfo
// 0x06a90a0 _ZN12Type_1cb0fd014staticTypeInfoEv
// 0x06a9140 _ZN12Type_1cb0fd09checkTypeEPK8TypeInfo
// 0x06ae860 _ZNSt3__120__shared_ptr_emplaceI20EnemySoldierIronBallNS_9allocatorIS1_EEED2Ev
// 0x06ae890 _ZNSt3__120__shared_ptr_emplaceI20EnemySoldierIronBallNS_9allocatorIS1_EEED0Ev
// 0x06ae8d0 _ZNSt3__120__shared_ptr_emplaceI20EnemySoldierIronBallNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06ae8e0 _ZNSt3__120__shared_ptr_emplaceI20EnemySoldierIronBallNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0fb0 : Type_1cab400 {
    Type_1cb0fb0();
    TYPE_INFO(Type_1cb0fb0, Type_1cab400);
};

struct Type_1cb0fd0 : Type_1cb0fb0 {
    Type_1cb0fd0() {}
    TYPE_INFO(Type_1cb0fd0, Type_1cb0fb0);
};

struct EnemySoldierIronBall : Type_1cb0fd0 {
    EnemySoldierIronBall();
    explicit EnemySoldierIronBall(const ActorInit& init);  // 0x06a43e0
    TYPE_INFO(EnemySoldierIronBall, Type_1cb0fd0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemySoldierIronBall() override;
    void update();
    char _b0[0x15e0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemySoldierIronBall, EnemySoldierIronBall>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemySoldierIronBall::EnemySoldierIronBall() {}
DEFINE_REGISTER_SELF(EnemySoldierIronBall)
