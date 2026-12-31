// 0x0cea5f0 _Z11createActorIL9ActorKind450E22PanelFallGeneratorBombENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cea730 _ZN12ActorFactory6createI22PanelFallGeneratorBombEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ceab60 _ZNSt3__110shared_ptrI22PanelFallGeneratorBombED2Ev
// 0x0ceabc0 _Z9makeActorI22PanelFallGeneratorBombENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0ceaed0 _ZNK22PanelFallGeneratorBomb6isTypeEPK8TypeInfo
// 0x0ceaee0 _ZNK22PanelFallGeneratorBomb8typeInfoEv
// 0x0ceaf00 _ZN22PanelFallGeneratorBomb12registerSelfEv
// 0x0ceca10 _Z6lockAsI22PanelFallGeneratorBomb11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cecb40 _ZN10UpdateList3addI22PanelFallGeneratorBombEEvRKNSt3__110shared_ptrIT_EE
// 0x0cecc80 _ZNSt3__110__function6__funcIZN10UpdateList3addI22PanelFallGeneratorBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0cecca0 _ZNSt3__110__function6__funcIZN10UpdateList3addI22PanelFallGeneratorBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0cecce0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI22PanelFallGeneratorBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0cecd40 _ZNKSt3__110__function6__funcIZN10UpdateList3addI22PanelFallGeneratorBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0cecd80 _ZNSt3__110__function6__funcIZN10UpdateList3addI22PanelFallGeneratorBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0cecd90 _ZNSt3__110__function6__funcIZN10UpdateList3addI22PanelFallGeneratorBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0cecdc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI22PanelFallGeneratorBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0cece10 _ZN22PanelFallGeneratorBomb14staticTypeInfoEv
// 0x0ceceb0 _ZN22PanelFallGeneratorBomb9checkTypeEPK8TypeInfo
// 0x0cecff0 _ZNSt3__120__shared_ptr_emplaceI22PanelFallGeneratorBombNS_9allocatorIS1_EEED2Ev
// 0x0ced020 _ZNSt3__120__shared_ptr_emplaceI22PanelFallGeneratorBombNS_9allocatorIS1_EEED0Ev
// 0x0ced060 _ZNSt3__120__shared_ptr_emplaceI22PanelFallGeneratorBombNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0ced070 _ZNSt3__120__shared_ptr_emplaceI22PanelFallGeneratorBombNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct PanelFallGeneratorBomb : Type_1cbada8 {
    PanelFallGeneratorBomb();
    explicit PanelFallGeneratorBomb(const ActorInit& init);
    TYPE_INFO(PanelFallGeneratorBomb, Type_1cbada8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~PanelFallGeneratorBomb() override;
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
    char _b0[0x3d0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PanelFallGeneratorBomb, PanelFallGeneratorBomb>(const std::shared_ptr<Scene>&, const ActorParam*);

PanelFallGeneratorBomb::PanelFallGeneratorBomb() {}
DEFINE_REGISTER_SELF(PanelFallGeneratorBomb)
