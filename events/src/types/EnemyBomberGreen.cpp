// 0x01b9e60 _Z11createActorIL9ActorKind50E16EnemyBomberGreenENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x01b9fa0 _ZN12ActorFactory6createI16EnemyBomberGreenEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x01ba3d0 _ZNSt3__110shared_ptrI16EnemyBomberGreenED2Ev
// 0x01ba430 _Z9makeActorI16EnemyBomberGreenENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x01ba4d0 _ZNSt3__110shared_ptrI16EnemyBomberGreenE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x01be590 _ZNK16EnemyBomberGreen6isTypeEPK8TypeInfo
// 0x01be5e0 _ZNK16EnemyBomberGreen8typeInfoEv
// 0x01be600 _ZN16EnemyBomberGreen12registerSelfEv
// 0x01bfe20 _Z6lockAsI16EnemyBomberGreen11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01bff50 _ZN10UpdateList3addI16EnemyBomberGreenEEvRKNSt3__110shared_ptrIT_EE
// 0x01c0060 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyBomberGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x01c0080 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyBomberGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x01c00c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyBomberGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x01c0120 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyBomberGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x01c0160 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyBomberGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x01c0170 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyBomberGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x01c01a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyBomberGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x01c0b60 _ZN16EnemyBomberGreen14staticTypeInfoEv
// 0x01c0bb0 _ZNK15DerivedTypeInfoI12Type_1cae378E9isDerivedEPK8TypeInfo
// 0x01c0c00 _ZN12Type_1cae37814staticTypeInfoEv
// 0x01c0cf0 _ZN12Type_1cae3789checkTypeEPK8TypeInfo
// 0x01c6800 _ZNSt3__120__shared_ptr_emplaceI16EnemyBomberGreenNS_9allocatorIS1_EEED2Ev
// 0x01c6830 _ZNSt3__120__shared_ptr_emplaceI16EnemyBomberGreenNS_9allocatorIS1_EEED0Ev
// 0x01c6870 _ZNSt3__120__shared_ptr_emplaceI16EnemyBomberGreenNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x01c6880 _ZNSt3__120__shared_ptr_emplaceI16EnemyBomberGreenNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae388 : Type_1cab400 {
    Type_1cae388();
    TYPE_INFO(Type_1cae388, Type_1cab400);
};

struct Type_1cae378 : Type_1cae388 {
    Type_1cae378() {}
    TYPE_INFO(Type_1cae378, Type_1cae388);
};

struct EnemyBomberGreen final : Type_1cae378 {
    EnemyBomberGreen();
    explicit EnemyBomberGreen(const ActorInit& init);  // 0x01ba600
    TYPE_INFO(EnemyBomberGreen, Type_1cae378);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyBomberGreen() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x14b0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyBomberGreen, EnemyBomberGreen>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyBomberGreen::EnemyBomberGreen() {}
DEFINE_REGISTER_SELF(EnemyBomberGreen)
