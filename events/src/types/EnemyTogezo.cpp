// 0x0714790 _Z11createActorIL9ActorKind40E11EnemyTogezoENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x07148d0 _ZN12ActorFactory6createI11EnemyTogezoEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0714d00 _ZNSt3__110shared_ptrI11EnemyTogezoED2Ev
// 0x0714d60 _Z9makeActorI11EnemyTogezoENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0714e00 _ZNSt3__110shared_ptrI11EnemyTogezoE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0718900 _ZNK11EnemyTogezo6isTypeEPK8TypeInfo
// 0x0718950 _ZNK11EnemyTogezo8typeInfoEv
// 0x0718970 _ZN11EnemyTogezo12registerSelfEv
// 0x0719050 _Z6lockAsI11EnemyTogezo11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0719180 _ZN10UpdateList3addI11EnemyTogezoEEvRKNSt3__110shared_ptrIT_EE
// 0x0719290 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTogezoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x07192b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTogezoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x07192f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyTogezoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0719350 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyTogezoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0719390 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTogezoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x07193a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTogezoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x07193d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyTogezoEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0719730 _ZN11EnemyTogezo14staticTypeInfoEv
// 0x0719780 _ZNK15DerivedTypeInfoI12Type_1cb1350E9isDerivedEPK8TypeInfo
// 0x07197d0 _ZN12Type_1cb135014staticTypeInfoEv
// 0x0719870 _ZN12Type_1cb13509checkTypeEPK8TypeInfo
// 0x071ebf0 _ZNSt3__120__shared_ptr_emplaceI11EnemyTogezoNS_9allocatorIS1_EEED2Ev
// 0x071ec20 _ZNSt3__120__shared_ptr_emplaceI11EnemyTogezoNS_9allocatorIS1_EEED0Ev
// 0x071ec60 _ZNSt3__120__shared_ptr_emplaceI11EnemyTogezoNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x071ec70 _ZNSt3__120__shared_ptr_emplaceI11EnemyTogezoNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb1330 : Type_1cab400 {
    Type_1cb1330();
    TYPE_INFO(Type_1cb1330, Type_1cab400);
};

struct Type_1cb1350 : Type_1cb1330 {
    Type_1cb1350() {}
    TYPE_INFO(Type_1cb1350, Type_1cb1330);
};

struct EnemyTogezo final : Type_1cb1350 {
    EnemyTogezo();
    explicit EnemyTogezo(const ActorInit& init);  // 0x0714f30
    TYPE_INFO(EnemyTogezo, Type_1cb1350);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyTogezo() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1850];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyTogezo, EnemyTogezo>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyTogezo::EnemyTogezo() {}
DEFINE_REGISTER_SELF(EnemyTogezo)
