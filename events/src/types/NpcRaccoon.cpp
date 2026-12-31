// 0x0a196e0 _Z11createActorIL9ActorKind351E10NpcRaccoonENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a19810 _ZN12ActorFactory6createI10NpcRaccoonEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a19cc0 _Z9makeActorI10NpcRaccoonENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a19d60 _ZNSt3__110shared_ptrI10NpcRaccoonE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0a1a9c0 _ZNK10NpcRaccoon6isTypeEPK8TypeInfo
// 0x0a1ab50 _ZNK10NpcRaccoon8typeInfoEv
// 0x0a1abb0 _ZN10NpcRaccoon12registerSelfEv
// 0x0a1b700 _Z6lockAsI10NpcRaccoon11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a1b860 _ZN10UpdateList3addI10NpcRaccoonEEvRKNSt3__110shared_ptrIT_EE
// 0x0a1b9f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRaccoonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0a1ba60 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRaccoonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0a1bad0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10NpcRaccoonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0a1bb30 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10NpcRaccoonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0a1bb70 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRaccoonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0a1bbd0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRaccoonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0a1bc30 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRaccoonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0a21950 _ZNSt3__120__shared_ptr_emplaceI10NpcRaccoonNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a21960 _ZNSt3__120__shared_ptr_emplaceI10NpcRaccoonNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcRaccoon : Type_1cab3e8 {
    NpcRaccoon();
    explicit NpcRaccoon(const ActorInit& init);  // 0x0a19e90
    TYPE_INFO(NpcRaccoon, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~NpcRaccoon() override;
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
    char _b0[0x270];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcRaccoon, NpcRaccoon>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcRaccoon::NpcRaccoon() {}
DEFINE_REGISTER_SELF(NpcRaccoon)
