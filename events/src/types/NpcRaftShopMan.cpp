// 0x0a21970 _Z11createActorIL9ActorKind380E14NpcRaftShopManENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a21ab0 _ZN12ActorFactory6createI14NpcRaftShopManEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a21ee0 _ZNSt3__110shared_ptrI14NpcRaftShopManED2Ev
// 0x0a21f40 _Z9makeActorI14NpcRaftShopManENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a22580 _ZNK14NpcRaftShopMan6isTypeEPK8TypeInfo
// 0x0a226b0 _ZNK14NpcRaftShopMan8typeInfoEv
// 0x0a226d0 _ZN14NpcRaftShopMan12registerSelfEv
// 0x0a227a0 _Z6lockAsI14NpcRaftShopMan11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a228d0 _ZN14NpcRaftShopMan14staticTypeInfoEv
// 0x0a23aa0 _ZNSt3__120__shared_ptr_emplaceI14NpcRaftShopManNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a23ab0 _ZNSt3__120__shared_ptr_emplaceI14NpcRaftShopManNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcRaftShopMan : Type_1cab3e8 {
    NpcRaftShopMan();
    explicit NpcRaftShopMan(const ActorInit& init);
    TYPE_INFO(NpcRaftShopMan, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcRaftShopMan() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcRaftShopMan, NpcRaftShopMan>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcRaftShopMan::NpcRaftShopMan() {}
DEFINE_REGISTER_SELF(NpcRaftShopMan)
