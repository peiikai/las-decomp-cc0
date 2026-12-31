// 0x06367f0 _Z11createActorIL9ActorKind3E14EnemySeaUrchinENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0636930 _ZN12ActorFactory6createI14EnemySeaUrchinEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0636d60 _ZNSt3__110shared_ptrI14EnemySeaUrchinED2Ev
// 0x0636dc0 _Z9makeActorI14EnemySeaUrchinENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0636e60 _ZNSt3__110shared_ptrI14EnemySeaUrchinE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0638520 _ZNK14EnemySeaUrchin6isTypeEPK8TypeInfo
// 0x0638570 _ZNK14EnemySeaUrchin8typeInfoEv
// 0x0638590 _ZN14EnemySeaUrchin12registerSelfEv
// 0x0639600 _Z6lockAsI14EnemySeaUrchin11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0639730 _ZN10UpdateList3addI14EnemySeaUrchinEEvRKNSt3__110shared_ptrIT_EE
// 0x0639840 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemySeaUrchinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0639860 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemySeaUrchinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06398a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemySeaUrchinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0639900 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemySeaUrchinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0639940 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemySeaUrchinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0639950 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemySeaUrchinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0639980 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemySeaUrchinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x063a5d0 _ZN14EnemySeaUrchin14staticTypeInfoEv
// 0x063a620 _ZNK15DerivedTypeInfoI12Type_1cb0ad8E9isDerivedEPK8TypeInfo
// 0x063a670 _ZN12Type_1cb0ad814staticTypeInfoEv
// 0x063a760 _ZN12Type_1cb0ad89checkTypeEPK8TypeInfo
// 0x0643540 _ZNSt3__120__shared_ptr_emplaceI14EnemySeaUrchinNS_9allocatorIS1_EEED2Ev
// 0x0643570 _ZNSt3__120__shared_ptr_emplaceI14EnemySeaUrchinNS_9allocatorIS1_EEED0Ev
// 0x06435b0 _ZNSt3__120__shared_ptr_emplaceI14EnemySeaUrchinNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06435c0 _ZNSt3__120__shared_ptr_emplaceI14EnemySeaUrchinNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0ae8 : Type_1cab400 {
    Type_1cb0ae8();
    TYPE_INFO(Type_1cb0ae8, Type_1cab400);
};

struct Type_1cb0ad8 : Type_1cb0ae8 {
    Type_1cb0ad8() {}
    TYPE_INFO(Type_1cb0ad8, Type_1cb0ae8);
};

struct EnemySeaUrchin final : Type_1cb0ad8 {
    EnemySeaUrchin();
    explicit EnemySeaUrchin(const ActorInit& init);  // 0x0636f90
    TYPE_INFO(EnemySeaUrchin, Type_1cb0ad8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemySeaUrchin() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x13d0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemySeaUrchin, EnemySeaUrchin>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemySeaUrchin::EnemySeaUrchin() {}
DEFINE_REGISTER_SELF(EnemySeaUrchin)
