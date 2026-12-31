// 0x077da90 _Z11createActorIL9ActorKind59E13EnemyWizzrobeENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x077dbd0 _ZN12ActorFactory6createI13EnemyWizzrobeEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x077e000 _ZNSt3__110shared_ptrI13EnemyWizzrobeED2Ev
// 0x077e060 _Z9makeActorI13EnemyWizzrobeENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x077e100 _ZNSt3__110shared_ptrI13EnemyWizzrobeE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0782670 _ZNK13EnemyWizzrobe6isTypeEPK8TypeInfo
// 0x07826c0 _ZNK13EnemyWizzrobe8typeInfoEv
// 0x07826e0 _ZN13EnemyWizzrobe12registerSelfEv
// 0x07829c0 _Z6lockAsI13EnemyWizzrobe11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0782af0 _ZN10UpdateList3addI13EnemyWizzrobeEEvRKNSt3__110shared_ptrIT_EE
// 0x0782c30 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyWizzrobeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0782c50 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyWizzrobeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0782c90 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyWizzrobeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0782cf0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyWizzrobeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0782d30 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyWizzrobeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0782d40 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyWizzrobeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0782d70 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyWizzrobeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0783010 _ZN13EnemyWizzrobe14staticTypeInfoEv
// 0x0783060 _ZNK15DerivedTypeInfoI12Type_1cb1690E9isDerivedEPK8TypeInfo
// 0x07830b0 _ZN12Type_1cb169014staticTypeInfoEv
// 0x0783150 _ZN12Type_1cb16909checkTypeEPK8TypeInfo
// 0x0788530 _ZNSt3__120__shared_ptr_emplaceI13EnemyWizzrobeNS_9allocatorIS1_EEED2Ev
// 0x0788560 _ZNSt3__120__shared_ptr_emplaceI13EnemyWizzrobeNS_9allocatorIS1_EEED0Ev
// 0x07885a0 _ZNSt3__120__shared_ptr_emplaceI13EnemyWizzrobeNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x07885b0 _ZNSt3__120__shared_ptr_emplaceI13EnemyWizzrobeNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb1670 : Type_1cab400 {
    Type_1cb1670();
    TYPE_INFO(Type_1cb1670, Type_1cab400);
};

struct Type_1cb1690 : Type_1cb1670 {
    Type_1cb1690() {}
    TYPE_INFO(Type_1cb1690, Type_1cb1670);
};

struct EnemyWizzrobe : Type_1cb1690 {
    EnemyWizzrobe();
    explicit EnemyWizzrobe(const ActorInit& init);  // 0x077e230
    TYPE_INFO(EnemyWizzrobe, Type_1cb1690);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyWizzrobe() override;
    void update();
    char _b0[0x14c0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyWizzrobe, EnemyWizzrobe>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyWizzrobe::EnemyWizzrobe() {}
DEFINE_REGISTER_SELF(EnemyWizzrobe)
