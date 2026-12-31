// 0x096a4f0 _Z11createActorIL9ActorKind358E13NpcCrazyTracyENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x096a630 _ZN12ActorFactory6createI13NpcCrazyTracyEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x096aa60 _ZNSt3__110shared_ptrI13NpcCrazyTracyED2Ev
// 0x096aac0 _Z9makeActorI13NpcCrazyTracyENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x096b1c0 _ZNK13NpcCrazyTracy6isTypeEPK8TypeInfo
// 0x096b2f0 _ZNK13NpcCrazyTracy8typeInfoEv
// 0x096b310 _ZN13NpcCrazyTracy12registerSelfEv
// 0x096b3e0 _Z6lockAsI13NpcCrazyTracy11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x096b510 _ZN13NpcCrazyTracy14staticTypeInfoEv
// 0x096d040 _ZNSt3__120__shared_ptr_emplaceI13NpcCrazyTracyNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x096d050 _ZNSt3__120__shared_ptr_emplaceI13NpcCrazyTracyNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcCrazyTracy : Type_1cab3e8 {
    NpcCrazyTracy();
    explicit NpcCrazyTracy(const ActorInit& init);
    TYPE_INFO(NpcCrazyTracy, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcCrazyTracy() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcCrazyTracy, NpcCrazyTracy>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcCrazyTracy::NpcCrazyTracy() {}
DEFINE_REGISTER_SELF(NpcCrazyTracy)
