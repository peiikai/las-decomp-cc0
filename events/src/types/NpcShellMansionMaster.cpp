// 0x0a31650 _Z11createActorIL9ActorKind464E21NpcShellMansionMasterENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0a31790 _ZN12ActorFactory6createI21NpcShellMansionMasterEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0a31bc0 _ZNSt3__110shared_ptrI21NpcShellMansionMasterED2Ev
// 0x0a31c20 _Z9makeActorI21NpcShellMansionMasterENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0a32310 _ZNK21NpcShellMansionMaster6isTypeEPK8TypeInfo
// 0x0a32440 _ZNK21NpcShellMansionMaster8typeInfoEv
// 0x0a32460 _ZN21NpcShellMansionMaster12registerSelfEv
// 0x0a32890 _Z6lockAsI21NpcShellMansionMaster11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a329c0 _ZN21NpcShellMansionMaster14staticTypeInfoEv
// 0x0a36f20 _ZNSt3__120__shared_ptr_emplaceI21NpcShellMansionMasterNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0a36f30 _ZNSt3__120__shared_ptr_emplaceI21NpcShellMansionMasterNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcShellMansionMaster : Type_1cab3e8 {
    NpcShellMansionMaster();
    explicit NpcShellMansionMaster(const ActorInit& init);
    TYPE_INFO(NpcShellMansionMaster, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcShellMansionMaster() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcShellMansionMaster, NpcShellMansionMaster>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcShellMansionMaster::NpcShellMansionMaster() {}
DEFINE_REGISTER_SELF(NpcShellMansionMaster)
