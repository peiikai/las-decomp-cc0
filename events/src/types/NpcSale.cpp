// 0x0a2b920 _Z11createActorIL9ActorKind350E7NpcSaleENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a2ba60 _ZN12ActorFactory6createI7NpcSaleEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a2be90 _ZNSt3__110shared_ptrI7NpcSaleED2Ev
// 0x0a2bef0 _Z9makeActorI7NpcSaleENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a2c5f0 _ZNK7NpcSale6isTypeEPK8TypeInfo
// 0x0a2c720 _ZNK7NpcSale8typeInfoEv
// 0x0a2c740 _ZN7NpcSale12registerSelfEv
// 0x0a2c810 _Z6lockAsI7NpcSale11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a2c940 _ZN7NpcSale14staticTypeInfoEv
// 0x0a2edb0 _ZNSt3__120__shared_ptr_emplaceI7NpcSaleNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a2edc0 _ZNSt3__120__shared_ptr_emplaceI7NpcSaleNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcSale : Type_1cab3e8 {
    NpcSale();
    explicit NpcSale(const ActorInit& init);
    TYPE_INFO(NpcSale, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcSale() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcSale, NpcSale>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcSale::NpcSale() {}
DEFINE_REGISTER_SELF(NpcSale)
