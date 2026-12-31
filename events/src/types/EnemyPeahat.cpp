// 0x056f280 _Z11createActorIL9ActorKind7E11EnemyPeahatENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x056f3c0 _ZN12ActorFactory6createI11EnemyPeahatEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x056f7f0 _ZNSt3__110shared_ptrI11EnemyPeahatED2Ev
// 0x056f850 _Z9makeActorI11EnemyPeahatENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x056f8f0 _ZNSt3__110shared_ptrI11EnemyPeahatE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0572540 _ZNK11EnemyPeahat6isTypeEPK8TypeInfo
// 0x0572590 _ZNK11EnemyPeahat8typeInfoEv
// 0x05725b0 _ZN11EnemyPeahat12registerSelfEv
// 0x05731e0 _Z6lockAsI11EnemyPeahat11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0573310 _ZN10UpdateList3addI11EnemyPeahatEEvRKNSt3__110shared_ptrIT_EE
// 0x0573420 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPeahatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0573440 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPeahatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0573480 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyPeahatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x05734e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyPeahatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0573520 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPeahatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0573530 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPeahatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0573560 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyPeahatEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x05737e0 _ZN11EnemyPeahat14staticTypeInfoEv
// 0x0573830 _ZNK15DerivedTypeInfoI12Type_1cb01b0E9isDerivedEPK8TypeInfo
// 0x0573880 _ZN12Type_1cb01b014staticTypeInfoEv
// 0x0573970 _ZN12Type_1cb01b09checkTypeEPK8TypeInfo
// 0x0578260 _ZNSt3__120__shared_ptr_emplaceI11EnemyPeahatNS_9allocatorIS1_EEED2Ev
// 0x0578290 _ZNSt3__120__shared_ptr_emplaceI11EnemyPeahatNS_9allocatorIS1_EEED0Ev
// 0x05782d0 _ZNSt3__120__shared_ptr_emplaceI11EnemyPeahatNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x05782e0 _ZNSt3__120__shared_ptr_emplaceI11EnemyPeahatNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb01c0 : Type_1cab400 {
    Type_1cb01c0();
    TYPE_INFO(Type_1cb01c0, Type_1cab400);
};

struct Type_1cb01b0 : Type_1cb01c0 {
    Type_1cb01b0() {}
    TYPE_INFO(Type_1cb01b0, Type_1cb01c0);
};

struct EnemyPeahat final : Type_1cb01b0 {
    EnemyPeahat();
    explicit EnemyPeahat(const ActorInit& init);  // 0x056fa20
    TYPE_INFO(EnemyPeahat, Type_1cb01b0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPeahat() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1450];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPeahat, EnemyPeahat>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPeahat::EnemyPeahat() {}
DEFINE_REGISTER_SELF(EnemyPeahat)
