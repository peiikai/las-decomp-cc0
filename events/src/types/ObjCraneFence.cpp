// 0x09bb2c0 _ZNSt3__110shared_ptrI13ObjCraneFenceED2Ev
// 0x09bb430 _ZN13ObjCraneFence14staticTypeInfoEv
// 0x0ae1a50 _Z11createActorIL9ActorKind536E13ObjCraneFenceENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ae1b90 _ZN12ActorFactory6createI13ObjCraneFenceEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ae1fc0 _Z9makeActorI13ObjCraneFenceENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0ae2060 _ZNSt3__110shared_ptrI13ObjCraneFenceE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0ae2ba0 _ZNK13ObjCraneFence6isTypeEPK8TypeInfo
// 0x0ae2cd0 _ZNK13ObjCraneFence8typeInfoEv
// 0x0ae2cf0 _ZN13ObjCraneFence12registerSelfEv
// 0x0ae2de0 _Z6lockAsI13ObjCraneFence11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ae2f10 _ZN10UpdateList3addI13ObjCraneFenceEEvRKNSt3__110shared_ptrIT_EE
// 0x0ae3050 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCraneFenceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0ae3070 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCraneFenceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0ae30b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjCraneFenceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0ae3110 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjCraneFenceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0ae3150 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCraneFenceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0ae3160 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCraneFenceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0ae3190 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCraneFenceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0ae38e0 _ZNSt3__120__shared_ptr_emplaceI13ObjCraneFenceNS_9allocatorIS1_EEED2Ev
// 0x0ae3910 _ZNSt3__120__shared_ptr_emplaceI13ObjCraneFenceNS_9allocatorIS1_EEED0Ev
// 0x0ae3950 _ZNSt3__120__shared_ptr_emplaceI13ObjCraneFenceNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0ae3960 _ZNSt3__120__shared_ptr_emplaceI13ObjCraneFenceNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0ae31e0;
struct ObjCraneFence : Type_1cab3e8 {
    ObjCraneFence();
    explicit ObjCraneFence(const ActorInit& init);  // 0x0ae2190
    TYPE_INFO(ObjCraneFence, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjCraneFence() override;
    char _b0[0x200];
    StateMachine<Owner_0ae31e0, 2> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x110 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjCraneFence, ObjCraneFence>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjCraneFence::ObjCraneFence() {}
DEFINE_REGISTER_SELF(ObjCraneFence)
