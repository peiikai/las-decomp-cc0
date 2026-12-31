// 0x037b9f0 _ZNSt3__110shared_ptrI18EnemyStalfosOrangeED2Ev
// 0x037e530 _ZN18EnemyStalfosOrange14staticTypeInfoEv
// 0x037e580 _ZNK15DerivedTypeInfoI12Type_1caf288E9isDerivedEPK8TypeInfo
// 0x037e5d0 _ZN12Type_1caf28814staticTypeInfoEv
// 0x06c2bc0 _Z11createActorIL9ActorKind58E18EnemyStalfosOrangeENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x06c2d00 _ZN12ActorFactory6createI18EnemyStalfosOrangeEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x06c3130 _Z9makeActorI18EnemyStalfosOrangeENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x06c31d0 _ZNSt3__110shared_ptrI18EnemyStalfosOrangeE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x06c7080 _ZNK18EnemyStalfosOrange6isTypeEPK8TypeInfo
// 0x06c70d0 _ZNK18EnemyStalfosOrange8typeInfoEv
// 0x06c70f0 _ZN18EnemyStalfosOrange12registerSelfEv
// 0x06c76b0 _Z6lockAsI18EnemyStalfosOrange11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06c77e0 _ZN10UpdateList3addI18EnemyStalfosOrangeEEvRKNSt3__110shared_ptrIT_EE
// 0x06c78f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStalfosOrangeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x06c7910 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStalfosOrangeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06c7950 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyStalfosOrangeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x06c79b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyStalfosOrangeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x06c79f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStalfosOrangeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06c7a00 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStalfosOrangeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x06c7a30 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyStalfosOrangeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x06c7f00 _ZN12Type_1caf2889checkTypeEPK8TypeInfo
// 0x06cdf20 _ZNSt3__120__shared_ptr_emplaceI18EnemyStalfosOrangeNS_9allocatorIS1_EEED2Ev
// 0x06cdf50 _ZNSt3__120__shared_ptr_emplaceI18EnemyStalfosOrangeNS_9allocatorIS1_EEED0Ev
// 0x06cdf90 _ZNSt3__120__shared_ptr_emplaceI18EnemyStalfosOrangeNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06cdfa0 _ZNSt3__120__shared_ptr_emplaceI18EnemyStalfosOrangeNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf298 : Type_1cab400 {
    Type_1caf298();
    TYPE_INFO(Type_1caf298, Type_1cab400);
};

struct Type_1caf288 : Type_1caf298 {
    Type_1caf288() {}
    TYPE_INFO(Type_1caf288, Type_1caf298);
};

struct EnemyStalfosOrange final : Type_1caf288 {
    EnemyStalfosOrange();
    explicit EnemyStalfosOrange(const ActorInit& init);  // 0x06c3300
    TYPE_INFO(EnemyStalfosOrange, Type_1caf288);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyStalfosOrange() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x15c0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyStalfosOrange, EnemyStalfosOrange>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyStalfosOrange::EnemyStalfosOrange() {}
DEFINE_REGISTER_SELF(EnemyStalfosOrange)
