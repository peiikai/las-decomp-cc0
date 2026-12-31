// 0x01dc680 _Z11createActorIL9ActorKind72E15EnemyBonePutterENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x01dc7c0 _ZN12ActorFactory6createI15EnemyBonePutterEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x01dcbf0 _ZNSt3__110shared_ptrI15EnemyBonePutterED2Ev
// 0x01dcc50 _Z9makeActorI15EnemyBonePutterENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x01dccf0 _ZNSt3__110shared_ptrI15EnemyBonePutterE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x01df6b0 _ZNK15EnemyBonePutter6isTypeEPK8TypeInfo
// 0x01df700 _ZNK15EnemyBonePutter8typeInfoEv
// 0x01df720 _ZN15EnemyBonePutter12registerSelfEv
// 0x01e1bc0 _Z6lockAsI15EnemyBonePutter11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01e1d50 _ZN15EnemyBonePutter14staticTypeInfoEv
// 0x01e1da0 _ZNK15DerivedTypeInfoI12Type_1cae5b0E9isDerivedEPK8TypeInfo
// 0x01e1df0 _ZN12Type_1cae5b014staticTypeInfoEv
// 0x01e21e0 _ZN10UpdateList3addI15EnemyBonePutterEEvRKNSt3__110shared_ptrIT_EE
// 0x01e22f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyBonePutterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x01e2310 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyBonePutterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x01e2350 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15EnemyBonePutterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x01e23b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15EnemyBonePutterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x01e23f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyBonePutterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x01e2400 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyBonePutterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x01e2430 _ZNSt3__110__function6__funcIZN10UpdateList3addI15EnemyBonePutterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x01e2a00 _ZN12Type_1cae5b09checkTypeEPK8TypeInfo
// 0x01e8980 _ZNSt3__120__shared_ptr_emplaceI15EnemyBonePutterNS_9allocatorIS1_EEED2Ev
// 0x01e89b0 _ZNSt3__120__shared_ptr_emplaceI15EnemyBonePutterNS_9allocatorIS1_EEED0Ev
// 0x01e89f0 _ZNSt3__120__shared_ptr_emplaceI15EnemyBonePutterNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x01e8a00 _ZNSt3__120__shared_ptr_emplaceI15EnemyBonePutterNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae5c0 : Type_1cab400 {
    Type_1cae5c0();
    TYPE_INFO(Type_1cae5c0, Type_1cab400);
};

struct Type_1cae5b0 : Type_1cae5c0 {
    Type_1cae5b0() {}
    TYPE_INFO(Type_1cae5b0, Type_1cae5c0);
};

struct EnemyBonePutter final : Type_1cae5b0 {
    EnemyBonePutter();
    explicit EnemyBonePutter(const ActorInit& init);  // 0x01dce20
    TYPE_INFO(EnemyBonePutter, Type_1cae5b0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyBonePutter() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x13b0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyBonePutter, EnemyBonePutter>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyBonePutter::EnemyBonePutter() {}
DEFINE_REGISTER_SELF(EnemyBonePutter)
