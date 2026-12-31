// 0x0bdb480 _Z11createActorIL9ActorKind269E11ObjKataKataENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0bdb5c0 _ZN12ActorFactory6createI11ObjKataKataEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0bdb9f0 _ZNSt3__110shared_ptrI11ObjKataKataED2Ev
// 0x0bdba50 _Z9makeActorI11ObjKataKataENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0bdbaf0 _ZNSt3__110shared_ptrI11ObjKataKataE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0bdc620 _ZNK11ObjKataKata6isTypeEPK8TypeInfo
// 0x0bdc750 _ZNK11ObjKataKata8typeInfoEv
// 0x0bdc770 _ZN11ObjKataKata12registerSelfEv
// 0x0bdcbf0 _Z6lockAsI11ObjKataKata11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bdcd20 _ZN10UpdateList3addI11ObjKataKataEEvRKNSt3__110shared_ptrIT_EE
// 0x0bdce60 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjKataKataEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0bdce80 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjKataKataEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0bdcec0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjKataKataEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0bdcf20 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11ObjKataKataEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0bdcf60 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjKataKataEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0bdcf70 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjKataKataEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0bdcfa0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11ObjKataKataEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0bdd0c0 _ZN11ObjKataKata14staticTypeInfoEv
// 0x0be1250 _ZNSt3__120__shared_ptr_emplaceI11ObjKataKataNS_9allocatorIS1_EEED2Ev
// 0x0be1280 _ZNSt3__120__shared_ptr_emplaceI11ObjKataKataNS_9allocatorIS1_EEED0Ev
// 0x0be12c0 _ZNSt3__120__shared_ptr_emplaceI11ObjKataKataNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0be12d0 _ZNSt3__120__shared_ptr_emplaceI11ObjKataKataNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0be12e0 _Z11createActorIL9ActorKind564E11ObjKataKataENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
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

class Owner_0bdcff0;
struct ObjKataKata : Type_1cab3e8 {
    ObjKataKata();
    explicit ObjKataKata(const ActorInit& init);  // 0x0bdbc20
    TYPE_INFO(ObjKataKata, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjKataKata() override;
    char _b0[0x200];
    StateMachine<Owner_0bdcff0, 4> mStates;  // 0x2b0
    void update() { mStates.update(); }
    char _end[0x240 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjKataKata, ObjKataKata>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjKataKataLava, ObjKataKata>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjKataKata::ObjKataKata() {}
DEFINE_REGISTER_SELF(ObjKataKata)
