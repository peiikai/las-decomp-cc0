// 0x0b1f720 _ZN15ObjFaceLampFire14staticTypeInfoEv
// 0x0b1f770 _ZNSt3__110shared_ptrI15ObjFaceLampFireED2Ev
// 0x0b4a770 _Z11createActorIL9ActorKind474E15ObjFaceLampFireENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b4a8b0 _ZN12ActorFactory6createI15ObjFaceLampFireEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b4ace0 _Z9makeActorI15ObjFaceLampFireENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b4b290 _ZNK15ObjFaceLampFire6isTypeEPK8TypeInfo
// 0x0b4b410 _ZNK15ObjFaceLampFire8typeInfoEv
// 0x0b4b430 _ZN15ObjFaceLampFire12registerSelfEv
// 0x0b4b6a0 _Z6lockAsI15ObjFaceLampFire11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b4b7d0 _ZN10UpdateList3addI15ObjFaceLampFireEEvRKNSt3__110shared_ptrIT_EE
// 0x0b4b8e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFaceLampFireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0b4b900 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFaceLampFireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0b4b940 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15ObjFaceLampFireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0b4b9a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15ObjFaceLampFireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0b4b9e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFaceLampFireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0b4b9f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFaceLampFireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0b4ba20 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjFaceLampFireEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0b4c310 _ZNSt3__120__shared_ptr_emplaceI15ObjFaceLampFireNS_9allocatorIS1_EEED2Ev
// 0x0b4c340 _ZNSt3__120__shared_ptr_emplaceI15ObjFaceLampFireNS_9allocatorIS1_EEED0Ev
// 0x0b4c380 _ZNSt3__120__shared_ptr_emplaceI15ObjFaceLampFireNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b4c390 _ZNSt3__120__shared_ptr_emplaceI15ObjFaceLampFireNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct ObjFaceLampFire final : Type_1cadfb8 {
    ObjFaceLampFire();
    explicit ObjFaceLampFire(const ActorInit& init);
    TYPE_INFO(ObjFaceLampFire, Type_1cadfb8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjFaceLampFire() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x280];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjFaceLampFire, ObjFaceLampFire>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjFaceLampFire::ObjFaceLampFire() {}
DEFINE_REGISTER_SELF(ObjFaceLampFire)
