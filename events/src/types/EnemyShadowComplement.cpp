// 0x064fdf0 _Z11createActorIL9ActorKind594E21EnemyShadowComplementENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x064ff30 _ZN12ActorFactory6createI21EnemyShadowComplementEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0650360 _ZNSt3__110shared_ptrI21EnemyShadowComplementED2Ev
// 0x06503c0 _Z9makeActorI21EnemyShadowComplementENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0650460 _ZNSt3__110shared_ptrI21EnemyShadowComplementE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0654970 _ZNK21EnemyShadowComplement6isTypeEPK8TypeInfo
// 0x06549c0 _ZNK21EnemyShadowComplement8typeInfoEv
// 0x06549e0 _ZN21EnemyShadowComplement12registerSelfEv
// 0x0654fc0 _Z6lockAsI21EnemyShadowComplement11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0656d90 _ZN21EnemyShadowComplement14staticTypeInfoEv
// 0x0656de0 _ZNK15DerivedTypeInfoI12Type_1cb0d10E9isDerivedEPK8TypeInfo
// 0x0656e30 _ZN12Type_1cb0d1014staticTypeInfoEv
// 0x0656ed0 _ZN10UpdateList3addI21EnemyShadowComplementEEvRKNSt3__110shared_ptrIT_EE
// 0x0656fe0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyShadowComplementEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0657000 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyShadowComplementEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0657040 _ZNKSt3__110__function6__funcIZN10UpdateList3addI21EnemyShadowComplementEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x06570a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI21EnemyShadowComplementEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x06570e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyShadowComplementEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06570f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyShadowComplementEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0657120 _ZNSt3__110__function6__funcIZN10UpdateList3addI21EnemyShadowComplementEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x06572c0 _ZN12Type_1cb0d109checkTypeEPK8TypeInfo
// 0x06626f0 _ZNSt3__120__shared_ptr_emplaceI21EnemyShadowComplementNS_9allocatorIS1_EEED2Ev
// 0x0662720 _ZNSt3__120__shared_ptr_emplaceI21EnemyShadowComplementNS_9allocatorIS1_EEED0Ev
// 0x0662760 _ZNSt3__120__shared_ptr_emplaceI21EnemyShadowComplementNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0662770 _ZNSt3__120__shared_ptr_emplaceI21EnemyShadowComplementNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0cf0 : Type_1cab400 {
    Type_1cb0cf0();
    TYPE_INFO(Type_1cb0cf0, Type_1cab400);
};

struct Type_1cb0d10 : Type_1cb0cf0 {
    Type_1cb0d10() {}
    TYPE_INFO(Type_1cb0d10, Type_1cb0cf0);
};

struct EnemyShadowComplement final : Type_1cb0d10 {
    EnemyShadowComplement();
    explicit EnemyShadowComplement(const ActorInit& init);  // 0x0650590
    TYPE_INFO(EnemyShadowComplement, Type_1cb0d10);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyShadowComplement() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1350];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyShadowComplement, EnemyShadowComplement>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyShadowComplement::EnemyShadowComplement() {}
DEFINE_REGISTER_SELF(EnemyShadowComplement)
