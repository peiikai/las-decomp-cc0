// 0x05813e0 _Z11createActorIL9ActorKind24E12EnemyPiccoloENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0581520 _ZN12ActorFactory6createI12EnemyPiccoloEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0581950 _ZNSt3__110shared_ptrI12EnemyPiccoloED2Ev
// 0x05819b0 _Z9makeActorI12EnemyPiccoloENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0581a50 _ZNSt3__110shared_ptrI12EnemyPiccoloE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x05859a0 _ZNK12EnemyPiccolo6isTypeEPK8TypeInfo
// 0x05859f0 _ZNK12EnemyPiccolo8typeInfoEv
// 0x0585a10 _ZN12EnemyPiccolo12registerSelfEv
// 0x0585dc0 _Z6lockAsI12EnemyPiccolo11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0585ef0 _ZN10UpdateList3addI12EnemyPiccoloEEvRKNSt3__110shared_ptrIT_EE
// 0x0586000 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyPiccoloEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0586020 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyPiccoloEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0586060 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyPiccoloEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x05860c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12EnemyPiccoloEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0586100 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyPiccoloEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0586110 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyPiccoloEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0586140 _ZNSt3__110__function6__funcIZN10UpdateList3addI12EnemyPiccoloEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x05863c0 _ZN12EnemyPiccolo14staticTypeInfoEv
// 0x0586410 _ZNK15DerivedTypeInfoI12Type_1cb0240E9isDerivedEPK8TypeInfo
// 0x0586460 _ZN12Type_1cb024014staticTypeInfoEv
// 0x0586500 _ZN12Type_1cb02409checkTypeEPK8TypeInfo
// 0x058b2e0 _ZNSt3__120__shared_ptr_emplaceI12EnemyPiccoloNS_9allocatorIS1_EEED2Ev
// 0x058b310 _ZNSt3__120__shared_ptr_emplaceI12EnemyPiccoloNS_9allocatorIS1_EEED0Ev
// 0x058b350 _ZNSt3__120__shared_ptr_emplaceI12EnemyPiccoloNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x058b360 _ZNSt3__120__shared_ptr_emplaceI12EnemyPiccoloNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0220 : Type_1cab400 {
    Type_1cb0220();
    TYPE_INFO(Type_1cb0220, Type_1cab400);
};

struct Type_1cb0240 : Type_1cb0220 {
    Type_1cb0240() {}
    TYPE_INFO(Type_1cb0240, Type_1cb0220);
};

struct EnemyPiccolo final : Type_1cb0240 {
    EnemyPiccolo();
    explicit EnemyPiccolo(const ActorInit& init);  // 0x0581b80
    TYPE_INFO(EnemyPiccolo, Type_1cb0240);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPiccolo() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1590];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPiccolo, EnemyPiccolo>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPiccolo::EnemyPiccolo() {}
DEFINE_REGISTER_SELF(EnemyPiccolo)
