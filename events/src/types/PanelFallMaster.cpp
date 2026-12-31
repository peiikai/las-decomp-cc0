// 0x0ce3290 _ZNSt3__110shared_ptrI15PanelFallMasterED2Ev
// 0x0cef600 _Z11createActorIL9ActorKind541E15PanelFallMasterENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cef740 _ZN12ActorFactory6createI15PanelFallMasterEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0cefb70 _Z9makeActorI15PanelFallMasterENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0cefc10 _ZNSt3__110shared_ptrI15PanelFallMasterE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0cf0e70 _ZNK15PanelFallMaster6isTypeEPK8TypeInfo
// 0x0cf0ec0 _ZNK15PanelFallMaster8typeInfoEv
// 0x0cf0ee0 _ZN15PanelFallMaster12registerSelfEv
// 0x0cf1b40 _Z6lockAsI15PanelFallMaster11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cf1c70 _ZN10UpdateList3addI15PanelFallMasterEEvRKNSt3__110shared_ptrIT_EE
// 0x0cf1d80 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelFallMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0cf1da0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelFallMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0cf1de0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15PanelFallMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0cf1e40 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15PanelFallMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0cf1e80 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelFallMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0cf1e90 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelFallMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0cf1ec0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15PanelFallMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0cf22b0 _ZN15PanelFallMaster14staticTypeInfoEv
// 0x0cf2300 _ZNK15DerivedTypeInfoI12Type_1cbade8E9isDerivedEPK8TypeInfo
// 0x0cf2350 _ZN12Type_1cbade814staticTypeInfoEv
// 0x0cf2440 _ZN12Type_1cbade89checkTypeEPK8TypeInfo
// 0x0cff010 _ZNSt3__120__shared_ptr_emplaceI15PanelFallMasterNS_9allocatorIS1_EEED2Ev
// 0x0cff040 _ZNSt3__120__shared_ptr_emplaceI15PanelFallMasterNS_9allocatorIS1_EEED0Ev
// 0x0cff080 _ZNSt3__120__shared_ptr_emplaceI15PanelFallMasterNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0cff090 _ZNSt3__120__shared_ptr_emplaceI15PanelFallMasterNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cbadf8 : Type_1cab400 {
    Type_1cbadf8();
    TYPE_INFO(Type_1cbadf8, Type_1cab400);
};

struct Type_1cbade8 : Type_1cbadf8 {
    Type_1cbade8() {}
    TYPE_INFO(Type_1cbade8, Type_1cbadf8);
};

struct PanelFallMaster final : Type_1cbade8 {
    PanelFallMaster();
    explicit PanelFallMaster(const ActorInit& init);  // 0x0cefd40
    TYPE_INFO(PanelFallMaster, Type_1cbade8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~PanelFallMaster() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1660];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PanelFallMaster, PanelFallMaster>(const std::shared_ptr<Scene>&, const ActorParam*);

PanelFallMaster::PanelFallMaster() {}
DEFINE_REGISTER_SELF(PanelFallMaster)
