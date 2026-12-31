// 0x058b510 _Z11createActorIL9ActorKind93E18EnemyPiccoloMasterENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x058b650 _ZN12ActorFactory6createI18EnemyPiccoloMasterEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x058ba80 _ZNSt3__110shared_ptrI18EnemyPiccoloMasterED2Ev
// 0x058bae0 _Z9makeActorI18EnemyPiccoloMasterENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x058bb80 _ZNSt3__110shared_ptrI18EnemyPiccoloMasterE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x058fec0 _ZNK18EnemyPiccoloMaster6isTypeEPK8TypeInfo
// 0x058ff10 _ZNK18EnemyPiccoloMaster8typeInfoEv
// 0x058ff30 _ZN18EnemyPiccoloMaster12registerSelfEv
// 0x05915e0 _ZN10UpdateList3addI18EnemyPiccoloMasterEEvRKNSt3__110shared_ptrIT_EE
// 0x05916f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyPiccoloMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0591710 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyPiccoloMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0591750 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyPiccoloMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x05917b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI18EnemyPiccoloMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x05917f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyPiccoloMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0591800 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyPiccoloMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0591830 _ZNSt3__110__function6__funcIZN10UpdateList3addI18EnemyPiccoloMasterEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x05919d0 _ZN18EnemyPiccoloMaster14staticTypeInfoEv
// 0x0591a20 _ZNK15DerivedTypeInfoI12Type_1cb02b0E9isDerivedEPK8TypeInfo
// 0x0591a70 _ZN12Type_1cb02b014staticTypeInfoEv
// 0x0591b60 _ZN12Type_1cb02b09checkTypeEPK8TypeInfo
// 0x059c230 _ZNSt3__120__shared_ptr_emplaceI18EnemyPiccoloMasterNS_9allocatorIS1_EEED2Ev
// 0x059c260 _ZNSt3__120__shared_ptr_emplaceI18EnemyPiccoloMasterNS_9allocatorIS1_EEED0Ev
// 0x059c2a0 _ZNSt3__120__shared_ptr_emplaceI18EnemyPiccoloMasterNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x059c2b0 _ZNSt3__120__shared_ptr_emplaceI18EnemyPiccoloMasterNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"
#include "game/StateMachine.h"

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

struct Type_1cb02c0 : Type_1cab400 {
    Type_1cb02c0();
    TYPE_INFO(Type_1cb02c0, Type_1cab400);
};

struct Type_1cb02b0 : Type_1cb02c0 {
    Type_1cb02b0() {}
    TYPE_INFO(Type_1cb02b0, Type_1cb02c0);
};

class Owner_0591880;
struct EnemyPiccoloMaster final : Type_1cb02b0 {
    EnemyPiccoloMaster();
    explicit EnemyPiccoloMaster(const ActorInit& init);  // 0x058bcb0
    TYPE_INFO(EnemyPiccoloMaster, Type_1cb02b0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPiccoloMaster() override;
    char _b0[0xf40];
    StateMachine<Owner_0591880, 8> mStates;  // 0xff0
    void update() { mStates.update(); }
    int priority() const final { return mPriority; }
    char _end[0x380 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPiccoloMaster, EnemyPiccoloMaster>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPiccoloMaster::EnemyPiccoloMaster() {}
DEFINE_REGISTER_SELF(EnemyPiccoloMaster)
