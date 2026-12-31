// 0x04fba90 _Z11createActorIL9ActorKind48E10EnemyMimicENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x04fbbd0 _ZN12ActorFactory6createI10EnemyMimicEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x04fc000 _ZNSt3__110shared_ptrI10EnemyMimicED2Ev
// 0x04fc060 _Z9makeActorI10EnemyMimicENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x04fc100 _ZNSt3__110shared_ptrI10EnemyMimicE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x04fe950 _ZNK10EnemyMimic6isTypeEPK8TypeInfo
// 0x04fe9a0 _ZNK10EnemyMimic8typeInfoEv
// 0x04fe9c0 _ZN10EnemyMimic12registerSelfEv
// 0x04ff910 _Z6lockAsI10EnemyMimic11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04ffa40 _ZN10UpdateList3addI10EnemyMimicEEvRKNSt3__110shared_ptrIT_EE
// 0x04ffb50 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyMimicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x04ffb70 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyMimicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x04ffbb0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyMimicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x04ffc10 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyMimicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x04ffc50 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyMimicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x04ffc60 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyMimicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x04ffc90 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyMimicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0500050 _ZN10EnemyMimic14staticTypeInfoEv
// 0x05000a0 _ZNK15DerivedTypeInfoI12Type_1cafe70E9isDerivedEPK8TypeInfo
// 0x05000f0 _ZN12Type_1cafe7014staticTypeInfoEv
// 0x05001e0 _ZN12Type_1cafe709checkTypeEPK8TypeInfo
// 0x0506000 _ZNSt3__120__shared_ptr_emplaceI10EnemyMimicNS_9allocatorIS1_EEED2Ev
// 0x0506030 _ZNSt3__120__shared_ptr_emplaceI10EnemyMimicNS_9allocatorIS1_EEED0Ev
// 0x0506070 _ZNSt3__120__shared_ptr_emplaceI10EnemyMimicNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0506080 _ZNSt3__120__shared_ptr_emplaceI10EnemyMimicNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cafe80 : Type_1cab400 {
    Type_1cafe80();
    TYPE_INFO(Type_1cafe80, Type_1cab400);
};

struct Type_1cafe70 : Type_1cafe80 {
    Type_1cafe70() {}
    TYPE_INFO(Type_1cafe70, Type_1cafe80);
};

struct EnemyMimic final : Type_1cafe70 {
    EnemyMimic();
    explicit EnemyMimic(const ActorInit& init);  // 0x04fc230
    TYPE_INFO(EnemyMimic, Type_1cafe70);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyMimic() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1380];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyMimic, EnemyMimic>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyMimic::EnemyMimic() {}
DEFINE_REGISTER_SELF(EnemyMimic)
