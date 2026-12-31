// 0x0698d00 _Z11createActorIL9ActorKind107E14EnemyShadowZolENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0698e40 _ZN12ActorFactory6createI14EnemyShadowZolEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0699270 _ZNSt3__110shared_ptrI14EnemyShadowZolED2Ev
// 0x06992d0 _Z9makeActorI14EnemyShadowZolENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0699370 _ZNSt3__110shared_ptrI14EnemyShadowZolE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x069b5d0 _ZNK14EnemyShadowZol6isTypeEPK8TypeInfo
// 0x069b620 _ZNK14EnemyShadowZol8typeInfoEv
// 0x069b640 _ZN14EnemyShadowZol12registerSelfEv
// 0x069bf40 _Z6lockAsI14EnemyShadowZol11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x069c070 _ZN10UpdateList3addI14EnemyShadowZolEEvRKNSt3__110shared_ptrIT_EE
// 0x069c180 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyShadowZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x069c1a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyShadowZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x069c1e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyShadowZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x069c240 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyShadowZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x069c280 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyShadowZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x069c290 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyShadowZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x069c2c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyShadowZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x069c570 _ZN14EnemyShadowZol14staticTypeInfoEv
// 0x069c5c0 _ZNK15DerivedTypeInfoI12Type_1cb0e60E9isDerivedEPK8TypeInfo
// 0x069c610 _ZN12Type_1cb0e6014staticTypeInfoEv
// 0x069c6b0 _ZN12Type_1cb0e609checkTypeEPK8TypeInfo
// 0x06a3bb0 _ZNSt3__120__shared_ptr_emplaceI14EnemyShadowZolNS_9allocatorIS1_EEED2Ev
// 0x06a3be0 _ZNSt3__120__shared_ptr_emplaceI14EnemyShadowZolNS_9allocatorIS1_EEED0Ev
// 0x06a3c20 _ZNSt3__120__shared_ptr_emplaceI14EnemyShadowZolNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06a3c30 _ZNSt3__120__shared_ptr_emplaceI14EnemyShadowZolNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0e40 : Type_1cab400 {
    Type_1cb0e40();
    TYPE_INFO(Type_1cb0e40, Type_1cab400);
};

struct Type_1cb0e60 : Type_1cb0e40 {
    Type_1cb0e60() {}
    TYPE_INFO(Type_1cb0e60, Type_1cb0e40);
};

struct EnemyShadowZol final : Type_1cb0e60 {
    EnemyShadowZol();
    explicit EnemyShadowZol(const ActorInit& init);  // 0x06994a0
    TYPE_INFO(EnemyShadowZol, Type_1cb0e60);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyShadowZol() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1530];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyShadowZol, EnemyShadowZol>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyShadowZol::EnemyShadowZol() {}
DEFINE_REGISTER_SELF(EnemyShadowZol)
