// 0x00546c0 _ZNSt3__110shared_ptrI8ObjCraneED2Ev
// 0x0054a20 _ZN8ObjCrane14staticTypeInfoEv
// 0x0ad5380 _Z11createActorIL9ActorKind324E8ObjCraneENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ad54c0 _ZN12ActorFactory6createI8ObjCraneEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ad58f0 _Z9makeActorI8ObjCraneENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0ad5990 _ZNSt3__110shared_ptrI8ObjCraneE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0ad7f20 _ZNK8ObjCrane6isTypeEPK8TypeInfo
// 0x0ad8050 _ZNK8ObjCrane8typeInfoEv
// 0x0ad8070 _ZN8ObjCrane12registerSelfEv
// 0x0ad8160 _Z6lockAsI8ObjCrane11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ad8290 _ZN10UpdateList3addI8ObjCraneEEvRKNSt3__110shared_ptrIT_EE
// 0x0ad83d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjCraneEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0ad83f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjCraneEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0ad8430 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjCraneEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0ad8490 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjCraneEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0ad84d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjCraneEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0ad84e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjCraneEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0ad8510 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjCraneEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0adedd0 _ZNSt3__120__shared_ptr_emplaceI8ObjCraneNS_9allocatorIS1_EEED2Ev
// 0x0adee00 _ZNSt3__120__shared_ptr_emplaceI8ObjCraneNS_9allocatorIS1_EEED0Ev
// 0x0adee40 _ZNSt3__120__shared_ptr_emplaceI8ObjCraneNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0adee50 _ZNSt3__120__shared_ptr_emplaceI8ObjCraneNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjCrane : Type_1cab3e8 {
    ObjCrane();
    explicit ObjCrane(const ActorInit& init);  // 0x0ad5ac0
    TYPE_INFO(ObjCrane, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjCrane() override;
    void update();
    char _b0[0x650];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjCrane, ObjCrane>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjCrane::ObjCrane() {}
DEFINE_REGISTER_SELF(ObjCrane)
