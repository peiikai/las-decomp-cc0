// 0x0662aa0 _Z11createActorIL9ActorKind112E16EnemyShadowDethIENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0662be0 _ZN12ActorFactory6createI16EnemyShadowDethIEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0663010 _ZNSt3__110shared_ptrI16EnemyShadowDethIED2Ev
// 0x0663070 _Z9makeActorI16EnemyShadowDethIENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0663110 _ZNSt3__110shared_ptrI16EnemyShadowDethIE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0667ab0 _ZNK16EnemyShadowDethI6isTypeEPK8TypeInfo
// 0x0667b00 _ZNK16EnemyShadowDethI8typeInfoEv
// 0x0667b20 _ZN16EnemyShadowDethI12registerSelfEv
// 0x06682a0 _Z6lockAsI16EnemyShadowDethI11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06683d0 _ZN10UpdateList3addI16EnemyShadowDethIEEvRKNSt3__110shared_ptrIT_EE
// 0x06684e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowDethIEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0668500 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowDethIEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0668540 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowDethIEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x06685a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowDethIEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x06685e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowDethIEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06685f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowDethIEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0668620 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowDethIEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0668790 _ZN16EnemyShadowDethI14staticTypeInfoEv
// 0x06687e0 _ZNK15DerivedTypeInfoI12Type_1cb0d90E9isDerivedEPK8TypeInfo
// 0x0668830 _ZN12Type_1cb0d9014staticTypeInfoEv
// 0x06688d0 _ZN12Type_1cb0d909checkTypeEPK8TypeInfo
// 0x067e880 _ZNSt3__120__shared_ptr_emplaceI16EnemyShadowDethINS_9allocatorIS1_EEED2Ev
// 0x067e8b0 _ZNSt3__120__shared_ptr_emplaceI16EnemyShadowDethINS_9allocatorIS1_EEED0Ev
// 0x067e8f0 _ZNSt3__120__shared_ptr_emplaceI16EnemyShadowDethINS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x067e900 _ZNSt3__120__shared_ptr_emplaceI16EnemyShadowDethINS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0d70 : Type_1cab400 {
    Type_1cb0d70();
    TYPE_INFO(Type_1cb0d70, Type_1cab400);
};

struct Type_1cb0d90 : Type_1cb0d70 {
    Type_1cb0d90() {}
    TYPE_INFO(Type_1cb0d90, Type_1cb0d70);
};

struct EnemyShadowDethI final : Type_1cb0d90 {
    EnemyShadowDethI();
    explicit EnemyShadowDethI(const ActorInit& init);  // 0x0663240
    TYPE_INFO(EnemyShadowDethI, Type_1cb0d90);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyShadowDethI() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1370];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyShadowDethI, EnemyShadowDethI>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyShadowDethI::EnemyShadowDethI() {}
DEFINE_REGISTER_SELF(EnemyShadowDethI)
