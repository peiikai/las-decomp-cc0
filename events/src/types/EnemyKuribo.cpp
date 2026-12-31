// 0x0463100 _Z11createActorIL9ActorKind60E11EnemyKuriboENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0463240 _ZN12ActorFactory6createI11EnemyKuriboEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0463670 _ZNSt3__110shared_ptrI11EnemyKuriboED2Ev
// 0x04636d0 _Z9makeActorI11EnemyKuriboENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0463770 _ZNSt3__110shared_ptrI11EnemyKuriboE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0465a60 _ZNK11EnemyKuribo6isTypeEPK8TypeInfo
// 0x0465ab0 _ZNK11EnemyKuribo8typeInfoEv
// 0x0465ad0 _ZN11EnemyKuribo12registerSelfEv
// 0x0466450 _Z6lockAsI11EnemyKuribo11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0466580 _ZN10UpdateList3addI11EnemyKuriboEEvRKNSt3__110shared_ptrIT_EE
// 0x0466690 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyKuriboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x04666b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyKuriboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x04666f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyKuriboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0466750 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyKuriboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0466790 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyKuriboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x04667a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyKuriboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x04667d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyKuriboEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0466ab0 _ZN11EnemyKuribo14staticTypeInfoEv
// 0x0466b00 _ZNK15DerivedTypeInfoI12Type_1cafb68E9isDerivedEPK8TypeInfo
// 0x0466b50 _ZN12Type_1cafb6814staticTypeInfoEv
// 0x0466bf0 _ZN12Type_1cafb689checkTypeEPK8TypeInfo
// 0x046e000 _ZNSt3__120__shared_ptr_emplaceI11EnemyKuriboNS_9allocatorIS1_EEED2Ev
// 0x046e030 _ZNSt3__120__shared_ptr_emplaceI11EnemyKuriboNS_9allocatorIS1_EEED0Ev
// 0x046e070 _ZNSt3__120__shared_ptr_emplaceI11EnemyKuriboNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x046e080 _ZNSt3__120__shared_ptr_emplaceI11EnemyKuriboNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cafb38 : Type_1cab400 {
    Type_1cafb38();
    TYPE_INFO(Type_1cafb38, Type_1cab400);
};

struct Type_1cafb68 : Type_1cafb38 {
    Type_1cafb68() {}
    TYPE_INFO(Type_1cafb68, Type_1cafb38);
};

struct EnemyKuribo final : Type_1cafb68 {
    EnemyKuribo();
    explicit EnemyKuribo(const ActorInit& init);  // 0x04638a0
    TYPE_INFO(EnemyKuribo, Type_1cafb68);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyKuribo() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1420];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyKuribo, EnemyKuribo>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyKuribo::EnemyKuribo() {}
DEFINE_REGISTER_SELF(EnemyKuribo)
