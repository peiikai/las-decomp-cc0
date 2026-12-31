// 0x0b63e30 _Z11createActorIL9ActorKind557E15ObjFishingGessoENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b63f70 _ZN12ActorFactory6createI15ObjFishingGessoEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b643a0 _ZNSt3__110shared_ptrI15ObjFishingGessoED2Ev
// 0x0b64400 _Z9makeActorI15ObjFishingGessoENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b64a90 _ZNK15ObjFishingGesso6isTypeEPK8TypeInfo
// 0x0b64aa0 _ZNK15ObjFishingGesso8typeInfoEv
// 0x0b64ac0 _ZN15ObjFishingGesso12registerSelfEv
// 0x0b67d20 _Z6lockAsI15ObjFishingGesso11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b67e50 _ZN10UpdateList3addI15ObjFishingGessoEEvRKNSt3__110shared_ptrIT_EE
// 0x0b67f60 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFishingGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0b67f80 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFishingGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0b67fc0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15ObjFishingGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0b68020 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15ObjFishingGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0b68060 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFishingGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0b68070 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFishingGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0b680a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFishingGessoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0b680e0 _ZN15ObjFishingGesso14staticTypeInfoEv
// 0x0b68180 _ZN15ObjFishingGesso9checkTypeEPK8TypeInfo
// 0x0b68c60 _ZNSt3__120__shared_ptr_emplaceI15ObjFishingGessoNS_9allocatorIS1_EEED2Ev
// 0x0b68c90 _ZNSt3__120__shared_ptr_emplaceI15ObjFishingGessoNS_9allocatorIS1_EEED0Ev
// 0x0b68cd0 _ZNSt3__120__shared_ptr_emplaceI15ObjFishingGessoNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b68ce0 _ZNSt3__120__shared_ptr_emplaceI15ObjFishingGessoNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Middle_1cab3e8 : Type_1cab3e8 {};

struct ObjSmallFish : Middle_1cab3e8 {
    ObjSmallFish();
    TYPE_INFO(ObjSmallFish, Middle_1cab3e8);
};

struct ObjFishingGesso final : ObjSmallFish {
    ObjFishingGesso();
    explicit ObjFishingGesso(const ActorInit& init);
    TYPE_INFO(ObjFishingGesso, ObjSmallFish);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjFishingGesso() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0xa50];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjFishingGesso, ObjFishingGesso>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjFishingGesso::ObjFishingGesso() {}
DEFINE_REGISTER_SELF(ObjFishingGesso)
