// 0x03769f0 _Z11createActorIL9ActorKind51E11EnemyGibdosENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0376b30 _ZN12ActorFactory6createI11EnemyGibdosEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0376f60 _ZNSt3__110shared_ptrI11EnemyGibdosED2Ev
// 0x0376fc0 _Z9makeActorI11EnemyGibdosENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0377060 _ZNSt3__110shared_ptrI11EnemyGibdosE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x037b300 _ZNK11EnemyGibdos6isTypeEPK8TypeInfo
// 0x037b350 _ZNK11EnemyGibdos8typeInfoEv
// 0x037b370 _ZN11EnemyGibdos12registerSelfEv
// 0x037ba50 _Z6lockAsI11EnemyGibdos11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x037bb80 _ZN10UpdateList3addI11EnemyGibdosEEvRKNSt3__110shared_ptrIT_EE
// 0x037bc90 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyGibdosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x037bcb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyGibdosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x037bcf0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyGibdosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x037bd50 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11EnemyGibdosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x037bd90 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyGibdosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x037bda0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyGibdosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x037bdd0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11EnemyGibdosEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x037c050 _ZN11EnemyGibdos14staticTypeInfoEv
// 0x037c0a0 _ZNK15DerivedTypeInfoI12Type_1caf268E9isDerivedEPK8TypeInfo
// 0x037c0f0 _ZN12Type_1caf26814staticTypeInfoEv
// 0x037c190 _ZN12Type_1caf2689checkTypeEPK8TypeInfo
// 0x03811f0 _ZNSt3__120__shared_ptr_emplaceI11EnemyGibdosNS_9allocatorIS1_EEED2Ev
// 0x0381220 _ZNSt3__120__shared_ptr_emplaceI11EnemyGibdosNS_9allocatorIS1_EEED0Ev
// 0x0381260 _ZNSt3__120__shared_ptr_emplaceI11EnemyGibdosNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0381270 _ZNSt3__120__shared_ptr_emplaceI11EnemyGibdosNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1caf248 : Type_1cab400 {
    Type_1caf248();
    TYPE_INFO(Type_1caf248, Type_1cab400);
};

struct Type_1caf268 : Type_1caf248 {
    Type_1caf268() {}
    TYPE_INFO(Type_1caf268, Type_1caf248);
};

struct EnemyGibdos final : Type_1caf268 {
    EnemyGibdos();
    explicit EnemyGibdos(const ActorInit& init);  // 0x0377190
    TYPE_INFO(EnemyGibdos, Type_1caf268);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyGibdos() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1410];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyGibdos, EnemyGibdos>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyGibdos::EnemyGibdos() {}
DEFINE_REGISTER_SELF(EnemyGibdos)
