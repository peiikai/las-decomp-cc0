// 0x0063b60 _ZNSt3__110shared_ptrI12MapKinematicED2Ev
// 0x00643f0 _ZN12MapKinematic14staticTypeInfoEv
// 0x08f8300 _Z11createActorIL9ActorKind390E12MapKinematicENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x08f8440 _ZN12ActorFactory6createI12MapKinematicEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x08f8870 _Z9makeActorI12MapKinematicENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x08f8c00 _ZNK12MapKinematic6isTypeEPK8TypeInfo
// 0x08f8d80 _ZNK12MapKinematic8typeInfoEv
// 0x08f8da0 _ZN12MapKinematic12registerSelfEv
// 0x08f8ea0 _Z6lockAsI12MapKinematic11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x08f8fd0 _ZN10UpdateList3addI12MapKinematicEEvRKNSt3__110shared_ptrIT_EE
// 0x08f9110 _ZNSt3__110__function6__funcIZN10UpdateList3addI12MapKinematicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x08f9130 _ZNSt3__110__function6__funcIZN10UpdateList3addI12MapKinematicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x08f9170 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12MapKinematicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x08f91d0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12MapKinematicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x08f9210 _ZNSt3__110__function6__funcIZN10UpdateList3addI12MapKinematicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x08f9220 _ZNSt3__110__function6__funcIZN10UpdateList3addI12MapKinematicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x08f9250 _ZNSt3__110__function6__funcIZN10UpdateList3addI12MapKinematicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x08f9910 _ZNSt3__120__shared_ptr_emplaceI12MapKinematicNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x08f9920 _ZNSt3__120__shared_ptr_emplaceI12MapKinematicNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab680 : Type_1cab3e8 {
    Type_1cab680();
    TYPE_INFO(Type_1cab680, Type_1cab3e8);
};

struct MapKinematic : Type_1cab680 {
    MapKinematic();
    explicit MapKinematic(const ActorInit& init);
    TYPE_INFO(MapKinematic, Type_1cab680);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~MapKinematic() override;
    void update();
    char _b0[0x310];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::MapKinematic, MapKinematic>(const std::shared_ptr<Scene>&, const ActorParam*);

MapKinematic::MapKinematic() {}
DEFINE_REGISTER_SELF(MapKinematic)
