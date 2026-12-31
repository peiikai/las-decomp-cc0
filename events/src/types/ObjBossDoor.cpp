// 0x0aa2140 _Z11createActorIL9ActorKind238E11ObjBossDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0aa2280 _ZN12ActorFactory6createI11ObjBossDoorEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0aa26b0 _ZNSt3__110shared_ptrI11ObjBossDoorED2Ev
// 0x0aa2710 _Z9makeActorI11ObjBossDoorENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0aa27b0 _ZNSt3__110shared_ptrI11ObjBossDoorE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0aa31e0 _ZNK11ObjBossDoor6isTypeEPK8TypeInfo
// 0x0aa3310 _ZNK11ObjBossDoor8typeInfoEv
// 0x0aa3330 _ZN11ObjBossDoor12registerSelfEv
// 0x0aa3790 _Z6lockAsI11ObjBossDoor11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0aa38c0 _ZN10UpdateList3addI11ObjBossDoorEEvRKNSt3__110shared_ptrIT_EE
// 0x0aa3a00 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjBossDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0aa3a20 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjBossDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0aa3a60 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjBossDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0aa3ac0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjBossDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0aa3b00 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjBossDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0aa3b10 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjBossDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0aa3b40 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjBossDoorEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0aa3e20 _ZN11ObjBossDoor14staticTypeInfoEv
// 0x0aa83c0 _ZNSt3__120__shared_ptr_emplaceI11ObjBossDoorNS_9allocatorIS1_EEED2Ev
// 0x0aa83f0 _ZNSt3__120__shared_ptr_emplaceI11ObjBossDoorNS_9allocatorIS1_EEED0Ev
// 0x0aa8430 _ZNSt3__120__shared_ptr_emplaceI11ObjBossDoorNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0aa8440 _ZNSt3__120__shared_ptr_emplaceI11ObjBossDoorNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0aa8450 _Z11createActorIL9ActorKind597E11ObjBossDoorENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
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

class Owner_0aa3b90;
struct ObjBossDoor : Type_1cab3e8 {
    ObjBossDoor();
    explicit ObjBossDoor(const ActorInit& init);  // 0x0aa28e0
    TYPE_INFO(ObjBossDoor, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjBossDoor() override;
    char _b0[0x200];
    StateMachine<Owner_0aa3b90, 4> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x190 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBossDoor, ObjBossDoor>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::PanelBossDoor, ObjBossDoor>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBossDoor::ObjBossDoor() {}
DEFINE_REGISTER_SELF(ObjBossDoor)
