// 0x0b54cd0 _Z11createActorIL9ActorKind473E11ObjFireballENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b54e00 _ZN12ActorFactory6createI11ObjFireballEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b552b0 _Z9makeActorI11ObjFireballENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b55810 _ZNK11ObjFireball6isTypeEPK8TypeInfo
// 0x0b55a00 _ZNK11ObjFireball8typeInfoEv
// 0x0b55a60 _ZN11ObjFireball12registerSelfEv
// 0x0b55d30 _Z6lockAsI11ObjFireball11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b55e90 _ZN10UpdateList3addI11ObjFireballEEvRKNSt3__110shared_ptrIT_EE
// 0x0b55ff0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjFireballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0b56060 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjFireballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0b560d0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjFireballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0b56130 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjFireballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0b56170 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjFireballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0b561d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjFireballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0b56230 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjFireballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0b56dd0 _ZNSt3__120__shared_ptr_emplaceI11ObjFireballNS_9allocatorIS1_EEED2Ev
// 0x0b56e00 _ZNSt3__120__shared_ptr_emplaceI11ObjFireballNS_9allocatorIS1_EEED0Ev
// 0x0b56e40 _ZNSt3__120__shared_ptr_emplaceI11ObjFireballNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b56e50 _ZNSt3__120__shared_ptr_emplaceI11ObjFireballNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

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

struct ObjFireball final : Type_1cadfb8 {
    ObjFireball();
    explicit ObjFireball(const ActorInit& init);
    TYPE_INFO(ObjFireball, Type_1cadfb8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjFireball() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x280];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjFireball, ObjFireball>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjFireball::ObjFireball() {}
DEFINE_REGISTER_SELF(ObjFireball)
