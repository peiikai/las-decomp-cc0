// 0x0336290 _ZNSt3__110shared_ptrI13ObjCrossMagicED2Ev
// 0x0339b10 _ZN13ObjCrossMagic14staticTypeInfoEv
// 0x0ae8fb0 _Z11createActorIL9ActorKind487E13ObjCrossMagicENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ae90f0 _ZN12ActorFactory6createI13ObjCrossMagicEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ae9520 _Z9makeActorI13ObjCrossMagicENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0ae9ac0 _ZNK13ObjCrossMagic6isTypeEPK8TypeInfo
// 0x0ae9c40 _ZNK13ObjCrossMagic8typeInfoEv
// 0x0ae9c60 _ZN13ObjCrossMagic12registerSelfEv
// 0x0ae9e20 _Z6lockAsI13ObjCrossMagic11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ae9f50 _ZN10UpdateList3addI13ObjCrossMagicEEvRKNSt3__110shared_ptrIT_EE
// 0x0aea060 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCrossMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0aea080 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCrossMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0aea0c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjCrossMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0aea120 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13ObjCrossMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0aea160 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCrossMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0aea170 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCrossMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0aea1a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13ObjCrossMagicEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0aeb7a0 _ZNSt3__120__shared_ptr_emplaceI13ObjCrossMagicNS_9allocatorIS1_EEED2Ev
// 0x0aeb7d0 _ZNSt3__120__shared_ptr_emplaceI13ObjCrossMagicNS_9allocatorIS1_EEED0Ev
// 0x0aeb810 _ZNSt3__120__shared_ptr_emplaceI13ObjCrossMagicNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0aeb820 _ZNSt3__120__shared_ptr_emplaceI13ObjCrossMagicNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cadfb8 : Type_1cab3e8 {
    Type_1cadfb8();
    TYPE_INFO(Type_1cadfb8, Type_1cab3e8);
};

struct ObjCrossMagic final : Type_1cadfb8 {
    ObjCrossMagic();
    explicit ObjCrossMagic(const ActorInit& init);
    TYPE_INFO(ObjCrossMagic, Type_1cadfb8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~ObjCrossMagic() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x2a0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjCrossMagic, ObjCrossMagic>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjCrossMagic::ObjCrossMagic() {}
DEFINE_REGISTER_SELF(ObjCrossMagic)
