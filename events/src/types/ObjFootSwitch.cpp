// 0x0b8fc60 _Z11createActorIL9ActorKind252E13ObjFootSwitchENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b8fda0 _ZN12ActorFactory6createI13ObjFootSwitchEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b901d0 _ZNSt3__110shared_ptrI13ObjFootSwitchED2Ev
// 0x0b90230 _Z9makeActorI13ObjFootSwitchENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b902d0 _ZNSt3__110shared_ptrI13ObjFootSwitchE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0b91180 _ZNK13ObjFootSwitch6isTypeEPK8TypeInfo
// 0x0b912b0 _ZNK13ObjFootSwitch8typeInfoEv
// 0x0b912d0 _ZN13ObjFootSwitch12registerSelfEv
// 0x0b91730 _Z6lockAsI13ObjFootSwitch11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b91860 _ZN10UpdateList3addI13ObjFootSwitchEEvRKNSt3__110shared_ptrIT_EE
// 0x0b91cb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjFootSwitchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0b91cd0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjFootSwitchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0b91d10 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjFootSwitchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0b91d70 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjFootSwitchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0b91db0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjFootSwitchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0b91dc0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjFootSwitchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0b91df0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjFootSwitchEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0b920d0 _ZN13ObjFootSwitch14staticTypeInfoEv
// 0x0b95610 _ZNSt3__120__shared_ptr_emplaceI13ObjFootSwitchNS_9allocatorIS1_EEED2Ev
// 0x0b95640 _ZNSt3__120__shared_ptr_emplaceI13ObjFootSwitchNS_9allocatorIS1_EEED0Ev
// 0x0b95680 _ZNSt3__120__shared_ptr_emplaceI13ObjFootSwitchNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b95690 _ZNSt3__120__shared_ptr_emplaceI13ObjFootSwitchNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0b91e40;
struct ObjFootSwitch : Type_1cab3e8 {
    ObjFootSwitch();
    explicit ObjFootSwitch(const ActorInit& init);  // 0x0b90400
    TYPE_INFO(ObjFootSwitch, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjFootSwitch() override;
    char _b0[0x200];
    StateMachine<Owner_0b91e40, 3> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x320 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjFootSwitch, ObjFootSwitch>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjFootSwitch::ObjFootSwitch() {}
DEFINE_REGISTER_SELF(ObjFootSwitch)
