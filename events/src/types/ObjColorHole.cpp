// 0x04495d0 _ZNSt3__110shared_ptrI12ObjColorHoleED2Ev
// 0x0acd080 _Z11createActorIL9ActorKind279E12ObjColorHoleENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0acd1c0 _ZN12ActorFactory6createI12ObjColorHoleEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0acd5f0 _Z9makeActorI12ObjColorHoleENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0acd690 _ZNSt3__110shared_ptrI12ObjColorHoleE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0aced30 _ZNK12ObjColorHole6isTypeEPK8TypeInfo
// 0x0acee60 _ZNK12ObjColorHole8typeInfoEv
// 0x0acee80 _ZN12ObjColorHole12registerSelfEv
// 0x0acf180 _Z6lockAsI12ObjColorHole11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0acf2b0 _ZN10UpdateList3addI12ObjColorHoleEEvRKNSt3__110shared_ptrIT_EE
// 0x0acf3c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjColorHoleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0acf3e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjColorHoleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0acf420 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12ObjColorHoleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0acf480 _ZNKSt3__110__function6__funcIZN10UpdateList3addI12ObjColorHoleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0acf4c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjColorHoleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0acf4d0 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjColorHoleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0acf500 _ZNSt3__110__function6__funcIZN10UpdateList3addI12ObjColorHoleEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0acf620 _ZN12ObjColorHole14staticTypeInfoEv
// 0x0ad18c0 _ZNSt3__120__shared_ptr_emplaceI12ObjColorHoleNS_9allocatorIS1_EEED2Ev
// 0x0ad18f0 _ZNSt3__120__shared_ptr_emplaceI12ObjColorHoleNS_9allocatorIS1_EEED0Ev
// 0x0ad1930 _ZNSt3__120__shared_ptr_emplaceI12ObjColorHoleNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0ad1940 _ZNSt3__120__shared_ptr_emplaceI12ObjColorHoleNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0acf550;
struct ObjColorHole final : Type_1cab3e8 {
    ObjColorHole();
    explicit ObjColorHole(const ActorInit& init);  // 0x0acd7c0
    TYPE_INFO(ObjColorHole, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjColorHole() override;
    char _b0[0x200];
    StateMachine<Owner_0acf550, 4> mStates;  // 0x2b0
    void update() { mStates.update(); }
    int priority() const final { return mPriority; }
    char _end[0x1c0 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjColorHole, ObjColorHole>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjColorHole::ObjColorHole() {}
DEFINE_REGISTER_SELF(ObjColorHole)
