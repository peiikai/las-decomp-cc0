// 0x06175d0 _Z11createActorIL9ActorKind81E9EnemyRolaENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0617710 _ZN12ActorFactory6createI9EnemyRolaEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0617b40 _ZNSt3__110shared_ptrI9EnemyRolaED2Ev
// 0x0617ba0 _Z9makeActorI9EnemyRolaENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0617c40 _ZNSt3__110shared_ptrI9EnemyRolaE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x061e360 _ZNK9EnemyRola6isTypeEPK8TypeInfo
// 0x061e3b0 _ZNK9EnemyRola8typeInfoEv
// 0x061e3d0 _ZN9EnemyRola12registerSelfEv
// 0x0620240 _ZN9EnemyRola14staticTypeInfoEv
// 0x0620290 _ZNK15DerivedTypeInfoI12Type_1cb0970E9isDerivedEPK8TypeInfo
// 0x06202e0 _ZN12Type_1cb097014staticTypeInfoEv
// 0x0620380 _ZN10UpdateList3addI9EnemyRolaEEvRKNSt3__110shared_ptrIT_EE
// 0x0620490 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x06204b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06204f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9EnemyRolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0620550 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9EnemyRolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0620590 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06205a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x06205d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0620b80 _ZN12Type_1cb09709checkTypeEPK8TypeInfo
// 0x062c8b0 _ZNSt3__120__shared_ptr_emplaceI9EnemyRolaNS_9allocatorIS1_EEED2Ev
// 0x062c8e0 _ZNSt3__120__shared_ptr_emplaceI9EnemyRolaNS_9allocatorIS1_EEED0Ev
// 0x062c920 _ZNSt3__120__shared_ptr_emplaceI9EnemyRolaNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x062c930 _ZNSt3__120__shared_ptr_emplaceI9EnemyRolaNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cb0950 : Type_1cab400 {
    Type_1cb0950();
    TYPE_INFO(Type_1cb0950, Type_1cab400);
};

struct Type_1cb0970 : Type_1cb0950 {
    Type_1cb0970() {}
    TYPE_INFO(Type_1cb0970, Type_1cb0950);
};

struct EnemyRola final : Type_1cb0970 {
    EnemyRola();
    explicit EnemyRola(const ActorInit& init);  // 0x0617d70
    TYPE_INFO(EnemyRola, Type_1cb0970);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyRola() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1630];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyRola, EnemyRola>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyRola::EnemyRola() {}
DEFINE_REGISTER_SELF(EnemyRola)
