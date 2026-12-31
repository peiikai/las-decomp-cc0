// 0x0bf6db0 _Z11createActorIL9ActorKind253E8ObjLeverENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0bf6ef0 _ZN12ActorFactory6createI8ObjLeverEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0bf7320 _ZNSt3__110shared_ptrI8ObjLeverED2Ev
// 0x0bf7380 _Z9makeActorI8ObjLeverENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0bf7420 _ZNSt3__110shared_ptrI8ObjLeverE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0bf7ec0 _ZNK8ObjLever6isTypeEPK8TypeInfo
// 0x0bf7ff0 _ZNK8ObjLever8typeInfoEv
// 0x0bf8010 _ZN8ObjLever12registerSelfEv
// 0x0bf8700 _Z6lockAsI8ObjLever11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bf8830 _ZN10UpdateList3addI8ObjLeverEEvRKNSt3__110shared_ptrIT_EE
// 0x0bf8970 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjLeverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0bf8990 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjLeverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0bf89d0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjLeverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0bf8a30 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjLeverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0bf8a70 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjLeverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0bf8a80 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjLeverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0bf8ab0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjLeverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0bf8cf0 _ZN8ObjLever14staticTypeInfoEv
// 0x0bfa9f0 _ZNSt3__120__shared_ptr_emplaceI8ObjLeverNS_9allocatorIS1_EEED2Ev
// 0x0bfaa20 _ZNSt3__120__shared_ptr_emplaceI8ObjLeverNS_9allocatorIS1_EEED0Ev
// 0x0bfaa60 _ZNSt3__120__shared_ptr_emplaceI8ObjLeverNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0bfaa70 _ZNSt3__120__shared_ptr_emplaceI8ObjLeverNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjLever : Type_1cab3e8 {
    ObjLever();
    explicit ObjLever(const ActorInit& init);  // 0x0bf7550
    TYPE_INFO(ObjLever, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjLever() override;
    void update();
    char _b0[0x390];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjLever, ObjLever>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjLever::ObjLever() {}
DEFINE_REGISTER_SELF(ObjLever)
