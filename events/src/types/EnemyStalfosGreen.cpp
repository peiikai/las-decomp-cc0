// 0x03361b0 _ZNSt3__110shared_ptrI17EnemyStalfosGreenED2Ev
// 0x0338e70 _ZN17EnemyStalfosGreen14staticTypeInfoEv
// 0x0338f30 _ZNK15DerivedTypeInfoI12Type_1caeff0E9isDerivedEPK8TypeInfo
// 0x0338f80 _ZN12Type_1caeff014staticTypeInfoEv
// 0x06b7030 _Z11createActorIL9ActorKind57E17EnemyStalfosGreenENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x06b7170 _ZN12ActorFactory6createI17EnemyStalfosGreenEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x06b75a0 _Z9makeActorI17EnemyStalfosGreenENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x06b7640 _ZNSt3__110shared_ptrI17EnemyStalfosGreenE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x06bb740 _ZNK17EnemyStalfosGreen6isTypeEPK8TypeInfo
// 0x06bb790 _ZNK17EnemyStalfosGreen8typeInfoEv
// 0x06bb7b0 _ZN17EnemyStalfosGreen12registerSelfEv
// 0x06bbc30 _Z6lockAsI17EnemyStalfosGreen11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06bbd60 _ZN10UpdateList3addI17EnemyStalfosGreenEEvRKNSt3__110shared_ptrIT_EE
// 0x06bbe70 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyStalfosGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x06bbe90 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyStalfosGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x06bbed0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17EnemyStalfosGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x06bbf30 _ZNKSt3__110__function6__funcIZN10UpdateList3addI17EnemyStalfosGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x06bbf70 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyStalfosGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x06bbf80 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyStalfosGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x06bbfb0 _ZNSt3__110__function6__funcIZN10UpdateList3addI17EnemyStalfosGreenEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x06bc430 _ZN12Type_1caeff09checkTypeEPK8TypeInfo
// 0x06c2aa0 _ZNSt3__120__shared_ptr_emplaceI17EnemyStalfosGreenNS_9allocatorIS1_EEED2Ev
// 0x06c2ad0 _ZNSt3__120__shared_ptr_emplaceI17EnemyStalfosGreenNS_9allocatorIS1_EEED0Ev
// 0x06c2b10 _ZNSt3__120__shared_ptr_emplaceI17EnemyStalfosGreenNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06c2b20 _ZNSt3__120__shared_ptr_emplaceI17EnemyStalfosGreenNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1caf000 : Type_1cab400 {
    Type_1caf000();
    TYPE_INFO(Type_1caf000, Type_1cab400);
};

struct Type_1caeff0 : Type_1caf000 {
    Type_1caeff0() {}
    TYPE_INFO(Type_1caeff0, Type_1caf000);
};

struct EnemyStalfosGreen final : Type_1caeff0 {
    EnemyStalfosGreen();
    explicit EnemyStalfosGreen(const ActorInit& init);  // 0x06b7770
    TYPE_INFO(EnemyStalfosGreen, Type_1caeff0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyStalfosGreen() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1690];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyStalfosGreen, EnemyStalfosGreen>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyStalfosGreen::EnemyStalfosGreen() {}
DEFINE_REGISTER_SELF(EnemyStalfosGreen)
