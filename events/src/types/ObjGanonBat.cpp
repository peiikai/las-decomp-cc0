// 0x068a3d0 _ZN11ObjGanonBat14staticTypeInfoEv
// 0x068a420 _ZNSt3__110shared_ptrI11ObjGanonBatED2Ev
// 0x0b96f80 _Z11createActorIL9ActorKind500E11ObjGanonBatENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b970c0 _ZN12ActorFactory6createI11ObjGanonBatEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b974f0 _Z9makeActorI11ObjGanonBatENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b97590 _ZNSt3__110shared_ptrI11ObjGanonBatE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0b984b0 _ZNK11ObjGanonBat6isTypeEPK8TypeInfo
// 0x0b98630 _ZNK11ObjGanonBat8typeInfoEv
// 0x0b98650 _ZN11ObjGanonBat12registerSelfEv
// 0x0b98ad0 _Z6lockAsI11ObjGanonBat11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b98c00 _ZN10UpdateList3addI11ObjGanonBatEEvRKNSt3__110shared_ptrIT_EE
// 0x0b98d40 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjGanonBatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0b98d60 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjGanonBatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0b98da0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjGanonBatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0b98e00 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjGanonBatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0b98e40 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjGanonBatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0b98e50 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjGanonBatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0b98e80 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjGanonBatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0b99860 _ZNSt3__120__shared_ptr_emplaceI11ObjGanonBatNS_9allocatorIS1_EEED2Ev
// 0x0b99890 _ZNSt3__120__shared_ptr_emplaceI11ObjGanonBatNS_9allocatorIS1_EEED0Ev
// 0x0b998d0 _ZNSt3__120__shared_ptr_emplaceI11ObjGanonBatNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b998e0 _ZNSt3__120__shared_ptr_emplaceI11ObjGanonBatNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"
#include "game/StateMachine.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cadfb8 : Type_1cab3e8 {
    Type_1cadfb8();
    TYPE_INFO(Type_1cadfb8, Type_1cab3e8);
};

class Owner_0b98ed0;
struct ObjGanonBat : Type_1cadfb8 {
    ObjGanonBat();
    explicit ObjGanonBat(const ActorInit& init);  // 0x0b976c0
    TYPE_INFO(ObjGanonBat, Type_1cadfb8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjGanonBat() override;
    char _b0[0x260];
    StateMachine<Owner_0b98ed0, 4> mStates;  // 0x310
    void update() { mStates.update(); }
    char _end[0x190 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjGanonBat, ObjGanonBat>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjGanonBat::ObjGanonBat() {}
DEFINE_REGISTER_SELF(ObjGanonBat)
