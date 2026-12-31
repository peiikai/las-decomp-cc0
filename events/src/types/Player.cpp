// 0x083aaf0 _ZN12ActorFactory6createI6PlayerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x083da50 _Z9makeActorI6PlayerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x083daf0 _ZNSt3__110shared_ptrI6PlayerE11make_sharedIJR9ActorInitEEES2_DpOT_
// 0x083dc20 _ZNSt3__120__shared_ptr_emplaceI6PlayerNS_9allocatorIS1_EEED2Ev
// 0x083dc50 _ZNSt3__120__shared_ptr_emplaceI6PlayerNS_9allocatorIS1_EEED0Ev
// 0x083dc90 _ZNSt3__120__shared_ptr_emplaceI6PlayerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x083dca0 _ZNSt3__120__shared_ptr_emplaceI6PlayerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0d24890 _Z11createActorIL9ActorKind0E6PlayerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0d32730 _ZNK6Player6isTypeEPK8TypeInfo
// 0x0d328c0 _ZNK6Player8typeInfoEv
// 0x0d32920 _ZN6Player12registerSelfEv
// 0x0d35050 _Z6lockAsI6Player11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0d351b0 _ZN10UpdateList3addI6PlayerEEvRKNSt3__110shared_ptrIT_EE
// 0x0d35340 _ZNSt3__110__function6__funcIZN10UpdateList3addI6PlayerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED2Ev
// 0x0d353b0 _ZNSt3__110__function6__funcIZN10UpdateList3addI6PlayerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEED0Ev
// 0x0d35420 _ZNKSt3__110__function6__funcIZN10UpdateList3addI6PlayerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEv
// 0x0d35480 _ZNKSt3__110__function6__funcIZN10UpdateList3addI6PlayerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7__cloneEPNS0_6__baseISI_EE
// 0x0d354c0 _ZNSt3__110__function6__funcIZN10UpdateList3addI6PlayerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE7destroyEv
// 0x0d35520 _ZNSt3__110__function6__funcIZN10UpdateList3addI6PlayerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEE18destroy_deallocateEv
// 0x0d35580 _ZNSt3__110__function6__funcIZN10UpdateList3addI6PlayerEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISA_EEFNS_10unique_ptrI4TaskNS_14default_deleteISE_EEEEvEEclEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Player : Type_1cab3e8 {
    Player();
    explicit Player(const ActorInit& init);  // 0x0d26910
    TYPE_INFO(Player, Type_1cab3e8);
    using Lists = InUpdateList;
    void registerSelf() override;
    void finish() override;
    ~Player() override;
    void update();
    char _b0[0x1ee0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::Player, Player>(const std::shared_ptr<Scene>&, const ActorParam*);

Player::Player() {}
DEFINE_REGISTER_SELF(Player)
