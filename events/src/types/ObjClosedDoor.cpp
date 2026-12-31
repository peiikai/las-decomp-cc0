// 0x016bf80 _ZNSt3__110shared_ptrI13ObjClosedDoorED2Ev
// 0x016cf30 _ZN13ObjClosedDoor14staticTypeInfoEv
// 0x0abe350 _Z11createActorIL9ActorKind239E13ObjClosedDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0abe490 _ZN12ActorFactory6createI13ObjClosedDoorEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0abe8c0 _Z9makeActorI13ObjClosedDoorENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0abe960 _ZNSt3__110shared_ptrI13ObjClosedDoorE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0abf4c0 _ZNK13ObjClosedDoor6isTypeEPK8TypeInfo
// 0x0abf5f0 _ZNK13ObjClosedDoor8typeInfoEv
// 0x0abf610 _ZN13ObjClosedDoor12registerSelfEv
// 0x0ac1260 _Z6lockAsI13ObjClosedDoor11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ac1800 _ZN10UpdateList3addI13ObjClosedDoorEEvRKNSt3__110shared_ptrIT_EE
// 0x0ac1940 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjClosedDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0ac1960 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjClosedDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0ac19a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjClosedDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0ac1a00 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjClosedDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0ac1a40 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjClosedDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0ac1a50 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjClosedDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0ac1a80 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjClosedDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0ac4c40 _ZNSt3__120__shared_ptr_emplaceI13ObjClosedDoorNS_9allocatorIS1_EEED2Ev
// 0x0ac4c70 _ZNSt3__120__shared_ptr_emplaceI13ObjClosedDoorNS_9allocatorIS1_EEED0Ev
// 0x0ac4cb0 _ZNSt3__120__shared_ptr_emplaceI13ObjClosedDoorNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0ac4cc0 _ZNSt3__120__shared_ptr_emplaceI13ObjClosedDoorNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0ac4cd0 _Z11createActorIL9ActorKind552E13ObjClosedDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ac4e10 _Z11createActorIL9ActorKind591E13ObjClosedDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ac5ed0 _ZNK15DerivedTypeInfoI13ObjClosedDoorE9isDerivedEPK8TypeInfo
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

class Owner_0ac1ad0;
struct ObjClosedDoor : Type_1cab3e8 {
    ObjClosedDoor();
    explicit ObjClosedDoor(const ActorInit& init);  // 0x0abea90
    TYPE_INFO(ObjClosedDoor, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjClosedDoor() override;
    char _b0[0x200];
    StateMachine<Owner_0ac1ad0, 5> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x200 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjClosedDoor, ObjClosedDoor>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjClosedDoorLv07Side, ObjClosedDoor>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::PanelBlockedDoor, ObjClosedDoor>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjClosedDoor::ObjClosedDoor() {}
DEFINE_REGISTER_SELF(ObjClosedDoor)
