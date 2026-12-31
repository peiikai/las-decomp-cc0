// 0x0a4f2f0 _Z11createActorIL9ActorKind372E9NpcWalrusENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a4f430 _ZN12ActorFactory6createI9NpcWalrusEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a4f860 _ZNSt3__110shared_ptrI9NpcWalrusED2Ev
// 0x0a4f8c0 _Z9makeActorI9NpcWalrusENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a4ffc0 _ZNK9NpcWalrus6isTypeEPK8TypeInfo
// 0x0a500f0 _ZNK9NpcWalrus8typeInfoEv
// 0x0a50110 _ZN9NpcWalrus12registerSelfEv
// 0x0a501e0 _Z6lockAsI9NpcWalrus11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a50310 _ZN9NpcWalrus14staticTypeInfoEv
// 0x0a555c0 _ZNSt3__120__shared_ptr_emplaceI9NpcWalrusNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a555d0 _ZNSt3__120__shared_ptr_emplaceI9NpcWalrusNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcWalrus : Type_1cab3e8 {
    NpcWalrus();
    explicit NpcWalrus(const ActorInit& init);
    TYPE_INFO(NpcWalrus, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcWalrus() override;
    char _b0[0x220];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcWalrus, NpcWalrus>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcWalrus::NpcWalrus() {}
DEFINE_REGISTER_SELF(NpcWalrus)
