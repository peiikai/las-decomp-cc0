// 0x055aeb0 _Z11createActorIL9ActorKind44E11EnemyPakkunENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x055aff0 _ZN12ActorFactory6createI11EnemyPakkunEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x055b420 _ZNSt3__110shared_ptrI11EnemyPakkunED2Ev
// 0x055b480 _Z9makeActorI11EnemyPakkunENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x055b520 _ZNSt3__110shared_ptrI11EnemyPakkunE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x055da20 _ZNK11EnemyPakkun6isTypeEPK8TypeInfo
// 0x055da70 _ZNK11EnemyPakkun8typeInfoEv
// 0x055da90 _ZN11EnemyPakkun12registerSelfEv
// 0x055de50 _Z6lockAsI11EnemyPakkun11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x055df80 _ZN10UpdateList3addI11EnemyPakkunEEvRKNSt3__110shared_ptrIT_EE
// 0x055e090 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPakkunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x055e0b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPakkunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x055e0f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyPakkunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x055e150 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyPakkunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x055e190 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPakkunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x055e1a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPakkunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x055e1d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPakkunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x055e6e0 _ZN11EnemyPakkun14staticTypeInfoEv
// 0x055e730 _ZNK15DerivedTypeInfoI12Type_1cb0118E9isDerivedEPK8TypeInfo
// 0x055e780 _ZN12Type_1cb011814staticTypeInfoEv
// 0x055e820 _ZN12Type_1cb01189checkTypeEPK8TypeInfo
// 0x05654a0 _ZNSt3__120__shared_ptr_emplaceI11EnemyPakkunNS_9allocatorIS1_EEED2Ev
// 0x05654d0 _ZNSt3__120__shared_ptr_emplaceI11EnemyPakkunNS_9allocatorIS1_EEED0Ev
// 0x0565510 _ZNSt3__120__shared_ptr_emplaceI11EnemyPakkunNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0565520 _ZNSt3__120__shared_ptr_emplaceI11EnemyPakkunNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb00f8 : Type_1cab400 {
    Type_1cb00f8();
    TYPE_INFO(Type_1cb00f8, Type_1cab400);
};

struct Type_1cb0118 : Type_1cb00f8 {
    Type_1cb0118() {}
    TYPE_INFO(Type_1cb0118, Type_1cb00f8);
};

struct EnemyPakkun final : Type_1cb0118 {
    EnemyPakkun();
    explicit EnemyPakkun(const ActorInit& init);  // 0x055b650
    TYPE_INFO(EnemyPakkun, Type_1cb0118);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPakkun() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x15a0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPakkun, EnemyPakkun>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPakkun::EnemyPakkun() {}
DEFINE_REGISTER_SELF(EnemyPakkun)
