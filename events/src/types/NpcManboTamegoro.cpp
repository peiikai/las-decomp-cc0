// 0x09dcc70 _Z11createActorIL9ActorKind375E16NpcManboTamegoroENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x09dcdb0 _ZN12ActorFactory6createI16NpcManboTamegoroEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x09dd1e0 _ZNSt3__110shared_ptrI16NpcManboTamegoroED2Ev
// 0x09dd240 _Z9makeActorI16NpcManboTamegoroENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x09dd9f0 _ZNK16NpcManboTamegoro6isTypeEPK8TypeInfo
// 0x09ddb20 _ZNK16NpcManboTamegoro8typeInfoEv
// 0x09ddb40 _ZN16NpcManboTamegoro12registerSelfEv
// 0x09ddc10 _Z6lockAsI16NpcManboTamegoro11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09ddd40 _ZN16NpcManboTamegoro14staticTypeInfoEv
// 0x09e0b40 _ZNSt3__120__shared_ptr_emplaceI16NpcManboTamegoroNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x09e0b50 _ZNSt3__120__shared_ptr_emplaceI16NpcManboTamegoroNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcManboTamegoro : Type_1cab3e8 {
    NpcManboTamegoro();
    explicit NpcManboTamegoro(const ActorInit& init);
    TYPE_INFO(NpcManboTamegoro, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcManboTamegoro() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcManboTamegoro, NpcManboTamegoro>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcManboTamegoro::NpcManboTamegoro() {}
DEFINE_REGISTER_SELF(NpcManboTamegoro)
