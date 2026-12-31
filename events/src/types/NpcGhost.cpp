// 0x0864ba0 _ZN8NpcGhost14staticTypeInfoEv
// 0x0864bf0 _ZNSt3__110shared_ptrI8NpcGhostED2Ev
// 0x09bc540 _Z11createActorIL9ActorKind377E8NpcGhostENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x09bc680 _ZN12ActorFactory6createI8NpcGhostEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x09bcab0 _Z9makeActorI8NpcGhostENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x09bd2a0 _ZNK8NpcGhost6isTypeEPK8TypeInfo
// 0x09bd3d0 _ZNK8NpcGhost8typeInfoEv
// 0x09bd3f0 _ZN8NpcGhost12registerSelfEv
// 0x09be0b0 _Z6lockAsI8NpcGhost11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09be370 _ZN10UpdateList3addI8NpcGhostEEvRKNSt3__110shared_ptrIT_EE
// 0x09be4b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8NpcGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x09be4d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8NpcGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x09be510 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8NpcGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x09be570 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8NpcGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x09be5b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8NpcGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x09be5c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8NpcGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x09be5f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8NpcGhostEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x09c3050 _ZNSt3__120__shared_ptr_emplaceI8NpcGhostNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x09c3060 _ZNSt3__120__shared_ptr_emplaceI8NpcGhostNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcGhost : Type_1cab3e8 {
    NpcGhost();
    explicit NpcGhost(const ActorInit& init);
    TYPE_INFO(NpcGhost, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~NpcGhost() override;
    void update();
    char _b0[0x220];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcGhost, NpcGhost>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcGhost::NpcGhost() {}
DEFINE_REGISTER_SELF(NpcGhost)
