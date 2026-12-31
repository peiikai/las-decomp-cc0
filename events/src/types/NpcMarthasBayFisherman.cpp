// 0x09f77f0 _Z11createActorIL9ActorKind378E22NpcMarthasBayFishermanENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x09f7930 _ZN12ActorFactory6createI22NpcMarthasBayFishermanEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x09f7d60 _ZNSt3__110shared_ptrI22NpcMarthasBayFishermanED2Ev
// 0x09f7dc0 _Z9makeActorI22NpcMarthasBayFishermanENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x09f8680 _ZNK22NpcMarthasBayFisherman6isTypeEPK8TypeInfo
// 0x09f87b0 _ZNK22NpcMarthasBayFisherman8typeInfoEv
// 0x09f87d0 _ZN22NpcMarthasBayFisherman12registerSelfEv
// 0x09f88a0 _Z6lockAsI22NpcMarthasBayFisherman11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09f89d0 _ZN22NpcMarthasBayFisherman14staticTypeInfoEv
// 0x09fb4d0 _ZNSt3__120__shared_ptr_emplaceI22NpcMarthasBayFishermanNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x09fb4e0 _ZNSt3__120__shared_ptr_emplaceI22NpcMarthasBayFishermanNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcMarthasBayFisherman : Type_1cab3e8 {
    NpcMarthasBayFisherman();
    explicit NpcMarthasBayFisherman(const ActorInit& init);
    TYPE_INFO(NpcMarthasBayFisherman, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcMarthasBayFisherman() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcMarthasBayFisherman, NpcMarthasBayFisherman>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcMarthasBayFisherman::NpcMarthasBayFisherman() {}
DEFINE_REGISTER_SELF(NpcMarthasBayFisherman)
