// 0x06213a0 _ZNSt3__110shared_ptrI15ObjRollingSpikeED2Ev
// 0x0621400 _ZN15ObjRollingSpike14staticTypeInfoEv
// 0x0c4b500 _Z11createActorIL9ActorKind282E15ObjRollingSpikeENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c4b640 _ZN12ActorFactory6createI15ObjRollingSpikeEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c4ba70 _Z9makeActorI15ObjRollingSpikeENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c4bb10 _ZNSt3__110shared_ptrI15ObjRollingSpikeE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0c4d6b0 _ZNK15ObjRollingSpike6isTypeEPK8TypeInfo
// 0x0c4d7e0 _ZNK15ObjRollingSpike8typeInfoEv
// 0x0c4d800 _ZN15ObjRollingSpike12registerSelfEv
// 0x0c4db80 _Z6lockAsI15ObjRollingSpike11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c4dcb0 _ZN10UpdateList3addI15ObjRollingSpikeEEvRKNSt3__110shared_ptrIT_EE
// 0x0c4ddc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjRollingSpikeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0c4dde0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjRollingSpikeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0c4de20 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15ObjRollingSpikeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0c4de80 _ZNKSt3__110__function6__funcIZN10UpdateList3addI15ObjRollingSpikeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0c4dec0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjRollingSpikeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0c4ded0 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjRollingSpikeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0c4df00 _ZNSt3__110__function6__funcIZN10UpdateList3addI15ObjRollingSpikeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0c50800 _ZNSt3__120__shared_ptr_emplaceI15ObjRollingSpikeNS_9allocatorIS1_EEED2Ev
// 0x0c50830 _ZNSt3__120__shared_ptr_emplaceI15ObjRollingSpikeNS_9allocatorIS1_EEED0Ev
// 0x0c50870 _ZNSt3__120__shared_ptr_emplaceI15ObjRollingSpikeNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c50880 _ZNSt3__120__shared_ptr_emplaceI15ObjRollingSpikeNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0c4df50;
struct ObjRollingSpike final : Type_1cab3e8 {
    ObjRollingSpike();
    explicit ObjRollingSpike(const ActorInit& init);  // 0x0c4bc40
    TYPE_INFO(ObjRollingSpike, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjRollingSpike() override;
    char _b0[0x200];
    StateMachine<Owner_0c4df50, 3> mStates;  // 0x2b0
    void update() { mStates.update(); }
    int priority() const final { return mPriority; }
    char _end[0x230 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjRollingSpike, ObjRollingSpike>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjRollingSpike::ObjRollingSpike() {}
DEFINE_REGISTER_SELF(ObjRollingSpike)
