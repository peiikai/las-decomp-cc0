// 0x0991010 _Z11createActorIL9ActorKind340E12NpcFishermanENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0991140 _ZN12ActorFactory6createI12NpcFishermanEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x09915f0 _Z9makeActorI12NpcFishermanENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0991e40 _ZNK12NpcFisherman6isTypeEPK8TypeInfo
// 0x0991fd0 _ZNK12NpcFisherman8typeInfoEv
// 0x0992030 _ZN12NpcFisherman12registerSelfEv
// 0x0992130 _Z6lockAsI12NpcFisherman11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09939f0 _ZNSt3__120__shared_ptr_emplaceI12NpcFishermanNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0993a00 _ZNSt3__120__shared_ptr_emplaceI12NpcFishermanNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcFisherman : Type_1cab3e8 {
    NpcFisherman();
    explicit NpcFisherman(const ActorInit& init);
    TYPE_INFO(NpcFisherman, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcFisherman() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcFisherman, NpcFisherman>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcFisherman::NpcFisherman() {}
DEFINE_REGISTER_SELF(NpcFisherman)
