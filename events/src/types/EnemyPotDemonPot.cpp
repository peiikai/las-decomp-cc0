// 0x05df0b0 _ZNSt3__110shared_ptrI16EnemyPotDemonPotED2Ev
// 0x05dfbc0 _ZN16EnemyPotDemonPot14staticTypeInfoEv
// 0x05dfc10 _ZNK15DerivedTypeInfoI12Type_1cb07b0E9isDerivedEPK8TypeInfo
// 0x05dfc60 _ZN12Type_1cb07b014staticTypeInfoEv
// 0x05fade0 _Z11createActorIL9ActorKind185E16EnemyPotDemonPotENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x05faf20 _ZN12ActorFactory6createI16EnemyPotDemonPotEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x05fb350 _Z9makeActorI16EnemyPotDemonPotENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x05fb3f0 _ZNSt3__110shared_ptrI16EnemyPotDemonPotE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x05fda10 _ZNK16EnemyPotDemonPot6isTypeEPK8TypeInfo
// 0x05fda60 _ZNK16EnemyPotDemonPot8typeInfoEv
// 0x05fda80 _ZN16EnemyPotDemonPot12registerSelfEv
// 0x05ff1b0 _Z6lockAsI16EnemyPotDemonPot11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05ff2e0 _ZN10UpdateList3addI16EnemyPotDemonPotEEvRKNSt3__110shared_ptrIT_EE
// 0x05ff3f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyPotDemonPotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x05ff410 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyPotDemonPotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x05ff450 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyPotDemonPotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x05ff4b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyPotDemonPotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x05ff4f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyPotDemonPotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x05ff500 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyPotDemonPotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x05ff530 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyPotDemonPotEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x05ff7c0 _ZN12Type_1cb07b09checkTypeEPK8TypeInfo
// 0x060b8c0 _ZNSt3__120__shared_ptr_emplaceI16EnemyPotDemonPotNS_9allocatorIS1_EEED2Ev
// 0x060b8f0 _ZNSt3__120__shared_ptr_emplaceI16EnemyPotDemonPotNS_9allocatorIS1_EEED0Ev
// 0x060b930 _ZNSt3__120__shared_ptr_emplaceI16EnemyPotDemonPotNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x060b940 _ZNSt3__120__shared_ptr_emplaceI16EnemyPotDemonPotNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb07c0 : Type_1cab400 {
    Type_1cb07c0();
    TYPE_INFO(Type_1cb07c0, Type_1cab400);
};

struct Type_1cb07b0 : Type_1cb07c0 {
    Type_1cb07b0() {}
    TYPE_INFO(Type_1cb07b0, Type_1cb07c0);
};

struct EnemyPotDemonPot final : Type_1cb07b0 {
    EnemyPotDemonPot();
    explicit EnemyPotDemonPot(const ActorInit& init);  // 0x05fb520
    TYPE_INFO(EnemyPotDemonPot, Type_1cb07b0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPotDemonPot() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x15b0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPotDemonPot, EnemyPotDemonPot>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPotDemonPot::EnemyPotDemonPot() {}
DEFINE_REGISTER_SELF(EnemyPotDemonPot)
