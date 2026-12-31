// 0x0a868c0 _Z11createActorIL9ActorKind250E7ObjBombENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a869f0 _ZN12ActorFactory6createI7ObjBombEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a86eb0 _Z9makeActorI7ObjBombENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a86f50 _ZNSt3__110shared_ptrI7ObjBombE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0a89720 _ZNK7ObjBomb6isTypeEPK8TypeInfo
// 0x0a898b0 _ZNK7ObjBomb8typeInfoEv
// 0x0a89910 _ZN7ObjBomb12registerSelfEv
// 0x0a8acb0 _Z6lockAsI7ObjBomb11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a8bc10 _ZN10UpdateList3addI7ObjBombEEvRKNSt3__110shared_ptrIT_EE
// 0x0a8bda0 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0a8be10 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0a8be80 _ZNKSt3__110__function6__funcIZN10UpdateList3addI7ObjBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0a8bee0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI7ObjBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0a8bf20 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0a8bf80 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0a8bfe0 _ZNSt3__110__function6__funcIZN10UpdateList3addI7ObjBombEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0a90450 _ZNSt3__120__shared_ptr_emplaceI7ObjBombNS_9allocatorIS1_EEED2Ev
// 0x0a90480 _ZNSt3__120__shared_ptr_emplaceI7ObjBombNS_9allocatorIS1_EEED0Ev
// 0x0a904c0 _ZNSt3__120__shared_ptr_emplaceI7ObjBombNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a904d0 _ZNSt3__120__shared_ptr_emplaceI7ObjBombNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0a904e0 _Z11createActorIL9ActorKind505E7ObjBombENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjBomb : Type_1cab3e8 {
    ObjBomb();
    explicit ObjBomb(const ActorInit& init);  // 0x0a87080
    TYPE_INFO(ObjBomb, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjBomb() override;
    void update();
    char _b0[0x5b0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjBomb, ObjBomb>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjEnemyBomb, ObjBomb>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjBomb::ObjBomb() {}
DEFINE_REGISTER_SELF(ObjBomb)
