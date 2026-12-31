// 0x0c2da00 _Z11createActorIL9ActorKind299E10ObjPodobooENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c2db40 _ZN12ActorFactory6createI10ObjPodobooEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c2df70 _ZNSt3__110shared_ptrI10ObjPodobooED2Ev
// 0x0c2dfd0 _Z9makeActorI10ObjPodobooENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c2e070 _ZNSt3__110shared_ptrI10ObjPodobooE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0c2efc0 _ZNK10ObjPodoboo6isTypeEPK8TypeInfo
// 0x0c2f0f0 _ZNK10ObjPodoboo8typeInfoEv
// 0x0c2f110 _ZN10ObjPodoboo12registerSelfEv
// 0x0c2f450 _Z6lockAsI10ObjPodoboo11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c2f580 _ZN10UpdateList3addI10ObjPodobooEEvRKNSt3__110shared_ptrIT_EE
// 0x0c2f6c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10ObjPodobooEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0c2f6e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10ObjPodobooEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0c2f720 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10ObjPodobooEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0c2f780 _ZNKSt3__110__function6__funcIZN10UpdateList3addI10ObjPodobooEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0c2f7c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10ObjPodobooEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0c2f7d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI10ObjPodobooEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0c2f800 _ZNSt3__110__function6__funcIZN10UpdateList3addI10ObjPodobooEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0c2f920 _ZN10ObjPodoboo14staticTypeInfoEv
// 0x0c30650 _ZNSt3__120__shared_ptr_emplaceI10ObjPodobooNS_9allocatorIS1_EEED2Ev
// 0x0c30680 _ZNSt3__120__shared_ptr_emplaceI10ObjPodobooNS_9allocatorIS1_EEED0Ev
// 0x0c306c0 _ZNSt3__120__shared_ptr_emplaceI10ObjPodobooNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c306d0 _ZNSt3__120__shared_ptr_emplaceI10ObjPodobooNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0c2f850;
struct ObjPodoboo : Type_1cab3e8 {
    ObjPodoboo();
    explicit ObjPodoboo(const ActorInit& init);  // 0x0c2e1a0
    TYPE_INFO(ObjPodoboo, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjPodoboo() override;
    char _b0[0x200];
    StateMachine<Owner_0c2f850, 3> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x170 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjPodoboo, ObjPodoboo>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjPodoboo::ObjPodoboo() {}
DEFINE_REGISTER_SELF(ObjPodoboo)
