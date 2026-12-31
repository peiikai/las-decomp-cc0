// 0x0bb0970 _Z11createActorIL9ActorKind264E13ObjHookBridgeENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0bb0ab0 _ZN12ActorFactory6createI13ObjHookBridgeEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0bb0ee0 _ZNSt3__110shared_ptrI13ObjHookBridgeED2Ev
// 0x0bb0f40 _Z9makeActorI13ObjHookBridgeENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0bb0fe0 _ZNSt3__110shared_ptrI13ObjHookBridgeE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0bb2bb0 _ZNK13ObjHookBridge6isTypeEPK8TypeInfo
// 0x0bb2ce0 _ZNK13ObjHookBridge8typeInfoEv
// 0x0bb2d00 _ZN13ObjHookBridge12registerSelfEv
// 0x0bb3010 _Z6lockAsI13ObjHookBridge11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bb3140 _ZN10UpdateList3addI13ObjHookBridgeEEvRKNSt3__110shared_ptrIT_EE
// 0x0bb3250 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjHookBridgeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0bb3270 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjHookBridgeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0bb32b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjHookBridgeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0bb3310 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjHookBridgeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0bb3350 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjHookBridgeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0bb3360 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjHookBridgeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0bb3390 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjHookBridgeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0bb34b0 _ZN13ObjHookBridge14staticTypeInfoEv
// 0x0bb5e10 _ZNSt3__120__shared_ptr_emplaceI13ObjHookBridgeNS_9allocatorIS1_EEED2Ev
// 0x0bb5e40 _ZNSt3__120__shared_ptr_emplaceI13ObjHookBridgeNS_9allocatorIS1_EEED0Ev
// 0x0bb5e80 _ZNSt3__120__shared_ptr_emplaceI13ObjHookBridgeNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0bb5e90 _ZNSt3__120__shared_ptr_emplaceI13ObjHookBridgeNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

class Owner_0bb33e0;
struct ObjHookBridge final : Type_1cab3e8 {
    ObjHookBridge();
    explicit ObjHookBridge(const ActorInit& init);  // 0x0bb1110
    TYPE_INFO(ObjHookBridge, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjHookBridge() override;
    char _b0[0x200];
    StateMachine<Owner_0bb33e0, 3> mStates;  // 0x2b0
    void update() { mStates.update(); }
    int priority() const final { return mPriority; }
    char _end[0x1d0 - sizeof(mStates)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjHookBridge, ObjHookBridge>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjHookBridge::ObjHookBridge() {}
DEFINE_REGISTER_SELF(ObjHookBridge)
