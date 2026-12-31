// 0x0941be0 _Z11createActorIL9ActorKind367E11NpcChefBearENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0941d20 _ZN12ActorFactory6createI11NpcChefBearEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0942150 _ZNSt3__110shared_ptrI11NpcChefBearED2Ev
// 0x09421b0 _Z9makeActorI11NpcChefBearENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x09429a0 _ZNK11NpcChefBear6isTypeEPK8TypeInfo
// 0x0942ad0 _ZNK11NpcChefBear8typeInfoEv
// 0x0942af0 _ZN11NpcChefBear12registerSelfEv
// 0x0942f90 _Z6lockAsI11NpcChefBear11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09430c0 _ZN11NpcChefBear14staticTypeInfoEv
// 0x0943e70 _ZNSt3__120__shared_ptr_emplaceI11NpcChefBearNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0943e80 _ZNSt3__120__shared_ptr_emplaceI11NpcChefBearNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcChefBear : Type_1cab3e8 {
    NpcChefBear();
    explicit NpcChefBear(const ActorInit& init);
    TYPE_INFO(NpcChefBear, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcChefBear() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcChefBear, NpcChefBear>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcChefBear::NpcChefBear() {}
DEFINE_REGISTER_SELF(NpcChefBear)
