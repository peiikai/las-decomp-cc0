// 0x0cd1290 _Z11createActorIL9ActorKind624E19PanelDeadEndCheckerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cd13d0 _ZN12ActorFactory6createI19PanelDeadEndCheckerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0cd1800 _ZNSt3__110shared_ptrI19PanelDeadEndCheckerED2Ev
// 0x0cd1860 _Z9makeActorI19PanelDeadEndCheckerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0cd1900 _ZNSt3__110shared_ptrI19PanelDeadEndCheckerE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0cd1ee0 _ZNK19PanelDeadEndChecker6isTypeEPK8TypeInfo
// 0x0cd2010 _ZNK19PanelDeadEndChecker8typeInfoEv
// 0x0cd2030 _ZN19PanelDeadEndChecker12registerSelfEv
// 0x0cd23c0 _Z6lockAsI19PanelDeadEndChecker11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cd24f0 _ZN10UpdateList3addI19PanelDeadEndCheckerEEvRKNSt3__110shared_ptrIT_EE
// 0x0cd2600 _ZNSt3__110__function6__funcIZN10UpdateList3addI19PanelDeadEndCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0cd2620 _ZNSt3__110__function6__funcIZN10UpdateList3addI19PanelDeadEndCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0cd2660 _ZNKSt3__110__function6__funcIZN10UpdateList3addI19PanelDeadEndCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0cd26c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI19PanelDeadEndCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0cd2700 _ZNSt3__110__function6__funcIZN10UpdateList3addI19PanelDeadEndCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0cd2710 _ZNSt3__110__function6__funcIZN10UpdateList3addI19PanelDeadEndCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0cd2740 _ZNSt3__110__function6__funcIZN10UpdateList3addI19PanelDeadEndCheckerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0cd2a20 _ZN19PanelDeadEndChecker14staticTypeInfoEv
// 0x0cd43e0 _ZNSt3__120__shared_ptr_emplaceI19PanelDeadEndCheckerNS_9allocatorIS1_EEED2Ev
// 0x0cd4410 _ZNSt3__120__shared_ptr_emplaceI19PanelDeadEndCheckerNS_9allocatorIS1_EEED0Ev
// 0x0cd4450 _ZNSt3__120__shared_ptr_emplaceI19PanelDeadEndCheckerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0cd4460 _ZNSt3__120__shared_ptr_emplaceI19PanelDeadEndCheckerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0cd2790;
struct PanelDeadEndChecker final : Type_1cab3e8 {
    PanelDeadEndChecker();
    explicit PanelDeadEndChecker(const ActorInit& init);  // 0x0cd1a30
    TYPE_INFO(PanelDeadEndChecker, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~PanelDeadEndChecker() override;
    char _b0[0x200];
    StateMachine<Owner_0cd2790, 3> mStates;  // 0x2b0
    void update() { mStates.update(); }
    int priority() const final { return mPriority; }
    char _end[0x5b0 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::PanelDeadEndChecker, PanelDeadEndChecker>(const std::shared_ptr<Scene>&, const ActorParam*);

PanelDeadEndChecker::PanelDeadEndChecker() {}
DEFINE_REGISTER_SELF(PanelDeadEndChecker)
