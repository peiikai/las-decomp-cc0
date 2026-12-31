// 0x0d15d20 _ZNSt3__110shared_ptrI13TagShadowLinkED2Ev
// 0x0e2ba70 _Z11createActorIL9ActorKind580E13TagShadowLinkENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0e2bbb0 _ZN12ActorFactory6createI13TagShadowLinkEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0e2bfe0 _Z9makeActorI13TagShadowLinkENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0e2c080 _ZNSt3__110shared_ptrI13TagShadowLinkE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0e2c590 _ZNK13TagShadowLink6isTypeEPK8TypeInfo
// 0x0e2c6c0 _ZNK13TagShadowLink8typeInfoEv
// 0x0e2c6e0 _ZN13TagShadowLink12registerSelfEv
// 0x0e2d250 _Z6lockAsI13TagShadowLink11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0e2d540 _ZN13TagShadowLink14staticTypeInfoEv
// 0x0e2dd00 _ZN10UpdateList3addI13TagShadowLinkEEvRKNSt3__110shared_ptrIT_EE
// 0x0e2de10 _ZNSt3__110__function6__funcIZN10UpdateList3addI13TagShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0e2de30 _ZNSt3__110__function6__funcIZN10UpdateList3addI13TagShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0e2de70 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13TagShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0e2ded0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13TagShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0e2df10 _ZNSt3__110__function6__funcIZN10UpdateList3addI13TagShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0e2df20 _ZNSt3__110__function6__funcIZN10UpdateList3addI13TagShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0e2df50 _ZNSt3__110__function6__funcIZN10UpdateList3addI13TagShadowLinkEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0e2f5b0 _ZNSt3__120__shared_ptr_emplaceI13TagShadowLinkNS_9allocatorIS1_EEED2Ev
// 0x0e2f5e0 _ZNSt3__120__shared_ptr_emplaceI13TagShadowLinkNS_9allocatorIS1_EEED0Ev
// 0x0e2f620 _ZNSt3__120__shared_ptr_emplaceI13TagShadowLinkNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0e2f630 _ZNSt3__120__shared_ptr_emplaceI13TagShadowLinkNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"
#include "game/StateMachine.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

class Owner_0e2dfa0;
struct TagShadowLink final : Type_1cab3e8 {
    TagShadowLink();
    explicit TagShadowLink(const ActorInit& init);  // 0x0e2c1b0
    TYPE_INFO(TagShadowLink, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~TagShadowLink() override;
    char _b0[0x200];
    StateMachine<Owner_0e2dfa0, 4> mStates;  // 0x2b0
    void update() { mStates.update(); }
    int priority() const final { return mPriority; }
    char _end[0x180 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::TagShadowLink, TagShadowLink>(const std::shared_ptr<Scene>&, const ActorParam*);

TagShadowLink::TagShadowLink() {}
DEFINE_REGISTER_SELF(TagShadowLink)
