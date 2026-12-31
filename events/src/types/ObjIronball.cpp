// 0x08316a0 _ZNSt3__110shared_ptrI11ObjIronballED2Ev
// 0x085f5d0 _ZN11ObjIronball14staticTypeInfoEv
// 0x0bc8680 _Z11createActorIL9ActorKind267E11ObjIronballENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0bc87c0 _ZN12ActorFactory6createI11ObjIronballEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0bc8bf0 _Z9makeActorI11ObjIronballENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0bc8c90 _ZNSt3__110shared_ptrI11ObjIronballE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0bcab10 _ZNK11ObjIronball6isTypeEPK8TypeInfo
// 0x0bcac40 _ZNK11ObjIronball8typeInfoEv
// 0x0bcac60 _ZN11ObjIronball12registerSelfEv
// 0x0bcbb00 _Z6lockAsI11ObjIronball11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bcc080 _ZN10UpdateList3addI11ObjIronballEEvRKNSt3__110shared_ptrIT_EE
// 0x0bcc190 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIronballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0bcc1b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIronballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0bcc1f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjIronballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0bcc250 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjIronballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0bcc290 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIronballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0bcc2a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIronballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0bcc2d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjIronballEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0bd1010 _ZNSt3__120__shared_ptr_emplaceI11ObjIronballNS_9allocatorIS1_EEED2Ev
// 0x0bd1040 _ZNSt3__120__shared_ptr_emplaceI11ObjIronballNS_9allocatorIS1_EEED0Ev
// 0x0bd1080 _ZNSt3__120__shared_ptr_emplaceI11ObjIronballNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0bd1090 _ZNSt3__120__shared_ptr_emplaceI11ObjIronballNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjIronball final : Type_1cab3e8 {
    ObjIronball();
    explicit ObjIronball(const ActorInit& init);  // 0x0bc8dc0
    TYPE_INFO(ObjIronball, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjIronball() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x430];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjIronball, ObjIronball>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjIronball::ObjIronball() {}
DEFINE_REGISTER_SELF(ObjIronball)
