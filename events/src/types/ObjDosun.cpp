// 0x0af68f0 _Z11createActorIL9ActorKind296E8ObjDosunENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0af6a30 _ZN12ActorFactory6createI8ObjDosunEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0af6e60 _ZNSt3__110shared_ptrI8ObjDosunED2Ev
// 0x0af6ec0 _Z9makeActorI8ObjDosunENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0af6f60 _ZNSt3__110shared_ptrI8ObjDosunE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0af8d10 _ZNK8ObjDosun6isTypeEPK8TypeInfo
// 0x0af8d20 _ZNK8ObjDosun8typeInfoEv
// 0x0af8d40 _ZN8ObjDosun12registerSelfEv
// 0x0af9070 _Z6lockAsI8ObjDosun11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0af91a0 _ZN10UpdateList3addI8ObjDosunEEvRKNSt3__110shared_ptrIT_EE
// 0x0af92e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjDosunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0af9300 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjDosunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0af9340 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjDosunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0af93a0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI8ObjDosunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0af93e0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjDosunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0af93f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjDosunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0af9420 _ZNSt3__110__function6__funcIZN10UpdateList3addI8ObjDosunEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0af9d50 _ZN8ObjDosun14staticTypeInfoEv
// 0x0af9da0 _ZN8ObjDosun9checkTypeEPK8TypeInfo
// 0x0afba80 _ZNSt3__120__shared_ptr_emplaceI8ObjDosunNS_9allocatorIS1_EEED2Ev
// 0x0afbab0 _ZNSt3__120__shared_ptr_emplaceI8ObjDosunNS_9allocatorIS1_EEED0Ev
// 0x0afbaf0 _ZNSt3__120__shared_ptr_emplaceI8ObjDosunNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0afbb00 _ZNSt3__120__shared_ptr_emplaceI8ObjDosunNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct ObjDosun : Type_1cb8da0 {
    ObjDosun();
    explicit ObjDosun(const ActorInit& init);  // 0x0af7090
    TYPE_INFO(ObjDosun, Type_1cb8da0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjDosun() override;
    void update();
    char _b0[0x480];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjDosun, ObjDosun>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjDosun::ObjDosun() {}
DEFINE_REGISTER_SELF(ObjDosun)
