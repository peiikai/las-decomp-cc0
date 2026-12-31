// 0x0158c00 _Z11createActorIL9ActorKind105E13EnemyAlbatossENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0158d40 _ZN12ActorFactory6createI13EnemyAlbatossEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0159170 _ZNSt3__110shared_ptrI13EnemyAlbatossED2Ev
// 0x01591d0 _Z9makeActorI13EnemyAlbatossENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0159270 _ZNSt3__110shared_ptrI13EnemyAlbatossE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x015fb20 _ZNK13EnemyAlbatoss6isTypeEPK8TypeInfo
// 0x015fb70 _ZNK13EnemyAlbatoss8typeInfoEv
// 0x015fb90 _ZN13EnemyAlbatoss12registerSelfEv
// 0x0160a00 _Z6lockAsI13EnemyAlbatoss11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0160b30 _ZN10UpdateList3addI13EnemyAlbatossEEvRKNSt3__110shared_ptrIT_EE
// 0x0160c40 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyAlbatossEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0160c60 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyAlbatossEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0160ca0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyAlbatossEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0160d00 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyAlbatossEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0160d40 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyAlbatossEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0160d50 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyAlbatossEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0160d80 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyAlbatossEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0162140 _ZN13EnemyAlbatoss14staticTypeInfoEv
// 0x0162190 _ZNK15DerivedTypeInfoI12Type_1cadf00E9isDerivedEPK8TypeInfo
// 0x01621e0 _ZN12Type_1cadf0014staticTypeInfoEv
// 0x0162280 _ZN12Type_1cadf009checkTypeEPK8TypeInfo
// 0x017bae0 _ZNSt3__120__shared_ptr_emplaceI13EnemyAlbatossNS_9allocatorIS1_EEED2Ev
// 0x017bb10 _ZNSt3__120__shared_ptr_emplaceI13EnemyAlbatossNS_9allocatorIS1_EEED0Ev
// 0x017bb50 _ZNSt3__120__shared_ptr_emplaceI13EnemyAlbatossNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x017bb60 _ZNSt3__120__shared_ptr_emplaceI13EnemyAlbatossNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caded8 : Type_1cab400 {
    Type_1caded8();
    TYPE_INFO(Type_1caded8, Type_1cab400);
};

struct Type_1cadf00 : Type_1caded8 {
    Type_1cadf00() {}
    TYPE_INFO(Type_1cadf00, Type_1caded8);
};

struct EnemyAlbatoss final : Type_1cadf00 {
    EnemyAlbatoss();
    explicit EnemyAlbatoss(const ActorInit& init);  // 0x01593a0
    TYPE_INFO(EnemyAlbatoss, Type_1cadf00);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyAlbatoss() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1590];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyAlbatoss, EnemyAlbatoss>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyAlbatoss::EnemyAlbatoss() {}
DEFINE_REGISTER_SELF(EnemyAlbatoss)
