// 0x076be60 _ZN12ObjVireMagic14staticTypeInfoEv
// 0x076beb0 _ZNSt3__110shared_ptrI12ObjVireMagicED2Ev
// 0x0cb8190 _Z11createActorIL9ActorKind479E12ObjVireMagicENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cb82d0 _ZN12ActorFactory6createI12ObjVireMagicEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0cb8700 _Z9makeActorI12ObjVireMagicENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0cb8cf0 _ZNK12ObjVireMagic6isTypeEPK8TypeInfo
// 0x0cb8e70 _ZNK12ObjVireMagic8typeInfoEv
// 0x0cb8e90 _ZN12ObjVireMagic12registerSelfEv
// 0x0cb9040 _Z6lockAsI12ObjVireMagic11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cb9170 _ZN10UpdateList3addI12ObjVireMagicEEvRKNSt3__110shared_ptrIT_EE
// 0x0cb9280 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjVireMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0cb92a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjVireMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0cb92e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12ObjVireMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0cb9340 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12ObjVireMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0cb9380 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjVireMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0cb9390 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjVireMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0cb93c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjVireMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0cba140 _ZNSt3__120__shared_ptr_emplaceI12ObjVireMagicNS_9allocatorIS1_EEED2Ev
// 0x0cba170 _ZNSt3__120__shared_ptr_emplaceI12ObjVireMagicNS_9allocatorIS1_EEED0Ev
// 0x0cba1b0 _ZNSt3__120__shared_ptr_emplaceI12ObjVireMagicNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0cba1c0 _ZNSt3__120__shared_ptr_emplaceI12ObjVireMagicNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct ObjVireMagic final : Type_1cadfb8 {
    ObjVireMagic();
    explicit ObjVireMagic(const ActorInit& init);
    TYPE_INFO(ObjVireMagic, Type_1cadfb8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjVireMagic() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x280];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjVireMagic, ObjVireMagic>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjVireMagic::ObjVireMagic() {}
DEFINE_REGISTER_SELF(ObjVireMagic)
