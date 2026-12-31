// 0x02078e0 _ZNSt3__110shared_ptrI17ObjBossblinWeaponED2Ev
// 0x0207e60 _ZN17ObjBossblinWeapon14staticTypeInfoEv
// 0x0a9ec40 _Z11createActorIL9ActorKind470E17ObjBossblinWeaponENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a9ed80 _ZN12ActorFactory6createI17ObjBossblinWeaponEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a9f1b0 _Z9makeActorI17ObjBossblinWeaponENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a9f850 _ZNK17ObjBossblinWeapon6isTypeEPK8TypeInfo
// 0x0a9f9d0 _ZNK17ObjBossblinWeapon8typeInfoEv
// 0x0a9f9f0 _ZN17ObjBossblinWeapon12registerSelfEv
// 0x0a9fee0 _Z6lockAsI17ObjBossblinWeapon11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0aa0010 _ZN10UpdateList3addI17ObjBossblinWeaponEEvRKNSt3__110shared_ptrIT_EE
// 0x0aa0120 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBossblinWeaponEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0aa0140 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBossblinWeaponEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0aa0180 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17ObjBossblinWeaponEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0aa01e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17ObjBossblinWeaponEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0aa0220 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBossblinWeaponEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0aa0230 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBossblinWeaponEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0aa0260 _ZNSt3__110__function6__funcIZN10UpdateList3addI17ObjBossblinWeaponEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0aa0390 _ZNSt3__120__shared_ptr_emplaceI17ObjBossblinWeaponNS_9allocatorIS1_EEED2Ev
// 0x0aa03c0 _ZNSt3__120__shared_ptr_emplaceI17ObjBossblinWeaponNS_9allocatorIS1_EEED0Ev
// 0x0aa0400 _ZNSt3__120__shared_ptr_emplaceI17ObjBossblinWeaponNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0aa0410 _ZNSt3__120__shared_ptr_emplaceI17ObjBossblinWeaponNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cae6a0 : Type_1cab3e8 {
    Type_1cae6a0();
    TYPE_INFO(Type_1cae6a0, Type_1cab3e8);
};

struct ObjBossblinWeapon final : Type_1cae6a0 {
    ObjBossblinWeapon();
    explicit ObjBossblinWeapon(const ActorInit& init);
    TYPE_INFO(ObjBossblinWeapon, Type_1cae6a0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjBossblinWeapon() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x260];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBossblinWeapon, ObjBossblinWeapon>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBossblinWeapon::ObjBossblinWeapon() {}
DEFINE_REGISTER_SELF(ObjBossblinWeapon)
