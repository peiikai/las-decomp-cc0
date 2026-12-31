// 0x0e114d0 _ZNSt3__110shared_ptrI14TagSwitchLightED2Ev
// 0x0e12000 _ZN14TagSwitchLight14staticTypeInfoEv
// 0x0e35440 _Z11createActorIL9ActorKind577E14TagSwitchLightENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0e35580 _ZN12ActorFactory6createI14TagSwitchLightEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0e359b0 _Z9makeActorI14TagSwitchLightENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0e35a50 _ZNSt3__110shared_ptrI14TagSwitchLightE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0e36090 _ZNK14TagSwitchLight6isTypeEPK8TypeInfo
// 0x0e36210 _ZNK14TagSwitchLight8typeInfoEv
// 0x0e36230 _ZN14TagSwitchLight12registerSelfEv
// 0x0e36300 _Z6lockAsI14TagSwitchLight11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0e36430 _ZN10UpdateList3addI14TagSwitchLightEEvRKNSt3__110shared_ptrIT_EE
// 0x0e36540 _ZNSt3__110__function6__funcIZN10UpdateList3addI14TagSwitchLightEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0e36560 _ZNSt3__110__function6__funcIZN10UpdateList3addI14TagSwitchLightEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0e365a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14TagSwitchLightEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0e36600 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14TagSwitchLightEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0e36640 _ZNSt3__110__function6__funcIZN10UpdateList3addI14TagSwitchLightEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0e36650 _ZNSt3__110__function6__funcIZN10UpdateList3addI14TagSwitchLightEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0e36680 _ZNSt3__110__function6__funcIZN10UpdateList3addI14TagSwitchLightEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0e36d70 _ZNSt3__120__shared_ptr_emplaceI14TagSwitchLightNS_9allocatorIS1_EEED2Ev
// 0x0e36da0 _ZNSt3__120__shared_ptr_emplaceI14TagSwitchLightNS_9allocatorIS1_EEED0Ev
// 0x0e36de0 _ZNSt3__120__shared_ptr_emplaceI14TagSwitchLightNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0e36df0 _ZNSt3__120__shared_ptr_emplaceI14TagSwitchLightNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cc1a50 : Type_1cab3e8 {
    Type_1cc1a50();
    TYPE_INFO(Type_1cc1a50, Type_1cab3e8);
};

struct TagSwitchLight final : Type_1cc1a50 {
    TagSwitchLight();
    explicit TagSwitchLight(const ActorInit& init);  // 0x0e35b80
    TYPE_INFO(TagSwitchLight, Type_1cc1a50);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~TagSwitchLight() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x310];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::TagSwitchLight, TagSwitchLight>(const std::shared_ptr<Scene>&, const ActorParam*);

TagSwitchLight::TagSwitchLight() {}
DEFINE_REGISTER_SELF(TagSwitchLight)
