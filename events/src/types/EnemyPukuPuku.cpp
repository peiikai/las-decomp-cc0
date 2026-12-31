// 0x060b950 _Z11createActorIL9ActorKind69E13EnemyPukuPukuENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x060ba90 _ZN12ActorFactory6createI13EnemyPukuPukuEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x060bec0 _ZNSt3__110shared_ptrI13EnemyPukuPukuED2Ev
// 0x060bf20 _Z9makeActorI13EnemyPukuPukuENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x060bfc0 _ZNSt3__110shared_ptrI13EnemyPukuPukuE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x060e430 _ZNK13EnemyPukuPuku6isTypeEPK8TypeInfo
// 0x060e480 _ZNK13EnemyPukuPuku8typeInfoEv
// 0x060e4a0 _ZN13EnemyPukuPuku12registerSelfEv
// 0x060f280 _Z6lockAsI13EnemyPukuPuku11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x060f3b0 _ZN10UpdateList3addI13EnemyPukuPukuEEvRKNSt3__110shared_ptrIT_EE
// 0x060f4f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyPukuPukuEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x060f510 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyPukuPukuEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x060f550 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyPukuPukuEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x060f5b0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyPukuPukuEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x060f5f0 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyPukuPukuEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x060f600 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyPukuPukuEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x060f630 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyPukuPukuEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x060f8b0 _ZN13EnemyPukuPuku14staticTypeInfoEv
// 0x060f900 _ZNK15DerivedTypeInfoI12Type_1cb08e0E9isDerivedEPK8TypeInfo
// 0x060f950 _ZN12Type_1cb08e014staticTypeInfoEv
// 0x060f9f0 _ZN12Type_1cb08e09checkTypeEPK8TypeInfo
// 0x06173a0 _ZNSt3__120__shared_ptr_emplaceI13EnemyPukuPukuNS_9allocatorIS1_EEED2Ev
// 0x06173d0 _ZNSt3__120__shared_ptr_emplaceI13EnemyPukuPukuNS_9allocatorIS1_EEED0Ev
// 0x0617410 _ZNSt3__120__shared_ptr_emplaceI13EnemyPukuPukuNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0617420 _ZNSt3__120__shared_ptr_emplaceI13EnemyPukuPukuNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb08b0 : Type_1cab400 {
    Type_1cb08b0();
    TYPE_INFO(Type_1cb08b0, Type_1cab400);
};

struct Type_1cb08e0 : Type_1cb08b0 {
    Type_1cb08e0() {}
    TYPE_INFO(Type_1cb08e0, Type_1cb08b0);
};

struct EnemyPukuPuku : Type_1cb08e0 {
    EnemyPukuPuku();
    explicit EnemyPukuPuku(const ActorInit& init);  // 0x060c0f0
    TYPE_INFO(EnemyPukuPuku, Type_1cb08e0);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPukuPuku() override;
    void update();
    char _b0[0x17a0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPukuPuku, EnemyPukuPuku>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPukuPuku::EnemyPukuPuku() {}
DEFINE_REGISTER_SELF(EnemyPukuPuku)
