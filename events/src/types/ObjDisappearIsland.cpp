// 0x0aeedb0 _Z11createActorIL9ActorKind598E18ObjDisappearIslandENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0aeeef0 _ZN12ActorFactory6createI18ObjDisappearIslandEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0aef320 _ZNSt3__110shared_ptrI18ObjDisappearIslandED2Ev
// 0x0aef380 _Z9makeActorI18ObjDisappearIslandENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0aefa70 _ZNK18ObjDisappearIsland6isTypeEPK8TypeInfo
// 0x0aefba0 _ZNK18ObjDisappearIsland8typeInfoEv
// 0x0aefbc0 _ZN18ObjDisappearIsland12registerSelfEv
// 0x0aefc90 _Z6lockAsI18ObjDisappearIsland11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0aefdc0 _ZN18ObjDisappearIsland14staticTypeInfoEv
// 0x0af33b0 _ZNSt3__120__shared_ptr_emplaceI18ObjDisappearIslandNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0af33c0 _ZNSt3__120__shared_ptr_emplaceI18ObjDisappearIslandNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjDisappearIsland : Type_1cab3e8 {
    ObjDisappearIsland();
    explicit ObjDisappearIsland(const ActorInit& init);
    TYPE_INFO(ObjDisappearIsland, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjDisappearIsland() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjDisappearIsland, ObjDisappearIsland>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjDisappearIsland::ObjDisappearIsland() {}
DEFINE_REGISTER_SELF(ObjDisappearIsland)
