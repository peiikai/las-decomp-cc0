// 0x01c6890 _Z11createActorIL9ActorKind49E14EnemyBomberRedENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x01c69d0 _ZN12ActorFactory6createI14EnemyBomberRedEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x01c6e00 _ZNSt3__110shared_ptrI14EnemyBomberRedED2Ev
// 0x01c6e60 _Z9makeActorI14EnemyBomberRedENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x01c6f00 _ZNSt3__110shared_ptrI14EnemyBomberRedE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x01c9c80 _ZNK14EnemyBomberRed6isTypeEPK8TypeInfo
// 0x01c9cd0 _ZNK14EnemyBomberRed8typeInfoEv
// 0x01c9cf0 _ZN14EnemyBomberRed12registerSelfEv
// 0x01cb2e0 _ZN14EnemyBomberRed14staticTypeInfoEv
// 0x01cb330 _ZNK15DerivedTypeInfoI12Type_1cae3b8E9isDerivedEPK8TypeInfo
// 0x01cb380 _ZN12Type_1cae3b814staticTypeInfoEv
// 0x01cb650 _Z6lockAsI14EnemyBomberRed11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01cb780 _ZN10UpdateList3addI14EnemyBomberRedEEvRKNSt3__110shared_ptrIT_EE
// 0x01cb890 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBomberRedEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x01cb8b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBomberRedEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x01cb8f0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyBomberRedEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x01cb950 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyBomberRedEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x01cb990 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBomberRedEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x01cb9a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBomberRedEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x01cb9d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyBomberRedEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x01cbcb0 _ZN12Type_1cae3b89checkTypeEPK8TypeInfo
// 0x01d1350 _ZNSt3__120__shared_ptr_emplaceI14EnemyBomberRedNS_9allocatorIS1_EEED2Ev
// 0x01d1380 _ZNSt3__120__shared_ptr_emplaceI14EnemyBomberRedNS_9allocatorIS1_EEED0Ev
// 0x01d13c0 _ZNSt3__120__shared_ptr_emplaceI14EnemyBomberRedNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x01d13d0 _ZNSt3__120__shared_ptr_emplaceI14EnemyBomberRedNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cae3c8 : Type_1cab400 {
    Type_1cae3c8();
    TYPE_INFO(Type_1cae3c8, Type_1cab400);
};

struct Type_1cae3b8 : Type_1cae3c8 {
    Type_1cae3b8() {}
    TYPE_INFO(Type_1cae3b8, Type_1cae3c8);
};

struct EnemyBomberRed final : Type_1cae3b8 {
    EnemyBomberRed();
    explicit EnemyBomberRed(const ActorInit& init);  // 0x01c7030
    TYPE_INFO(EnemyBomberRed, Type_1cae3b8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyBomberRed() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1490];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyBomberRed, EnemyBomberRed>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyBomberRed::EnemyBomberRed() {}
DEFINE_REGISTER_SELF(EnemyBomberRed)
