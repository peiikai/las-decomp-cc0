// 0x062c940 _Z11createActorIL9ActorKind37E9EnemyRopeENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x062ca80 _ZN12ActorFactory6createI9EnemyRopeEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x062ceb0 _ZNSt3__110shared_ptrI9EnemyRopeED2Ev
// 0x062cf10 _Z9makeActorI9EnemyRopeENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x062cfb0 _ZNSt3__110shared_ptrI9EnemyRopeE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x062ff50 _ZNK9EnemyRope6isTypeEPK8TypeInfo
// 0x062ffa0 _ZNK9EnemyRope8typeInfoEv
// 0x062ffc0 _ZN9EnemyRope12registerSelfEv
// 0x0630c00 _Z6lockAsI9EnemyRope11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0630d30 _ZN10UpdateList3addI9EnemyRopeEEvRKNSt3__110shared_ptrIT_EE
// 0x0630e40 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRopeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0630e60 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRopeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0630ea0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9EnemyRopeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0630f00 _ZNKSt3__110__function6__funcIZN10UpdateList3addI9EnemyRopeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0630f40 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRopeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0630f50 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRopeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0630f80 _ZNSt3__110__function6__funcIZN10UpdateList3addI9EnemyRopeEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0631880 _ZN9EnemyRope14staticTypeInfoEv
// 0x06318d0 _ZNK15DerivedTypeInfoI12Type_1cb0a98E9isDerivedEPK8TypeInfo
// 0x0631920 _ZN12Type_1cb0a9814staticTypeInfoEv
// 0x0631a10 _ZN12Type_1cb0a989checkTypeEPK8TypeInfo
// 0x0636760 _ZNSt3__120__shared_ptr_emplaceI9EnemyRopeNS_9allocatorIS1_EEED2Ev
// 0x0636790 _ZNSt3__120__shared_ptr_emplaceI9EnemyRopeNS_9allocatorIS1_EEED0Ev
// 0x06367d0 _ZNSt3__120__shared_ptr_emplaceI9EnemyRopeNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x06367e0 _ZNSt3__120__shared_ptr_emplaceI9EnemyRopeNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0aa8 : Type_1cab400 {
    Type_1cb0aa8();
    TYPE_INFO(Type_1cb0aa8, Type_1cab400);
};

struct Type_1cb0a98 : Type_1cb0aa8 {
    Type_1cb0a98() {}
    TYPE_INFO(Type_1cb0a98, Type_1cb0aa8);
};

struct EnemyRope final : Type_1cb0a98 {
    EnemyRope();
    explicit EnemyRope(const ActorInit& init);  // 0x062d0e0
    TYPE_INFO(EnemyRope, Type_1cb0a98);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyRope() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1460];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyRope, EnemyRope>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyRope::EnemyRope() {}
DEFINE_REGISTER_SELF(EnemyRope)
