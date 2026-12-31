// 0x08cabb0 _Z11createActorIL9ActorKind169E12ItemSmallKeyENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x08cacf0 _ZN12ActorFactory6createI12ItemSmallKeyEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x08cb120 _ZNSt3__110shared_ptrI12ItemSmallKeyED2Ev
// 0x08cb180 _Z9makeActorI12ItemSmallKeyENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x08cb450 _ZNK12ItemSmallKey6isTypeEPK8TypeInfo
// 0x08cb5d0 _ZNK12ItemSmallKey8typeInfoEv
// 0x08cb5f0 _ZN12ItemSmallKey12registerSelfEv
// 0x08cddd0 _ZN12ItemSmallKey14staticTypeInfoEv
// 0x08cf160 _Z6lockAsI12ItemSmallKey11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x08cf290 _ZN10UpdateList3addI12ItemSmallKeyEEvRKNSt3__110shared_ptrIT_EE
// 0x08cf3d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ItemSmallKeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x08cf3f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ItemSmallKeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x08cf430 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12ItemSmallKeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x08cf490 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12ItemSmallKeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x08cf4d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ItemSmallKeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x08cf4e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ItemSmallKeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x08cf510 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ItemSmallKeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x08cf710 _ZNSt3__120__shared_ptr_emplaceI12ItemSmallKeyNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x08cf720 _ZNSt3__120__shared_ptr_emplaceI12ItemSmallKeyNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct ItemSmallKey : Type_1cb28b8 {
    ItemSmallKey();
    explicit ItemSmallKey(const ActorInit& init);
    TYPE_INFO(ItemSmallKey, Type_1cb28b8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ItemSmallKey() override;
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

template std::shared_ptr<SceneObject> createActor<ActorKind::ItemSmallKey, ItemSmallKey>(const std::shared_ptr<Scene>&, const ActorParam*);

ItemSmallKey::ItemSmallKey() {}
DEFINE_REGISTER_SELF(ItemSmallKey)
