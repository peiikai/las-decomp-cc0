// 0x0cd4470 _Z11createActorIL9ActorKind574E13PanelUpstairsENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cd45b0 _ZN12ActorFactory6createI13PanelUpstairsEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0cd49e0 _ZNSt3__110shared_ptrI13PanelUpstairsED2Ev
// 0x0cd4a40 _Z9makeActorI13PanelUpstairsENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0cd5820 _ZNK13PanelUpstairs6isTypeEPK8TypeInfo
// 0x0cd5830 _ZNK13PanelUpstairs8typeInfoEv
// 0x0cd5850 _ZN13PanelUpstairs12registerSelfEv
// 0x0cd5b60 _Z6lockAsI13PanelUpstairs11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cd5c90 _ZN10UpdateList3addI13PanelUpstairsEEvRKNSt3__110shared_ptrIT_EE
// 0x0cd5da0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13PanelUpstairsEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0cd5dc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13PanelUpstairsEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0cd5e00 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13PanelUpstairsEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0cd5e60 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13PanelUpstairsEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0cd5ea0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13PanelUpstairsEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0cd5eb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13PanelUpstairsEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0cd5ee0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13PanelUpstairsEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0cd5f30 _ZN13PanelUpstairs14staticTypeInfoEv
// 0x0cd5fd0 _ZN13PanelUpstairs9checkTypeEPK8TypeInfo
// 0x0cd6110 _ZNSt3__120__shared_ptr_emplaceI13PanelUpstairsNS_9allocatorIS1_EEED2Ev
// 0x0cd6140 _ZNSt3__120__shared_ptr_emplaceI13PanelUpstairsNS_9allocatorIS1_EEED0Ev
// 0x0cd6180 _ZNSt3__120__shared_ptr_emplaceI13PanelUpstairsNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0cd6190 _ZNSt3__120__shared_ptr_emplaceI13PanelUpstairsNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0cd61a0 _Z11createActorIL9ActorKind573E13PanelUpstairsENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cd62e0 _Z11createActorIL9ActorKind575E13PanelUpstairsENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cd6420 _Z11createActorIL9ActorKind576E13PanelUpstairsENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct AreaUpstairs : Type_1cab3e8 {
    AreaUpstairs();
    TYPE_INFO(AreaUpstairs, Type_1cab3e8);
};

struct PanelUpstairs final : AreaUpstairs {
    PanelUpstairs();
    explicit PanelUpstairs(const ActorInit& init);
    TYPE_INFO(PanelUpstairs, AreaUpstairs);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~PanelUpstairs() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x390];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PanelUpstairs, PanelUpstairs>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::PanelDownstairs, PanelUpstairs>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::PanelWallUpstairs, PanelUpstairs>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::PanelWallDownstairs, PanelUpstairs>(const std::shared_ptr<Scene>&, const ActorParam*);

PanelUpstairs::PanelUpstairs() {}
DEFINE_REGISTER_SELF(PanelUpstairs)
