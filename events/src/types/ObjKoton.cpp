// 0x0be3d90 _Z11createActorIL9ActorKind297E8ObjKotonENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0be3ed0 _ZN12ActorFactory6createI8ObjKotonEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0be4300 _ZNSt3__110shared_ptrI8ObjKotonED2Ev
// 0x0be4360 _Z9makeActorI8ObjKotonENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0be4400 _ZNSt3__110shared_ptrI8ObjKotonE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0be6270 _ZNK8ObjKoton6isTypeEPK8TypeInfo
// 0x0be6280 _ZNK8ObjKoton8typeInfoEv
// 0x0be62a0 _ZN8ObjKoton12registerSelfEv
// 0x0be6890 _Z6lockAsI8ObjKoton11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0be69c0 _ZN10UpdateList3addI8ObjKotonEEvRKNSt3__110shared_ptrIT_EE
// 0x0be6b00 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjKotonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0be6b20 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjKotonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0be6b60 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjKotonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0be6bc0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjKotonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0be6c00 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjKotonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0be6c10 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjKotonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0be6c40 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjKotonEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0be6d60 _ZN8ObjKoton14staticTypeInfoEv
// 0x0be6db0 _ZN8ObjKoton9checkTypeEPK8TypeInfo
// 0x0be7f40 _ZNSt3__120__shared_ptr_emplaceI8ObjKotonNS_9allocatorIS1_EEED2Ev
// 0x0be7f70 _ZNSt3__120__shared_ptr_emplaceI8ObjKotonNS_9allocatorIS1_EEED0Ev
// 0x0be7fb0 _ZNSt3__120__shared_ptr_emplaceI8ObjKotonNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0be7fc0 _ZNSt3__120__shared_ptr_emplaceI8ObjKotonNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb8da0 : Type_1cab3e8 {
    Type_1cb8da0() {}
    TYPE_INFO(Type_1cb8da0, Type_1cab3e8);
};

class Owner_0be6c90;
struct ObjKoton : Type_1cb8da0 {
    ObjKoton();
    explicit ObjKoton(const ActorInit& init);  // 0x0be4530
    TYPE_INFO(ObjKoton, Type_1cb8da0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjKoton() override;
    char _b0[0x220];
    StateMachine<Owner_0be6c90, 7> mStates;  // 0x2d0
    void update() { mStates.update(); }
    char _end[0x2c0 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjKoton, ObjKoton>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjKoton::ObjKoton() {}
DEFINE_REGISTER_SELF(ObjKoton)
