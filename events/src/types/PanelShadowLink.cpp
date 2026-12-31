// 0x085a4c0 _ZNSt3__110shared_ptrI15PanelShadowLinkED2Ev
// 0x0d074c0 _Z11createActorIL9ActorKind542E15PanelShadowLinkENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0d07600 _ZN12ActorFactory6createI15PanelShadowLinkEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0d07a30 _Z9makeActorI15PanelShadowLinkENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0d07ad0 _ZNSt3__110shared_ptrI15PanelShadowLinkE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0d09fe0 _ZNK15PanelShadowLink6isTypeEPK8TypeInfo
// 0x0d0a030 _ZNK15PanelShadowLink8typeInfoEv
// 0x0d0a050 _ZN15PanelShadowLink12registerSelfEv
// 0x0d0a5b0 _Z6lockAsI15PanelShadowLink11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0d0a6e0 _ZN10UpdateList3addI15PanelShadowLinkEEvRKNSt3__110shared_ptrIT_EE
// 0x0d0a7f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0d0a810 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0d0a850 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15PanelShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0d0a8b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15PanelShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0d0a8f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0d0a900 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0d0a930 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0d0b470 _ZN15PanelShadowLink14staticTypeInfoEv
// 0x0d0b4c0 _ZNK15DerivedTypeInfoI12Type_1cbae68E9isDerivedEPK8TypeInfo
// 0x0d0b510 _ZN12Type_1cbae6814staticTypeInfoEv
// 0x0d0b5b0 _ZN12Type_1cbae689checkTypeEPK8TypeInfo
// 0x0d1d0d0 _ZNSt3__120__shared_ptr_emplaceI15PanelShadowLinkNS_9allocatorIS1_EEED2Ev
// 0x0d1d100 _ZNSt3__120__shared_ptr_emplaceI15PanelShadowLinkNS_9allocatorIS1_EEED0Ev
// 0x0d1d140 _ZNSt3__120__shared_ptr_emplaceI15PanelShadowLinkNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0d1d150 _ZNSt3__120__shared_ptr_emplaceI15PanelShadowLinkNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cbae48 : Type_1cab400 {
    Type_1cbae48();
    TYPE_INFO(Type_1cbae48, Type_1cab400);
};

struct Type_1cbae68 : Type_1cbae48 {
    Type_1cbae68() {}
    TYPE_INFO(Type_1cbae68, Type_1cbae48);
};

struct PanelShadowLink final : Type_1cbae68 {
    PanelShadowLink();
    explicit PanelShadowLink(const ActorInit& init);  // 0x0d07c00
    TYPE_INFO(PanelShadowLink, Type_1cbae68);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~PanelShadowLink() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1910];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PanelShadowLink, PanelShadowLink>(const std::shared_ptr<Scene>&, const ActorParam*);

PanelShadowLink::PanelShadowLink() {}
DEFINE_REGISTER_SELF(PanelShadowLink)
