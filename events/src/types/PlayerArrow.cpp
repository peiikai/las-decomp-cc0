// 0x025e700 _ZN11PlayerArrow14staticTypeInfoEv
// 0x025e750 _ZNSt3__110shared_ptrI11PlayerArrowED2Ev
// 0x0d5a450 _Z11createActorIL9ActorKind387E11PlayerArrowENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0d5a590 _ZN12ActorFactory6createI11PlayerArrowEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0d5a9c0 _Z9makeActorI11PlayerArrowENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0d5aa60 _ZNSt3__110shared_ptrI11PlayerArrowE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0d5c7f0 _ZNK11PlayerArrow6isTypeEPK8TypeInfo
// 0x0d5c920 _ZNK11PlayerArrow8typeInfoEv
// 0x0d5c940 _ZN11PlayerArrow12registerSelfEv
// 0x0d5ce50 _Z6lockAsI11PlayerArrow11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0d5cf80 _ZN10UpdateList3addI11PlayerArrowEEvRKNSt3__110shared_ptrIT_EE
// 0x0d5d090 _ZNSt3__110__function6__funcIZN10UpdateList3addI11PlayerArrowEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0d5d0b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11PlayerArrowEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0d5d0f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11PlayerArrowEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0d5d150 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11PlayerArrowEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0d5d190 _ZNSt3__110__function6__funcIZN10UpdateList3addI11PlayerArrowEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0d5d1a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11PlayerArrowEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0d5d1d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11PlayerArrowEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0d5d3b0 _ZNSt3__120__shared_ptr_emplaceI11PlayerArrowNS_9allocatorIS1_EEED2Ev
// 0x0d5d3e0 _ZNSt3__120__shared_ptr_emplaceI11PlayerArrowNS_9allocatorIS1_EEED0Ev
// 0x0d5d420 _ZNSt3__120__shared_ptr_emplaceI11PlayerArrowNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0d5d430 _ZNSt3__120__shared_ptr_emplaceI11PlayerArrowNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct PlayerArrow final : Type_1cab3e8 {
    PlayerArrow();
    explicit PlayerArrow(const ActorInit& init);  // 0x0d5ab90
    TYPE_INFO(PlayerArrow, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~PlayerArrow() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x3f0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PlayerArrow, PlayerArrow>(const std::shared_ptr<Scene>&, const ActorParam*);

PlayerArrow::PlayerArrow() {}
DEFINE_REGISTER_SELF(PlayerArrow)
