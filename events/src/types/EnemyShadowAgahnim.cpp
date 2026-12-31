// 0x06435d0 _Z11createActorIL9ActorKind108E18EnemyShadowAgahnimENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0643710 _ZN12ActorFactory6createI18EnemyShadowAgahnimEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0643b40 _ZNSt3__110shared_ptrI18EnemyShadowAgahnimED2Ev
// 0x0643ba0 _Z9makeActorI18EnemyShadowAgahnimENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0643c40 _ZNSt3__110shared_ptrI18EnemyShadowAgahnimE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0644e40 _ZNK18EnemyShadowAgahnim6isTypeEPK8TypeInfo
// 0x0644e90 _ZNK18EnemyShadowAgahnim8typeInfoEv
// 0x0644eb0 _ZN18EnemyShadowAgahnim12registerSelfEv
// 0x0645b50 _Z6lockAsI18EnemyShadowAgahnim11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0645c80 _ZN10UpdateList3addI18EnemyShadowAgahnimEEvRKNSt3__110shared_ptrIT_EE
// 0x0645d90 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowAgahnimEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0645db0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowAgahnimEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0645df0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowAgahnimEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0645e50 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowAgahnimEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0645e90 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowAgahnimEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0645ea0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowAgahnimEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0645ed0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyShadowAgahnimEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x06460f0 _ZN18EnemyShadowAgahnim14staticTypeInfoEv
// 0x0646140 _ZNK15DerivedTypeInfoI12Type_1cb0b18E9isDerivedEPK8TypeInfo
// 0x0646190 _ZN12Type_1cb0b1814staticTypeInfoEv
// 0x0646280 _ZN12Type_1cb0b189checkTypeEPK8TypeInfo
// 0x064fbc0 _ZNSt3__120__shared_ptr_emplaceI18EnemyShadowAgahnimNS_9allocatorIS1_EEED2Ev
// 0x064fbf0 _ZNSt3__120__shared_ptr_emplaceI18EnemyShadowAgahnimNS_9allocatorIS1_EEED0Ev
// 0x064fc30 _ZNSt3__120__shared_ptr_emplaceI18EnemyShadowAgahnimNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x064fc40 _ZNSt3__120__shared_ptr_emplaceI18EnemyShadowAgahnimNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0b28 : Type_1cab400 {
    Type_1cb0b28();
    TYPE_INFO(Type_1cb0b28, Type_1cab400);
};

struct Type_1cb0b18 : Type_1cb0b28 {
    Type_1cb0b18() {}
    TYPE_INFO(Type_1cb0b18, Type_1cb0b28);
};

struct EnemyShadowAgahnim final : Type_1cb0b18 {
    EnemyShadowAgahnim();
    explicit EnemyShadowAgahnim(const ActorInit& init);  // 0x0643d70
    TYPE_INFO(EnemyShadowAgahnim, Type_1cb0b18);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyShadowAgahnim() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x15d0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyShadowAgahnim, EnemyShadowAgahnim>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyShadowAgahnim::EnemyShadowAgahnim() {}
DEFINE_REGISTER_SELF(EnemyShadowAgahnim)
