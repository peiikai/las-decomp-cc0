// 0x0a78080 _Z11createActorIL9ActorKind492E7ObjBeamENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a781c0 _ZN12ActorFactory6createI7ObjBeamEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a785f0 _ZNSt3__110shared_ptrI7ObjBeamED2Ev
// 0x0a78650 _Z9makeActorI7ObjBeamENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a78d30 _ZNK7ObjBeam6isTypeEPK8TypeInfo
// 0x0a78eb0 _ZNK7ObjBeam8typeInfoEv
// 0x0a78ed0 _ZN7ObjBeam12registerSelfEv
// 0x0a79ed0 _Z6lockAsI7ObjBeam11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a7a000 _ZN10UpdateList3addI7ObjBeamEEvRKNSt3__110shared_ptrIT_EE
// 0x0a7a140 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBeamEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0a7a160 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBeamEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0a7a1a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI7ObjBeamEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0a7a200 _ZNKSt3__110__function6__funcIZN10UpdateList3addI7ObjBeamEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0a7a240 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBeamEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0a7a250 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBeamEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0a7a280 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBeamEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0a7a2c0 _ZN7ObjBeam14staticTypeInfoEv
// 0x0a7a310 _ZNSt3__120__shared_ptr_emplaceI7ObjBeamNS_9allocatorIS1_EEED2Ev
// 0x0a7a340 _ZNSt3__120__shared_ptr_emplaceI7ObjBeamNS_9allocatorIS1_EEED0Ev
// 0x0a7a380 _ZNSt3__120__shared_ptr_emplaceI7ObjBeamNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a7a390 _ZNSt3__120__shared_ptr_emplaceI7ObjBeamNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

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

struct ObjBeam : Type_1cadfb8 {
    ObjBeam();
    explicit ObjBeam(const ActorInit& init);
    TYPE_INFO(ObjBeam, Type_1cadfb8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjBeam() override;
    void update();
    char _b0[0x270];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBeam, ObjBeam>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBeam::ObjBeam() {}
DEFINE_REGISTER_SELF(ObjBeam)
