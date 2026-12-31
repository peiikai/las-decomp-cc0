// 0x068c890 _Z11createActorIL9ActorKind111E18EnemyShadowLanmolaENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x068c9d0 _ZN12ActorFactory6createI18EnemyShadowLanmolaEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x068ce00 _ZNSt3__110shared_ptrI18EnemyShadowLanmolaED2Ev
// 0x068ce60 _Z9makeActorI18EnemyShadowLanmolaENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x068cf00 _ZNSt3__110shared_ptrI18EnemyShadowLanmolaE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x068e400 _ZNK18EnemyShadowLanmola6isTypeEPK8TypeInfo
// 0x068e450 _ZNK18EnemyShadowLanmola8typeInfoEv
// 0x068e470 _ZN18EnemyShadowLanmola12registerSelfEv
// 0x068f5f0 _Z6lockAsI18EnemyShadowLanmola11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x068f720 _ZN10UpdateList3addI18EnemyShadowLanmolaEEvRKNSt3__110shared_ptrIT_EE
// 0x068f830 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x068f850 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x068f890 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x068f8f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x068f930 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x068f940 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x068f970 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowLanmolaEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0690ca0 _ZN18EnemyShadowLanmola14staticTypeInfoEv
// 0x0690cf0 _ZNK15DerivedTypeInfoI12Type_1cb0e10E9isDerivedEPK8TypeInfo
// 0x0690d40 _ZN12Type_1cb0e1014staticTypeInfoEv
// 0x0690e30 _ZN12Type_1cb0e109checkTypeEPK8TypeInfo
// 0x0698c40 _ZNSt3__120__shared_ptr_emplaceI18EnemyShadowLanmolaNS_9allocatorIS1_EEED2Ev
// 0x0698c70 _ZNSt3__120__shared_ptr_emplaceI18EnemyShadowLanmolaNS_9allocatorIS1_EEED0Ev
// 0x0698cb0 _ZNSt3__120__shared_ptr_emplaceI18EnemyShadowLanmolaNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0698cc0 _ZNSt3__120__shared_ptr_emplaceI18EnemyShadowLanmolaNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0e20 : Type_1cab400 {
    Type_1cb0e20();
    TYPE_INFO(Type_1cb0e20, Type_1cab400);
};

struct Type_1cb0e10 : Type_1cb0e20 {
    Type_1cb0e10() {}
    TYPE_INFO(Type_1cb0e10, Type_1cb0e20);
};

struct EnemyShadowLanmola final : Type_1cb0e10 {
    EnemyShadowLanmola();
    explicit EnemyShadowLanmola(const ActorInit& init);  // 0x068d030
    TYPE_INFO(EnemyShadowLanmola, Type_1cb0e10);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyShadowLanmola() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1bf0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyShadowLanmola, EnemyShadowLanmola>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyShadowLanmola::EnemyShadowLanmola() {}
DEFINE_REGISTER_SELF(EnemyShadowLanmola)
