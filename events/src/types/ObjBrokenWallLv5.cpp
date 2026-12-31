// 0x0405c60 _ZNSt3__110shared_ptrI16ObjBrokenWallLv5ED2Ev
// 0x0405cc0 _ZN16ObjBrokenWallLv514staticTypeInfoEv
// 0x0aac510 _Z11createActorIL9ActorKind524E16ObjBrokenWallLv5ENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0aac650 _ZN12ActorFactory6createI16ObjBrokenWallLv5EENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0aaca80 _Z9makeActorI16ObjBrokenWallLv5ENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0aacb20 _ZNSt3__110shared_ptrI16ObjBrokenWallLv5E11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0aad620 _ZNK16ObjBrokenWallLv56isTypeEPK8TypeInfo
// 0x0aad750 _ZNK16ObjBrokenWallLv58typeInfoEv
// 0x0aad770 _ZN16ObjBrokenWallLv512registerSelfEv
// 0x0aadb80 _Z6lockAsI16ObjBrokenWallLv511SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0aadcb0 _ZN10UpdateList3addI16ObjBrokenWallLv5EEvRKNSt3__110shared_ptrIT_EE
// 0x0aaddf0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjBrokenWallLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0aade10 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjBrokenWallLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0aade50 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16ObjBrokenWallLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0aadeb0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16ObjBrokenWallLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0aadef0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjBrokenWallLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0aadf00 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjBrokenWallLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0aadf30 _ZNSt3__110__function6__funcIZN10UpdateList3addI16ObjBrokenWallLv5EEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0aae200 _ZNSt3__120__shared_ptr_emplaceI16ObjBrokenWallLv5NS_9allocatorIS1_EEED2Ev
// 0x0aae230 _ZNSt3__120__shared_ptr_emplaceI16ObjBrokenWallLv5NS_9allocatorIS1_EEED0Ev
// 0x0aae270 _ZNSt3__120__shared_ptr_emplaceI16ObjBrokenWallLv5NS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0aae280 _ZNSt3__120__shared_ptr_emplaceI16ObjBrokenWallLv5NS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0aadf80;
struct ObjBrokenWallLv5 : Type_1cab3e8 {
    ObjBrokenWallLv5();
    explicit ObjBrokenWallLv5(const ActorInit& init);  // 0x0aacc50
    TYPE_INFO(ObjBrokenWallLv5, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjBrokenWallLv5() override;
    char _b0[0x200];
    StateMachine<Owner_0aadf80, 3> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x150 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBrokenWallLv5, ObjBrokenWallLv5>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBrokenWallLv5::ObjBrokenWallLv5() {}
DEFINE_REGISTER_SELF(ObjBrokenWallLv5)
