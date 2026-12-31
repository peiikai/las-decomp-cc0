// 0x05bea50 _Z11createActorIL9ActorKind34E10EnemyPokeyENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x05beb90 _ZN12ActorFactory6createI10EnemyPokeyEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x05befc0 _ZNSt3__110shared_ptrI10EnemyPokeyED2Ev
// 0x05bf020 _Z9makeActorI10EnemyPokeyENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x05bf0c0 _ZNSt3__110shared_ptrI10EnemyPokeyE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x05c25d0 _ZNK10EnemyPokey6isTypeEPK8TypeInfo
// 0x05c2620 _ZNK10EnemyPokey8typeInfoEv
// 0x05c2640 _ZN10EnemyPokey12registerSelfEv
// 0x05c3d90 _ZN10UpdateList3addI10EnemyPokeyEEvRKNSt3__110shared_ptrIT_EE
// 0x05c4130 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyPokeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x05c4150 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyPokeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x05c4190 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyPokeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x05c41f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10EnemyPokeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x05c4230 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyPokeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x05c4240 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyPokeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x05c4270 _ZNSt3__110__function6__funcIZN10UpdateList3addI10EnemyPokeyEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x05c4330 _ZN10EnemyPokey14staticTypeInfoEv
// 0x05c4380 _ZNK15DerivedTypeInfoI12Type_1cb03d8E9isDerivedEPK8TypeInfo
// 0x05c43d0 _ZN12Type_1cb03d814staticTypeInfoEv
// 0x05c4470 _ZN12Type_1cb03d89checkTypeEPK8TypeInfo
// 0x05cd280 _ZNSt3__120__shared_ptr_emplaceI10EnemyPokeyNS_9allocatorIS1_EEED2Ev
// 0x05cd2b0 _ZNSt3__120__shared_ptr_emplaceI10EnemyPokeyNS_9allocatorIS1_EEED0Ev
// 0x05cd2f0 _ZNSt3__120__shared_ptr_emplaceI10EnemyPokeyNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x05cd300 _ZNSt3__120__shared_ptr_emplaceI10EnemyPokeyNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb03b8 : Type_1cab400 {
    Type_1cb03b8();
    TYPE_INFO(Type_1cb03b8, Type_1cab400);
};

struct Type_1cb03d8 : Type_1cb03b8 {
    Type_1cb03d8() {}
    TYPE_INFO(Type_1cb03d8, Type_1cb03b8);
};

struct EnemyPokey final : Type_1cb03d8 {
    EnemyPokey();
    explicit EnemyPokey(const ActorInit& init);  // 0x05bf1f0
    TYPE_INFO(EnemyPokey, Type_1cb03d8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPokey() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1e00];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPokey, EnemyPokey>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPokey::EnemyPokey() {}
DEFINE_REGISTER_SELF(EnemyPokey)
