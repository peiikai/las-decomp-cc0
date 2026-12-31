// 0x0785a00 _ZN13ObjAuraSphere14staticTypeInfoEv
// 0x0785a50 _ZNSt3__110shared_ptrI13ObjAuraSphereED2Ev
// 0x0a6ce00 _Z11createActorIL9ActorKind478E13ObjAuraSphereENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a6cf40 _ZN12ActorFactory6createI13ObjAuraSphereEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a6d370 _Z9makeActorI13ObjAuraSphereENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a6db40 _ZNK13ObjAuraSphere6isTypeEPK8TypeInfo
// 0x0a6dcc0 _ZNK13ObjAuraSphere8typeInfoEv
// 0x0a6dce0 _ZN13ObjAuraSphere12registerSelfEv
// 0x0a6dee0 _Z6lockAsI13ObjAuraSphere11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a6e010 _ZN10UpdateList3addI13ObjAuraSphereEEvRKNSt3__110shared_ptrIT_EE
// 0x0a6e150 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjAuraSphereEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0a6e170 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjAuraSphereEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0a6e1b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjAuraSphereEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0a6e210 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjAuraSphereEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0a6e250 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjAuraSphereEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0a6e260 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjAuraSphereEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0a6e290 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjAuraSphereEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0a6eaa0 _ZNSt3__120__shared_ptr_emplaceI13ObjAuraSphereNS_9allocatorIS1_EEED2Ev
// 0x0a6ead0 _ZNSt3__120__shared_ptr_emplaceI13ObjAuraSphereNS_9allocatorIS1_EEED0Ev
// 0x0a6eb10 _ZNSt3__120__shared_ptr_emplaceI13ObjAuraSphereNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a6eb20 _ZNSt3__120__shared_ptr_emplaceI13ObjAuraSphereNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct ObjAuraSphere : Type_1cadfb8 {
    ObjAuraSphere();
    explicit ObjAuraSphere(const ActorInit& init);
    TYPE_INFO(ObjAuraSphere, Type_1cadfb8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjAuraSphere() override;
    void update();
    char _b0[0x280];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjAuraSphere, ObjAuraSphere>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjAuraSphere::ObjAuraSphere() {}
DEFINE_REGISTER_SELF(ObjAuraSphere)
