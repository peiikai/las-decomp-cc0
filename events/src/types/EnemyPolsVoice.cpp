// 0x05cd310 _Z11createActorIL9ActorKind55E14EnemyPolsVoiceENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x05cd450 _ZN12ActorFactory6createI14EnemyPolsVoiceEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x05cd880 _ZNSt3__110shared_ptrI14EnemyPolsVoiceED2Ev
// 0x05cd8e0 _Z9makeActorI14EnemyPolsVoiceENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x05cd980 _ZNSt3__110shared_ptrI14EnemyPolsVoiceE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x05d1c50 _ZNK14EnemyPolsVoice6isTypeEPK8TypeInfo
// 0x05d1ca0 _ZNK14EnemyPolsVoice8typeInfoEv
// 0x05d1cc0 _ZN14EnemyPolsVoice12registerSelfEv
// 0x05d1fe0 _Z6lockAsI14EnemyPolsVoice11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05d2110 _ZN10UpdateList3addI14EnemyPolsVoiceEEvRKNSt3__110shared_ptrIT_EE
// 0x05d2220 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyPolsVoiceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x05d2240 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyPolsVoiceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x05d2280 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyPolsVoiceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x05d22e0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI14EnemyPolsVoiceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x05d2320 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyPolsVoiceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x05d2330 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyPolsVoiceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x05d2360 _ZNSt3__110__function6__funcIZN10UpdateList3addI14EnemyPolsVoiceEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x05d26a0 _ZN14EnemyPolsVoice14staticTypeInfoEv
// 0x05d26f0 _ZNK15DerivedTypeInfoI12Type_1cb0738E9isDerivedEPK8TypeInfo
// 0x05d2740 _ZN12Type_1cb073814staticTypeInfoEv
// 0x05d27e0 _ZN12Type_1cb07389checkTypeEPK8TypeInfo
// 0x05d7ed0 _ZNSt3__120__shared_ptr_emplaceI14EnemyPolsVoiceNS_9allocatorIS1_EEED2Ev
// 0x05d7f00 _ZNSt3__120__shared_ptr_emplaceI14EnemyPolsVoiceNS_9allocatorIS1_EEED0Ev
// 0x05d7f40 _ZNSt3__120__shared_ptr_emplaceI14EnemyPolsVoiceNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x05d7f50 _ZNSt3__120__shared_ptr_emplaceI14EnemyPolsVoiceNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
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

struct Type_1cb0718 : Type_1cab400 {
    Type_1cb0718();
    TYPE_INFO(Type_1cb0718, Type_1cab400);
};

struct Type_1cb0738 : Type_1cb0718 {
    Type_1cb0738() {}
    TYPE_INFO(Type_1cb0738, Type_1cb0718);
};

struct EnemyPolsVoice final : Type_1cb0738 {
    EnemyPolsVoice();
    explicit EnemyPolsVoice(const ActorInit& init);  // 0x05cdab0
    TYPE_INFO(EnemyPolsVoice, Type_1cb0738);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~EnemyPolsVoice() override;
    void update();
    int priority() const final { return mPriority; }
    char _b0[0x14c0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::EnemyPolsVoice, EnemyPolsVoice>(const std::shared_ptr<Scene>&, const ActorParam*);

EnemyPolsVoice::EnemyPolsVoice() {}
DEFINE_REGISTER_SELF(EnemyPolsVoice)
