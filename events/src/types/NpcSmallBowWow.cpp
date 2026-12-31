// 0x0a3a0e0 _Z11createActorIL9ActorKind334E14NpcSmallBowWowENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a3a220 _ZN12ActorFactory6createI14NpcSmallBowWowEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a3a650 _ZNSt3__110shared_ptrI14NpcSmallBowWowED2Ev
// 0x0a3a6b0 _Z9makeActorI14NpcSmallBowWowENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a3add0 _ZNK14NpcSmallBowWow6isTypeEPK8TypeInfo
// 0x0a3af00 _ZNK14NpcSmallBowWow8typeInfoEv
// 0x0a3af20 _ZN14NpcSmallBowWow12registerSelfEv
// 0x0a3aff0 _Z6lockAsI14NpcSmallBowWow11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a3b120 _ZN14NpcSmallBowWow14staticTypeInfoEv
// 0x0a3e0d0 _ZNSt3__120__shared_ptr_emplaceI14NpcSmallBowWowNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a3e0e0 _ZNSt3__120__shared_ptr_emplaceI14NpcSmallBowWowNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0a3e0f0 _Z11createActorIL9ActorKind335E14NpcSmallBowWowENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcSmallBowWow : Type_1cab3e8 {
    NpcSmallBowWow();
    explicit NpcSmallBowWow(const ActorInit& init);
    TYPE_INFO(NpcSmallBowWow, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcSmallBowWow() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcSmallBowWow, NpcSmallBowWow>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::NpcRibbonBowWow, NpcSmallBowWow>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcSmallBowWow::NpcSmallBowWow() {}
DEFINE_REGISTER_SELF(NpcSmallBowWow)
