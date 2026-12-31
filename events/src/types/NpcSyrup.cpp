// 0x0a3e230 _Z11createActorIL9ActorKind353E8NpcSyrupENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a3e370 _ZN12ActorFactory6createI8NpcSyrupEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a3e7a0 _ZNSt3__110shared_ptrI8NpcSyrupED2Ev
// 0x0a3e800 _Z9makeActorI8NpcSyrupENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a3ef00 _ZNK8NpcSyrup6isTypeEPK8TypeInfo
// 0x0a3f030 _ZNK8NpcSyrup8typeInfoEv
// 0x0a3f050 _ZN8NpcSyrup12registerSelfEv
// 0x0a3f120 _Z6lockAsI8NpcSyrup11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a3f250 _ZN8NpcSyrup14staticTypeInfoEv
// 0x0a41c00 _ZNSt3__120__shared_ptr_emplaceI8NpcSyrupNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a41c10 _ZNSt3__120__shared_ptr_emplaceI8NpcSyrupNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcSyrup : Type_1cab3e8 {
    NpcSyrup();
    explicit NpcSyrup(const ActorInit& init);
    TYPE_INFO(NpcSyrup, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcSyrup() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcSyrup, NpcSyrup>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcSyrup::NpcSyrup() {}
DEFINE_REGISTER_SELF(NpcSyrup)
