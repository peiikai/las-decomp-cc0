// 0x0a24cc0 _Z11createActorIL9ActorKind361E10NpcRichardENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a24df0 _ZN12ActorFactory6createI10NpcRichardEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a252a0 _Z9makeActorI10NpcRichardENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a259e0 _ZNK10NpcRichard6isTypeEPK8TypeInfo
// 0x0a25b70 _ZNK10NpcRichard8typeInfoEv
// 0x0a25bd0 _ZN10NpcRichard12registerSelfEv
// 0x0a260a0 _Z6lockAsI10NpcRichard11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a26200 _ZN10UpdateList3addI10NpcRichardEEvRKNSt3__110shared_ptrIT_EE
// 0x0a26390 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRichardEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0a26400 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRichardEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0a26470 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10NpcRichardEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0a264d0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10NpcRichardEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0a26510 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRichardEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0a26570 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRichardEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0a265d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10NpcRichardEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0a28010 _ZNSt3__120__shared_ptr_emplaceI10NpcRichardNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a28020 _ZNSt3__120__shared_ptr_emplaceI10NpcRichardNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcRichard : Type_1cab3e8 {
    NpcRichard();
    explicit NpcRichard(const ActorInit& init);
    TYPE_INFO(NpcRichard, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~NpcRichard() override;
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
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcRichard, NpcRichard>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcRichard::NpcRichard() {}
DEFINE_REGISTER_SELF(NpcRichard)
