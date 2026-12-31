// 0x0c25630 _Z11createActorIL9ActorKind273E8ObjOshinENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c25770 _ZN12ActorFactory6createI8ObjOshinEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c25ba0 _ZNSt3__110shared_ptrI8ObjOshinED2Ev
// 0x0c25c00 _Z9makeActorI8ObjOshinENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c25ca0 _ZNSt3__110shared_ptrI8ObjOshinE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0c26e80 _ZNK8ObjOshin6isTypeEPK8TypeInfo
// 0x0c26fb0 _ZNK8ObjOshin8typeInfoEv
// 0x0c26fd0 _ZN8ObjOshin12registerSelfEv
// 0x0c273e0 _Z6lockAsI8ObjOshin11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c27510 _ZN10UpdateList3addI8ObjOshinEEvRKNSt3__110shared_ptrIT_EE
// 0x0c27650 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjOshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0c27670 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjOshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0c276b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjOshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0c27710 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjOshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0c27750 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjOshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0c27760 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjOshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0c27790 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjOshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0c27c00 _ZN8ObjOshin14staticTypeInfoEv
// 0x0c28810 _ZNSt3__120__shared_ptr_emplaceI8ObjOshinNS_9allocatorIS1_EEED2Ev
// 0x0c28840 _ZNSt3__120__shared_ptr_emplaceI8ObjOshinNS_9allocatorIS1_EEED0Ev
// 0x0c28880 _ZNSt3__120__shared_ptr_emplaceI8ObjOshinNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c28890 _ZNSt3__120__shared_ptr_emplaceI8ObjOshinNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjOshin : Type_1cab3e8 {
    ObjOshin();
    explicit ObjOshin(const ActorInit& init);  // 0x0c25dd0
    TYPE_INFO(ObjOshin, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjOshin() override;
    void update();
    char _b0[0x3c0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjOshin, ObjOshin>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjOshin::ObjOshin() {}
DEFINE_REGISTER_SELF(ObjOshin)
