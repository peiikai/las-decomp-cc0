// 0x0406190 _ZNSt3__110shared_ptrI17ObjBrokenFloorLv5ED2Ev
// 0x04061f0 _ZN17ObjBrokenFloorLv514staticTypeInfoEv
// 0x0aaa500 _Z11createActorIL9ActorKind523E17ObjBrokenFloorLv5ENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0aaa640 _ZN12ActorFactory6createI17ObjBrokenFloorLv5EENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0aaaa70 _Z9makeActorI17ObjBrokenFloorLv5ENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0aaab10 _ZNSt3__110shared_ptrI17ObjBrokenFloorLv5E11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0aab900 _ZNK17ObjBrokenFloorLv56isTypeEPK8TypeInfo
// 0x0aaba30 _ZNK17ObjBrokenFloorLv58typeInfoEv
// 0x0aaba50 _ZN17ObjBrokenFloorLv512registerSelfEv
// 0x0aabde0 _Z6lockAsI17ObjBrokenFloorLv511SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0aabf10 _ZN10UpdateList3addI17ObjBrokenFloorLv5EEvRKNSt3__110shared_ptrIT_EE
// 0x0aac050 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBrokenFloorLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0aac070 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBrokenFloorLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0aac0b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17ObjBrokenFloorLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0aac110 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17ObjBrokenFloorLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0aac150 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBrokenFloorLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0aac160 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBrokenFloorLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0aac190 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBrokenFloorLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0aac480 _ZNSt3__120__shared_ptr_emplaceI17ObjBrokenFloorLv5NS_9allocatorIS1_EEED2Ev
// 0x0aac4b0 _ZNSt3__120__shared_ptr_emplaceI17ObjBrokenFloorLv5NS_9allocatorIS1_EEED0Ev
// 0x0aac4f0 _ZNSt3__120__shared_ptr_emplaceI17ObjBrokenFloorLv5NS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0aac500 _ZNSt3__120__shared_ptr_emplaceI17ObjBrokenFloorLv5NS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0aac1e0;
struct ObjBrokenFloorLv5 : Type_1cab3e8 {
    ObjBrokenFloorLv5();
    explicit ObjBrokenFloorLv5(const ActorInit& init);  // 0x0aaac40
    TYPE_INFO(ObjBrokenFloorLv5, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjBrokenFloorLv5() override;
    char _b0[0x200];
    StateMachine<Owner_0aac1e0, 3> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x150 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBrokenFloorLv5, ObjBrokenFloorLv5>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBrokenFloorLv5::ObjBrokenFloorLv5() {}
DEFINE_REGISTER_SELF(ObjBrokenFloorLv5)
