// 0x0af33d0 _Z11createActorIL9ActorKind274E9ObjDoshinENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0af3510 _ZN12ActorFactory6createI9ObjDoshinEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0af3940 _ZNSt3__110shared_ptrI9ObjDoshinED2Ev
// 0x0af39a0 _Z9makeActorI9ObjDoshinENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0af3a40 _ZNSt3__110shared_ptrI9ObjDoshinE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0af5590 _ZNK9ObjDoshin6isTypeEPK8TypeInfo
// 0x0af55a0 _ZNK9ObjDoshin8typeInfoEv
// 0x0af55c0 _ZN9ObjDoshin12registerSelfEv
// 0x0af5890 _Z6lockAsI9ObjDoshin11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0af59c0 _ZN10UpdateList3addI9ObjDoshinEEvRKNSt3__110shared_ptrIT_EE
// 0x0af5b00 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ObjDoshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0af5b20 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ObjDoshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0af5b60 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9ObjDoshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0af5bc0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9ObjDoshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0af5c00 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ObjDoshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0af5c10 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ObjDoshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0af5c40 _ZNSt3__110__function6__funcIZN10UpdateList3addI9ObjDoshinEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0af5da0 _ZN9ObjDoshin14staticTypeInfoEv
// 0x0af5df0 _ZNK15DerivedTypeInfoI12Type_1cb8da0E9isDerivedEPK8TypeInfo
// 0x0af5e40 _ZN12Type_1cb8da014staticTypeInfoEv
// 0x0af5e90 _ZN9ObjDoshin9checkTypeEPK8TypeInfo
// 0x0af6860 _ZNSt3__120__shared_ptr_emplaceI9ObjDoshinNS_9allocatorIS1_EEED2Ev
// 0x0af6890 _ZNSt3__120__shared_ptr_emplaceI9ObjDoshinNS_9allocatorIS1_EEED0Ev
// 0x0af68d0 _ZNSt3__120__shared_ptr_emplaceI9ObjDoshinNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0af68e0 _ZNSt3__120__shared_ptr_emplaceI9ObjDoshinNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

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

struct ObjDoshin : Type_1cb8da0 {
    ObjDoshin();
    explicit ObjDoshin(const ActorInit& init);  // 0x0af3b70
    TYPE_INFO(ObjDoshin, Type_1cb8da0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjDoshin() override;
    void update();
    char _b0[0x440];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjDoshin, ObjDoshin>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjDoshin::ObjDoshin() {}
DEFINE_REGISTER_SELF(ObjDoshin)
