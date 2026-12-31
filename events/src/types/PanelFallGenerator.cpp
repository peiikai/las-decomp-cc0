// 0x0ced1d0 _Z11createActorIL9ActorKind609E18PanelFallGeneratorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ced310 _ZN12ActorFactory6createI18PanelFallGeneratorEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ced740 _ZNSt3__110shared_ptrI18PanelFallGeneratorED2Ev
// 0x0ced7a0 _Z9makeActorI18PanelFallGeneratorENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0cedac0 _ZNK18PanelFallGenerator6isTypeEPK8TypeInfo
// 0x0cedad0 _ZNK18PanelFallGenerator8typeInfoEv
// 0x0cedaf0 _ZN18PanelFallGenerator12registerSelfEv
// 0x0ceee10 _Z6lockAsI18PanelFallGenerator11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ceef40 _ZN10UpdateList3addI18PanelFallGeneratorEEvRKNSt3__110shared_ptrIT_EE
// 0x0cef080 _ZNSt3__110__function6__funcIZN10UpdateList3addI18PanelFallGeneratorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0cef0a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18PanelFallGeneratorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0cef0e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18PanelFallGeneratorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0cef140 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18PanelFallGeneratorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0cef180 _ZNSt3__110__function6__funcIZN10UpdateList3addI18PanelFallGeneratorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0cef190 _ZNSt3__110__function6__funcIZN10UpdateList3addI18PanelFallGeneratorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0cef1c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18PanelFallGeneratorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0cef210 _ZN18PanelFallGenerator14staticTypeInfoEv
// 0x0cef260 _ZN18PanelFallGenerator9checkTypeEPK8TypeInfo
// 0x0cef430 _ZNSt3__120__shared_ptr_emplaceI18PanelFallGeneratorNS_9allocatorIS1_EEED2Ev
// 0x0cef460 _ZNSt3__120__shared_ptr_emplaceI18PanelFallGeneratorNS_9allocatorIS1_EEED0Ev
// 0x0cef4a0 _ZNSt3__120__shared_ptr_emplaceI18PanelFallGeneratorNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0cef4b0 _ZNSt3__120__shared_ptr_emplaceI18PanelFallGeneratorNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0cef4c0 _Z11createActorIL9ActorKind610E18PanelFallGeneratorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cbada8 : Type_1cab3e8 {
    Type_1cbada8();
    TYPE_INFO(Type_1cbada8, Type_1cab3e8);
};

struct PanelFallGenerator : Type_1cbada8 {
    PanelFallGenerator();
    explicit PanelFallGenerator(const ActorInit& init);
    TYPE_INFO(PanelFallGenerator, Type_1cbada8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~PanelFallGenerator() override;
    virtual void _v16();
    virtual void _v17();
    virtual void _v18();
    virtual void _v19();
    virtual void _v20();
    virtual void _v21();
    virtual void _v22();
    virtual void _v23();
    virtual void _v24();
    virtual void _v25();
    virtual void _v26();
    virtual void _v27();
    virtual void _v28();
    virtual void _v29();
    virtual void _v30();
    virtual void _v31();
    virtual void _v32();
    virtual void _v33();
    virtual void _v34();
    virtual void _v35();
    virtual void _v36();
    virtual void update();
    char _b0[0x380];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PanelFallGeneratorRupee, PanelFallGenerator>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::PanelFallGeneratorHeart, PanelFallGenerator>(const std::shared_ptr<Scene>&, const ActorParam*);

PanelFallGenerator::PanelFallGenerator() {}
DEFINE_REGISTER_SELF(PanelFallGenerator)
