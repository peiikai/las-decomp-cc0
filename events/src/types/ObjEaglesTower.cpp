// 0x0b0d7f0 _Z11createActorIL9ActorKind228E14ObjEaglesTowerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b0d920 _ZN12ActorFactory6createI14ObjEaglesTowerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b0ddd0 _Z9makeActorI14ObjEaglesTowerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b0dff0 _ZNK14ObjEaglesTower6isTypeEPK8TypeInfo
// 0x0b0e1e0 _ZNK14ObjEaglesTower8typeInfoEv
// 0x0b0e240 _ZN14ObjEaglesTower12registerSelfEv
// 0x0b0e380 _Z6lockAsI14ObjEaglesTower11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b0e4e0 _ZN10UpdateList3addI14ObjEaglesTowerEEvRKNSt3__110shared_ptrIT_EE
// 0x0b0ea70 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjEaglesTowerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0b0eae0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjEaglesTowerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0b0eb50 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14ObjEaglesTowerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0b0ebb0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14ObjEaglesTowerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0b0ebf0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjEaglesTowerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0b0ec50 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjEaglesTowerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0b0ecb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjEaglesTowerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0b0ee20 _ZNSt3__120__shared_ptr_emplaceI14ObjEaglesTowerNS_9allocatorIS1_EEED2Ev
// 0x0b0ee50 _ZNSt3__120__shared_ptr_emplaceI14ObjEaglesTowerNS_9allocatorIS1_EEED0Ev
// 0x0b0ee90 _ZNSt3__120__shared_ptr_emplaceI14ObjEaglesTowerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b0eea0 _ZNSt3__120__shared_ptr_emplaceI14ObjEaglesTowerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjFaceShrineGate : Type_1cab3e8 {
    ObjFaceShrineGate();
    TYPE_INFO(ObjFaceShrineGate, Type_1cab3e8);
};

struct ObjEaglesTower final : ObjFaceShrineGate {
    ObjEaglesTower();
    explicit ObjEaglesTower(const ActorInit& init);
    TYPE_INFO(ObjEaglesTower, ObjFaceShrineGate);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjEaglesTower() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x4e0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjEaglesTower, ObjEaglesTower>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjEaglesTower::ObjEaglesTower() {}
DEFINE_REGISTER_SELF(ObjEaglesTower)
