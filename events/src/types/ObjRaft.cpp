// 0x0c36cf0 _Z11createActorIL9ActorKind214E7ObjRaftENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c36e20 _ZN12ActorFactory6createI7ObjRaftEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c372d0 _Z9makeActorI7ObjRaftENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c37370 _ZNSt3__110shared_ptrI7ObjRaftE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0c38050 _ZNK7ObjRaft6isTypeEPK8TypeInfo
// 0x0c381e0 _ZNK7ObjRaft8typeInfoEv
// 0x0c38240 _ZN7ObjRaft12registerSelfEv
// 0x0c384c0 _Z6lockAsI7ObjRaft11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c38620 _ZN10UpdateList3addI7ObjRaftEEvRKNSt3__110shared_ptrIT_EE
// 0x0c387b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjRaftEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0c38820 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjRaftEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0c38890 _ZNKSt3__110__function6__funcIZN10UpdateList3addI7ObjRaftEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0c388f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI7ObjRaftEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0c38930 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjRaftEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0c38990 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjRaftEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0c389f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjRaftEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0c3eae0 _ZNSt3__120__shared_ptr_emplaceI7ObjRaftNS_9allocatorIS1_EEED2Ev
// 0x0c3eb10 _ZNSt3__120__shared_ptr_emplaceI7ObjRaftNS_9allocatorIS1_EEED0Ev
// 0x0c3eb50 _ZNSt3__120__shared_ptr_emplaceI7ObjRaftNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c3eb60 _ZNSt3__120__shared_ptr_emplaceI7ObjRaftNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjRaft : Type_1cab3e8 {
    ObjRaft();
    explicit ObjRaft(const ActorInit& init);  // 0x0c374a0
    TYPE_INFO(ObjRaft, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjRaft() override;
    void update();
    char _b0[0x450];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjRaft, ObjRaft>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjRaft::ObjRaft() {}
DEFINE_REGISTER_SELF(ObjRaft)
