// 0x027faf0 _ZNSt3__110shared_ptrI13ObjLavaSplashED2Ev
// 0x027fb50 _ZN13ObjLavaSplash14staticTypeInfoEv
// 0x0be94f0 _Z11createActorIL9ActorKind571E13ObjLavaSplashENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0be9630 _ZN12ActorFactory6createI13ObjLavaSplashEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0be9a60 _Z9makeActorI13ObjLavaSplashENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0be9b00 _ZNSt3__110shared_ptrI13ObjLavaSplashE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0bea3f0 _ZNK13ObjLavaSplash6isTypeEPK8TypeInfo
// 0x0bea570 _ZNK13ObjLavaSplash8typeInfoEv
// 0x0bea590 _ZN13ObjLavaSplash12registerSelfEv
// 0x0beb070 _Z6lockAsI13ObjLavaSplash11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0beb1a0 _ZN10UpdateList3addI13ObjLavaSplashEEvRKNSt3__110shared_ptrIT_EE
// 0x0beb2e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjLavaSplashEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0beb300 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjLavaSplashEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0beb340 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjLavaSplashEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0beb3a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjLavaSplashEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0beb3e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjLavaSplashEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0beb3f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjLavaSplashEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0beb420 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjLavaSplashEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0bec470 _ZNSt3__120__shared_ptr_emplaceI13ObjLavaSplashNS_9allocatorIS1_EEED2Ev
// 0x0bec4a0 _ZNSt3__120__shared_ptr_emplaceI13ObjLavaSplashNS_9allocatorIS1_EEED0Ev
// 0x0bec4e0 _ZNSt3__120__shared_ptr_emplaceI13ObjLavaSplashNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0bec4f0 _ZNSt3__120__shared_ptr_emplaceI13ObjLavaSplashNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cadfb8 : Type_1cab3e8 {
    Type_1cadfb8();
    TYPE_INFO(Type_1cadfb8, Type_1cab3e8);
};

class Owner_0beb470;
struct ObjLavaSplash : Type_1cadfb8 {
    ObjLavaSplash();
    explicit ObjLavaSplash(const ActorInit& init);  // 0x0be9c30
    TYPE_INFO(ObjLavaSplash, Type_1cadfb8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjLavaSplash() override;
    char _b0[0x290];
    StateMachine<Owner_0beb470, 5> mStates;  // 0x340
    void update() { mStates.update(); }
    char _end[0x1b0 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjLavaSplash, ObjLavaSplash>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjLavaSplash::ObjLavaSplash() {}
DEFINE_REGISTER_SELF(ObjLavaSplash)
