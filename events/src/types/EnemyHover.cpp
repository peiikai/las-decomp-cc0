// 0x041ec40 _Z11createActorIL9ActorKind67E10EnemyHoverENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x041ed80 _ZN12ActorFactory6createI10EnemyHoverEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x041f1b0 _ZNSt3__110shared_ptrI10EnemyHoverED2Ev
// 0x041f210 _Z9makeActorI10EnemyHoverENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x041f2b0 _ZNSt3__110shared_ptrI10EnemyHoverE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0422670 _ZNK10EnemyHover6isTypeEPK8TypeInfo
// 0x04226c0 _ZNK10EnemyHover8typeInfoEv
// 0x04226e0 _ZN10EnemyHover12registerSelfEv
// 0x0422be0 _Z6lockAsI10EnemyHover11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0422d10 _ZN10UpdateList3addI10EnemyHoverEEvRKNSt3__110shared_ptrIT_EE
// 0x0422e20 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0422e40 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0422e80 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0422ee0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0422f20 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0422f30 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0422f60 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyHoverEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x04231f0 _ZN10EnemyHover14staticTypeInfoEv
// 0x0423240 _ZNK15DerivedTypeInfoI12Type_1caf828E9isDerivedEPK8TypeInfo
// 0x0423290 _ZN12Type_1caf82814staticTypeInfoEv
// 0x0423330 _ZN12Type_1caf8289checkTypeEPK8TypeInfo
// 0x0427e80 _ZNSt3__120__shared_ptr_emplaceI10EnemyHoverNS_9allocatorIS1_EEED2Ev
// 0x0427eb0 _ZNSt3__120__shared_ptr_emplaceI10EnemyHoverNS_9allocatorIS1_EEED0Ev
// 0x0427ef0 _ZNSt3__120__shared_ptr_emplaceI10EnemyHoverNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0427f00 _ZNSt3__120__shared_ptr_emplaceI10EnemyHoverNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf808 : Type_1cab400 {
    Type_1caf808();
    TYPE_INFO(Type_1caf808, Type_1cab400);
};

struct Type_1caf828 : Type_1caf808 {
    Type_1caf828() {}
    TYPE_INFO(Type_1caf828, Type_1caf808);
};

struct EnemyHover final : Type_1caf828 {
    EnemyHover();
    explicit EnemyHover(const ActorInit& init);  // 0x041f3e0
    TYPE_INFO(EnemyHover, Type_1caf828);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyHover() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1370];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyHover, EnemyHover>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyHover::EnemyHover() {}
DEFINE_REGISTER_SELF(EnemyHover)
