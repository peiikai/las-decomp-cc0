// 0x0cbdb60 _Z11createActorIL9ActorKind229E15ObjWindFishsEggENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cbdc90 _ZN12ActorFactory6createI15ObjWindFishsEggEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0cbe140 _Z9makeActorI15ObjWindFishsEggENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0cbe9a0 _ZNK15ObjWindFishsEgg6isTypeEPK8TypeInfo
// 0x0cbeb30 _ZNK15ObjWindFishsEgg8typeInfoEv
// 0x0cbeb90 _ZN15ObjWindFishsEgg12registerSelfEv
// 0x0cbec90 _Z6lockAsI15ObjWindFishsEgg11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cc1220 _ZNSt3__120__shared_ptr_emplaceI15ObjWindFishsEggNS_9allocatorIS1_EEED2Ev
// 0x0cc1250 _ZNSt3__120__shared_ptr_emplaceI15ObjWindFishsEggNS_9allocatorIS1_EEED0Ev
// 0x0cc1290 _ZNSt3__120__shared_ptr_emplaceI15ObjWindFishsEggNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0cc12a0 _ZNSt3__120__shared_ptr_emplaceI15ObjWindFishsEggNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjWindFishsEgg : Type_1cab3e8 {
    ObjWindFishsEgg();
    explicit ObjWindFishsEgg(const ActorInit& init);
    TYPE_INFO(ObjWindFishsEgg, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjWindFishsEgg() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjWindFishsEgg, ObjWindFishsEgg>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjWindFishsEgg::ObjWindFishsEgg() {}
DEFINE_REGISTER_SELF(ObjWindFishsEgg)
