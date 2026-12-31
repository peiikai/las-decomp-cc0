// 0x0bfe7b0 _Z11createActorIL9ActorKind237E11ObjLockDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0bfe8f0 _ZN12ActorFactory6createI11ObjLockDoorEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0bfed20 _ZNSt3__110shared_ptrI11ObjLockDoorED2Ev
// 0x0bfed80 _Z9makeActorI11ObjLockDoorENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0bfee20 _ZNSt3__110shared_ptrI11ObjLockDoorE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0bff800 _ZNK11ObjLockDoor6isTypeEPK8TypeInfo
// 0x0bff930 _ZNK11ObjLockDoor8typeInfoEv
// 0x0bff950 _ZN11ObjLockDoor12registerSelfEv
// 0x0bffdb0 _Z6lockAsI11ObjLockDoor11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bffee0 _ZN10UpdateList3addI11ObjLockDoorEEvRKNSt3__110shared_ptrIT_EE
// 0x0c00020 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjLockDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0c00040 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjLockDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0c00080 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjLockDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0c000e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjLockDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0c00120 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjLockDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0c00130 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjLockDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0c00160 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjLockDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0c00440 _ZN11ObjLockDoor14staticTypeInfoEv
// 0x0c032d0 _ZNSt3__120__shared_ptr_emplaceI11ObjLockDoorNS_9allocatorIS1_EEED2Ev
// 0x0c03300 _ZNSt3__120__shared_ptr_emplaceI11ObjLockDoorNS_9allocatorIS1_EEED0Ev
// 0x0c03340 _ZNSt3__120__shared_ptr_emplaceI11ObjLockDoorNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c03350 _ZNSt3__120__shared_ptr_emplaceI11ObjLockDoorNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0c001b0;
struct ObjLockDoor : Type_1cab3e8 {
    ObjLockDoor();
    explicit ObjLockDoor(const ActorInit& init);  // 0x0bfef50
    TYPE_INFO(ObjLockDoor, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjLockDoor() override;
    char _b0[0x200];
    StateMachine<Owner_0c001b0, 3> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x160 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjLockDoor, ObjLockDoor>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjLockDoor::ObjLockDoor() {}
DEFINE_REGISTER_SELF(ObjLockDoor)
