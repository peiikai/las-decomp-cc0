// 0x043e5c0 _Z11createActorIL9ActorKind77E13EnemyKarakoroENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x043e700 _ZN12ActorFactory6createI13EnemyKarakoroEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x043eb30 _ZNSt3__110shared_ptrI13EnemyKarakoroED2Ev
// 0x043eb90 _Z9makeActorI13EnemyKarakoroENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x043ec30 _ZNSt3__110shared_ptrI13EnemyKarakoroE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x0441d80 _ZNK13EnemyKarakoro6isTypeEPK8TypeInfo
// 0x0441dd0 _ZNK13EnemyKarakoro8typeInfoEv
// 0x0441df0 _ZN13EnemyKarakoro12registerSelfEv
// 0x04424e0 _Z6lockAsI13EnemyKarakoro11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0442610 _ZN10UpdateList3addI13EnemyKarakoroEEvRKNSt3__110shared_ptrIT_EE
// 0x0442720 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyKarakoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0442740 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyKarakoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0442780 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyKarakoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x04427e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI13EnemyKarakoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0442820 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyKarakoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0442830 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyKarakoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0442860 _ZNSt3__110__function6__funcIZN10UpdateList3addI13EnemyKarakoroEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0442b30 _ZN13EnemyKarakoro14staticTypeInfoEv
// 0x0442b80 _ZNK15DerivedTypeInfoI12Type_1caf930E9isDerivedEPK8TypeInfo
// 0x0442bd0 _ZN12Type_1caf93014staticTypeInfoEv
// 0x0442c70 _ZN12Type_1caf9309checkTypeEPK8TypeInfo
// 0x044abe0 _ZNSt3__120__shared_ptr_emplaceI13EnemyKarakoroNS_9allocatorIS1_EEED2Ev
// 0x044ac10 _ZNSt3__120__shared_ptr_emplaceI13EnemyKarakoroNS_9allocatorIS1_EEED0Ev
// 0x044ac50 _ZNSt3__120__shared_ptr_emplaceI13EnemyKarakoroNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x044ac60 _ZNSt3__120__shared_ptr_emplaceI13EnemyKarakoroNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x044ac70 _Z11createActorIL9ActorKind78E13EnemyKarakoroENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x044adb0 _Z11createActorIL9ActorKind79E13EnemyKarakoroENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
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

struct Type_1caf910 : Type_1cab400 {
    Type_1caf910();
    TYPE_INFO(Type_1caf910, Type_1cab400);
};

struct Type_1caf930 : Type_1caf910 {
    Type_1caf930() {}
    TYPE_INFO(Type_1caf930, Type_1caf910);
};

struct EnemyKarakoro final : Type_1caf930 {
    EnemyKarakoro();
    explicit EnemyKarakoro(const ActorInit& init);  // 0x043ed60
    TYPE_INFO(EnemyKarakoro, Type_1caf930);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyKarakoro() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x1730];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyKarakoroGreen, EnemyKarakoro>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyKarakoroRed, EnemyKarakoro>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyKarakoroBlue, EnemyKarakoro>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyKarakoro::EnemyKarakoro() {}
DEFINE_REGISTER_SELF(EnemyKarakoro)
