// 0x08a1680 _Z11createActorIL9ActorKind175E9ItemFairyENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x08a17c0 _ZN12ActorFactory6createI9ItemFairyEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x08a1bf0 _ZNSt3__110shared_ptrI9ItemFairyED2Ev
// 0x08a1c50 _Z9makeActorI9ItemFairyENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x08a1f30 _ZNK9ItemFairy6isTypeEPK8TypeInfo
// 0x08a2100 _ZNK9ItemFairy8typeInfoEv
// 0x08a2120 _ZN9ItemFairy12registerSelfEv
// 0x08a54f0 _Z6lockAsI9ItemFairy11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x08a5620 _ZN10UpdateList3addI9ItemFairyEEvRKNSt3__110shared_ptrIT_EE
// 0x08a5760 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ItemFairyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x08a5780 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ItemFairyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x08a57c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9ItemFairyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x08a5820 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9ItemFairyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x08a5860 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ItemFairyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x08a5870 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ItemFairyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x08a58a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ItemFairyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x08a58f0 _ZN9ItemFairy14staticTypeInfoEv
// 0x08a5af0 _ZNSt3__120__shared_ptr_emplaceI9ItemFairyNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x08a5b00 _ZNSt3__120__shared_ptr_emplaceI9ItemFairyNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb28b8 : Type_1cab3e8 {
    Type_1cb28b8();
    TYPE_INFO(Type_1cb28b8, Type_1cab3e8);
};

struct Type_1cb28a8 : Type_1cb28b8 {
    Type_1cb28a8();
    TYPE_INFO(Type_1cb28a8, Type_1cb28b8);
};

struct ItemFairy : Type_1cb28a8 {
    ItemFairy();
    explicit ItemFairy(const ActorInit& init);
    TYPE_INFO(ItemFairy, Type_1cb28a8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ItemFairy() override;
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
    virtual void _v37();
    virtual void _v38();
    virtual void _v39();
    virtual void _v40();
    virtual void _v41();
    virtual void _v42();
    virtual void update();
    char _b0[0x270];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ItemFairy, ItemFairy>(const std::shared_ptr<Scene>&, const ActorParam*);

ItemFairy::ItemFairy() {}
DEFINE_REGISTER_SELF(ItemFairy)
