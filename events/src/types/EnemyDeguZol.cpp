// 0x02b7030 _Z11createActorIL9ActorKind101E12EnemyDeguZolENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x02b7170 _ZN12ActorFactory6createI12EnemyDeguZolEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x02b75a0 _ZNSt3__110shared_ptrI12EnemyDeguZolED2Ev
// 0x02b7600 _Z9makeActorI12EnemyDeguZolENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x02b76a0 _ZNSt3__110shared_ptrI12EnemyDeguZolE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x02b9a40 _ZNK12EnemyDeguZol6isTypeEPK8TypeInfo
// 0x02b9a90 _ZNK12EnemyDeguZol8typeInfoEv
// 0x02b9ab0 _ZN12EnemyDeguZol12registerSelfEv
// 0x02bbb20 _Z6lockAsI12EnemyDeguZol11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x02bcef0 _ZN12EnemyDeguZol14staticTypeInfoEv
// 0x02bcf40 _ZNK15DerivedTypeInfoI12Type_1caed80E9isDerivedEPK8TypeInfo
// 0x02bcf90 _ZN12Type_1caed8014staticTypeInfoEv
// 0x02bd080 _ZN10UpdateList3addI12EnemyDeguZolEEvRKNSt3__110shared_ptrIT_EE
// 0x02bd190 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDeguZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x02bd1b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDeguZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x02bd1f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyDeguZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x02bd250 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyDeguZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x02bd290 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDeguZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x02bd2a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDeguZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x02bd2d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyDeguZolEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x02be0a0 _ZN12Type_1caed809checkTypeEPK8TypeInfo
// 0x02c9750 _ZNSt3__120__shared_ptr_emplaceI12EnemyDeguZolNS_9allocatorIS1_EEED2Ev
// 0x02c9780 _ZNSt3__120__shared_ptr_emplaceI12EnemyDeguZolNS_9allocatorIS1_EEED0Ev
// 0x02c97c0 _ZNSt3__120__shared_ptr_emplaceI12EnemyDeguZolNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x02c97d0 _ZNSt3__120__shared_ptr_emplaceI12EnemyDeguZolNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caed90 : Type_1cab400 {
    Type_1caed90();
    TYPE_INFO(Type_1caed90, Type_1cab400);
};

struct Type_1caed80 : Type_1caed90 {
    Type_1caed80() {}
    TYPE_INFO(Type_1caed80, Type_1caed90);
};

struct EnemyDeguZol final : Type_1caed80 {
    EnemyDeguZol();
    explicit EnemyDeguZol(const ActorInit& init);  // 0x02b77d0
    TYPE_INFO(EnemyDeguZol, Type_1caed80);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyDeguZol() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1380];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyDeguZol, EnemyDeguZol>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyDeguZol::EnemyDeguZol() {}
DEFINE_REGISTER_SELF(EnemyDeguZol)
