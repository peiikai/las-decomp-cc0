// 0x018f590 _ZNSt3__110shared_ptrI13EnemyMiniglerED2Ev
// 0x018ff80 _ZN13EnemyMinigler14staticTypeInfoEv
// 0x018ffd0 _ZNK15DerivedTypeInfoI12Type_1cae220E9isDerivedEPK8TypeInfo
// 0x0190020 _ZN12Type_1cae22014staticTypeInfoEv
// 0x0506090 _Z11createActorIL9ActorKind70E13EnemyMiniglerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x05061d0 _ZN12ActorFactory6createI13EnemyMiniglerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0506600 _Z9makeActorI13EnemyMiniglerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x05066a0 _ZNSt3__110shared_ptrI13EnemyMiniglerE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0508a20 _ZNK13EnemyMinigler6isTypeEPK8TypeInfo
// 0x0508a70 _ZNK13EnemyMinigler8typeInfoEv
// 0x0508a90 _ZN13EnemyMinigler12registerSelfEv
// 0x0508fc0 _Z6lockAsI13EnemyMinigler11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05090f0 _ZN10UpdateList3addI13EnemyMiniglerEEvRKNSt3__110shared_ptrIT_EE
// 0x0509200 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyMiniglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0509220 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyMiniglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0509260 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyMiniglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x05092c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyMiniglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0509300 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyMiniglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0509310 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyMiniglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0509340 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyMiniglerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x05098a0 _ZN12Type_1cae2209checkTypeEPK8TypeInfo
// 0x0511c80 _ZNSt3__120__shared_ptr_emplaceI13EnemyMiniglerNS_9allocatorIS1_EEED2Ev
// 0x0511cb0 _ZNSt3__120__shared_ptr_emplaceI13EnemyMiniglerNS_9allocatorIS1_EEED0Ev
// 0x0511cf0 _ZNSt3__120__shared_ptr_emplaceI13EnemyMiniglerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0511d00 _ZNSt3__120__shared_ptr_emplaceI13EnemyMiniglerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae230 : Type_1cab400 {
    Type_1cae230();
    TYPE_INFO(Type_1cae230, Type_1cab400);
};

struct Type_1cae220 : Type_1cae230 {
    Type_1cae220() {}
    TYPE_INFO(Type_1cae220, Type_1cae230);
};

struct EnemyMinigler final : Type_1cae220 {
    EnemyMinigler();
    explicit EnemyMinigler(const ActorInit& init);  // 0x05067d0
    TYPE_INFO(EnemyMinigler, Type_1cae220);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyMinigler() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1480];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyMinigler, EnemyMinigler>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyMinigler::EnemyMinigler() {}
DEFINE_REGISTER_SELF(EnemyMinigler)
