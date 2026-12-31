// 0x0c185c0 _Z11createActorIL9ActorKind260E14ObjMysteryLumpENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c18700 _ZN12ActorFactory6createI14ObjMysteryLumpEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c18b30 _ZNSt3__110shared_ptrI14ObjMysteryLumpED2Ev
// 0x0c18b90 _Z9makeActorI14ObjMysteryLumpENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c18c30 _ZNSt3__110shared_ptrI14ObjMysteryLumpE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0c19880 _ZNK14ObjMysteryLump6isTypeEPK8TypeInfo
// 0x0c199b0 _ZNK14ObjMysteryLump8typeInfoEv
// 0x0c199d0 _ZN14ObjMysteryLump12registerSelfEv
// 0x0c19aa0 _Z6lockAsI14ObjMysteryLump11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c19bd0 _ZN10UpdateList3addI14ObjMysteryLumpEEvRKNSt3__110shared_ptrIT_EE
// 0x0c19d10 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjMysteryLumpEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0c19d30 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjMysteryLumpEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0c19d70 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14ObjMysteryLumpEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0c19dd0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14ObjMysteryLumpEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0c19e10 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjMysteryLumpEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0c19e20 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjMysteryLumpEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0c19e50 _ZNSt3__110__function6__funcIZN10UpdateList3addI14ObjMysteryLumpEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0c1a130 _ZN14ObjMysteryLump14staticTypeInfoEv
// 0x0c1e750 _ZNSt3__120__shared_ptr_emplaceI14ObjMysteryLumpNS_9allocatorIS1_EEED2Ev
// 0x0c1e780 _ZNSt3__120__shared_ptr_emplaceI14ObjMysteryLumpNS_9allocatorIS1_EEED0Ev
// 0x0c1e7c0 _ZNSt3__120__shared_ptr_emplaceI14ObjMysteryLumpNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c1e7d0 _ZNSt3__120__shared_ptr_emplaceI14ObjMysteryLumpNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0c19ea0;
struct ObjMysteryLump : Type_1cab3e8 {
    ObjMysteryLump();
    explicit ObjMysteryLump(const ActorInit& init);  // 0x0c18d60
    TYPE_INFO(ObjMysteryLump, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjMysteryLump() override;
    char _b0[0x200];
    StateMachine<Owner_0c19ea0, 4> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x1b0 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjMysteryLump, ObjMysteryLump>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjMysteryLump::ObjMysteryLump() {}
DEFINE_REGISTER_SELF(ObjMysteryLump)
