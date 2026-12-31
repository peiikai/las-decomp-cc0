// 0x0a555e0 _Z11createActorIL9ActorKind388E11NpcWindFishENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a55720 _ZN12ActorFactory6createI11NpcWindFishEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a55b50 _ZNSt3__110shared_ptrI11NpcWindFishED2Ev
// 0x0a55bb0 _Z9makeActorI11NpcWindFishENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a562b0 _ZNK11NpcWindFish6isTypeEPK8TypeInfo
// 0x0a563e0 _ZNK11NpcWindFish8typeInfoEv
// 0x0a56400 _ZN11NpcWindFish12registerSelfEv
// 0x0a564f0 _Z6lockAsI11NpcWindFish11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a56620 _ZN10UpdateList3addI11NpcWindFishEEvRKNSt3__110shared_ptrIT_EE
// 0x0a56760 _ZNSt3__110__function6__funcIZN10UpdateList3addI11NpcWindFishEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0a56780 _ZNSt3__110__function6__funcIZN10UpdateList3addI11NpcWindFishEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0a567c0 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11NpcWindFishEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0a56820 _ZNKSt3__110__function6__funcIZN10UpdateList3addI11NpcWindFishEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0a56860 _ZNSt3__110__function6__funcIZN10UpdateList3addI11NpcWindFishEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0a56870 _ZNSt3__110__function6__funcIZN10UpdateList3addI11NpcWindFishEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0a568a0 _ZNSt3__110__function6__funcIZN10UpdateList3addI11NpcWindFishEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
// 0x0a569c0 _ZN11NpcWindFish14staticTypeInfoEv
// 0x0a5a1f0 _ZNSt3__120__shared_ptr_emplaceI11NpcWindFishNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a5a200 _ZNSt3__120__shared_ptr_emplaceI11NpcWindFishNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcWindFish : Type_1cab3e8 {
    NpcWindFish();
    explicit NpcWindFish(const ActorInit& init);
    TYPE_INFO(NpcWindFish, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~NpcWindFish() override;
    struct Part {
        void update();
    };
    char _b0[0x1f8];
    Part* mPart;  // 0x2a8
    void update() { mPart->update(); }
    char _end[0x18 - sizeof(mPart)];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcWindFish, NpcWindFish>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcWindFish::NpcWindFish() {}
DEFINE_REGISTER_SELF(NpcWindFish)
