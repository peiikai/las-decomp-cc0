// 0x0ac4f50 _Z11createActorIL9ActorKind329E16ObjClosedPotDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ac5090 _ZN12ActorFactory6createI16ObjClosedPotDoorEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ac54c0 _ZNSt3__110shared_ptrI16ObjClosedPotDoorED2Ev
// 0x0ac5520 _Z9makeActorI16ObjClosedPotDoorENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0ac5750 _ZNK16ObjClosedPotDoor6isTypeEPK8TypeInfo
// 0x0ac5760 _ZNK16ObjClosedPotDoor8typeInfoEv
// 0x0ac5780 _ZN16ObjClosedPotDoor12registerSelfEv
// 0x0ac5a80 _Z6lockAsI16ObjClosedPotDoor11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ac5bb0 _ZN10UpdateList3addI16ObjClosedPotDoorEEvRKNSt3__110shared_ptrIT_EE
// 0x0ac5cf0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjClosedPotDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0ac5d10 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjClosedPotDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0ac5d50 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16ObjClosedPotDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0ac5db0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16ObjClosedPotDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0ac5df0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjClosedPotDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0ac5e00 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjClosedPotDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0ac5e30 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjClosedPotDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0ac5e80 _ZN16ObjClosedPotDoor14staticTypeInfoEv
// 0x0ac5f20 _ZN16ObjClosedPotDoor9checkTypeEPK8TypeInfo
// 0x0ac6060 _ZNSt3__120__shared_ptr_emplaceI16ObjClosedPotDoorNS_9allocatorIS1_EEED2Ev
// 0x0ac6090 _ZNSt3__120__shared_ptr_emplaceI16ObjClosedPotDoorNS_9allocatorIS1_EEED0Ev
// 0x0ac60d0 _ZNSt3__120__shared_ptr_emplaceI16ObjClosedPotDoorNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0ac60e0 _ZNSt3__120__shared_ptr_emplaceI16ObjClosedPotDoorNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct ObjClosedDoor : Type_1cab3e8 {
    ObjClosedDoor();
    TYPE_INFO(ObjClosedDoor, Type_1cab3e8);
};

class Owner_0ac1ad0;
struct ObjClosedPotDoor : ObjClosedDoor {
    ObjClosedPotDoor();
    explicit ObjClosedPotDoor(const ActorInit& init);
    TYPE_INFO(ObjClosedPotDoor, ObjClosedDoor);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjClosedPotDoor() override;
    char _b0[0x200];
    StateMachine<Owner_0ac1ad0, 5> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x200 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjClosedPotDoor, ObjClosedPotDoor>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjClosedPotDoor::ObjClosedPotDoor() {}
DEFINE_REGISTER_SELF(ObjClosedPotDoor)
