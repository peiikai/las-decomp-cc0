// 0x067e9e0 _Z11createActorIL9ActorKind110E16EnemyShadowGanonENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x067eb20 _ZN12ActorFactory6createI16EnemyShadowGanonEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x067ef50 _ZNSt3__110shared_ptrI16EnemyShadowGanonED2Ev
// 0x067efb0 _Z9makeActorI16EnemyShadowGanonENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x067f050 _ZNSt3__110shared_ptrI16EnemyShadowGanonE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x06801e0 _ZNK16EnemyShadowGanon6isTypeEPK8TypeInfo
// 0x0680230 _ZNK16EnemyShadowGanon8typeInfoEv
// 0x0680250 _ZN16EnemyShadowGanon12registerSelfEv
// 0x0681430 _Z6lockAsI16EnemyShadowGanon11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0681560 _ZN10UpdateList3addI16EnemyShadowGanonEEvRKNSt3__110shared_ptrIT_EE
// 0x0681670 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowGanonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0681690 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowGanonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06816d0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowGanonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0681730 _ZNKSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowGanonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0681770 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowGanonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0681780 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowGanonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x06817b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI16EnemyShadowGanonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0683260 _ZN16EnemyShadowGanon14staticTypeInfoEv
// 0x06832b0 _ZNK15DerivedTypeInfoI12Type_1cb0dd0E9isDerivedEPK8TypeInfo
// 0x0683300 _ZN12Type_1cb0dd014staticTypeInfoEv
// 0x06833f0 _ZN12Type_1cb0dd09checkTypeEPK8TypeInfo
// 0x068c800 _ZNSt3__120__shared_ptr_emplaceI16EnemyShadowGanonNS_9allocatorIS1_EEED2Ev
// 0x068c830 _ZNSt3__120__shared_ptr_emplaceI16EnemyShadowGanonNS_9allocatorIS1_EEED0Ev
// 0x068c870 _ZNSt3__120__shared_ptr_emplaceI16EnemyShadowGanonNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x068c880 _ZNSt3__120__shared_ptr_emplaceI16EnemyShadowGanonNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0de0 : Type_1cab400 {
    Type_1cb0de0();
    TYPE_INFO(Type_1cb0de0, Type_1cab400);
};

struct Type_1cb0dd0 : Type_1cb0de0 {
    Type_1cb0dd0() {}
    TYPE_INFO(Type_1cb0dd0, Type_1cb0de0);
};

struct EnemyShadowGanon final : Type_1cb0dd0 {
    EnemyShadowGanon();
    explicit EnemyShadowGanon(const ActorInit& init);  // 0x067f180
    TYPE_INFO(EnemyShadowGanon, Type_1cb0dd0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyShadowGanon() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1360];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyShadowGanon, EnemyShadowGanon>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyShadowGanon::EnemyShadowGanon() {}
DEFINE_REGISTER_SELF(EnemyShadowGanon)
