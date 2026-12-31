// 0x0b232e0 _Z11createActorIL9ActorKind423E11ObjHousePotENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b23410 _ZN12ActorFactory6createI11ObjHousePotEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b238c0 _Z9makeActorI11ObjHousePotENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b23960 _ZNSt3__110shared_ptrI11ObjHousePotE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0b26ce0 _ZNK11ObjHousePot6isTypeEPK8TypeInfo
// 0x0b26e70 _ZNK11ObjHousePot8typeInfoEv
// 0x0b26ed0 _ZN11ObjHousePot12registerSelfEv
// 0x0b27260 _Z6lockAsI11ObjHousePot11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b273c0 _ZN10UpdateList3addI11ObjHousePotEEvRKNSt3__110shared_ptrIT_EE
// 0x0b27550 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjHousePotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0b275c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjHousePotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0b27630 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjHousePotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0b27690 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjHousePotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0b276d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjHousePotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0b27730 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjHousePotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0b27790 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjHousePotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0b2e040 _ZNSt3__120__shared_ptr_emplaceI11ObjHousePotNS_9allocatorIS1_EEED2Ev
// 0x0b2e070 _ZNSt3__120__shared_ptr_emplaceI11ObjHousePotNS_9allocatorIS1_EEED0Ev
// 0x0b2e0b0 _ZNSt3__120__shared_ptr_emplaceI11ObjHousePotNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b2e0c0 _ZNSt3__120__shared_ptr_emplaceI11ObjHousePotNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0b2e0d0 _Z11createActorIL9ActorKind235E11ObjHousePotENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b2e200 _Z11createActorIL9ActorKind491E11ObjHousePotENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b2e330 _Z11createActorIL9ActorKind265E11ObjHousePotENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b2e460 _Z11createActorIL9ActorKind272E11ObjHousePotENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjHousePot : Type_1cab3e8 {
    ObjHousePot();
    explicit ObjHousePot(const ActorInit& init);  // 0x0b23a90
    TYPE_INFO(ObjHousePot, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjHousePot() override;
    void update();
    char _b0[0x530];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjHousePot, ObjHousePot>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjElephantStatue, ObjHousePot>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBigPot, ObjHousePot>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjDungeonPot, ObjHousePot>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjMatFacePot, ObjHousePot>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjHousePot::ObjHousePot() {}
DEFINE_REGISTER_SELF(ObjHousePot)
