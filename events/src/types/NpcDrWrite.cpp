// 0x098ad60 _Z11createActorIL9ActorKind354E10NpcDrWriteENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x098aea0 _ZN12ActorFactory6createI10NpcDrWriteEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x098b2d0 _ZNSt3__110shared_ptrI10NpcDrWriteED2Ev
// 0x098b330 _Z9makeActorI10NpcDrWriteENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x098b970 _ZNK10NpcDrWrite6isTypeEPK8TypeInfo
// 0x098baa0 _ZNK10NpcDrWrite8typeInfoEv
// 0x098bac0 _ZN10NpcDrWrite12registerSelfEv
// 0x098bb90 _Z6lockAsI10NpcDrWrite11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x098bcc0 _ZN10NpcDrWrite14staticTypeInfoEv
// 0x0990ff0 _ZNSt3__120__shared_ptr_emplaceI10NpcDrWriteNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0991000 _ZNSt3__120__shared_ptr_emplaceI10NpcDrWriteNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcDrWrite : Type_1cab3e8 {
    NpcDrWrite();
    explicit NpcDrWrite(const ActorInit& init);
    TYPE_INFO(NpcDrWrite, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcDrWrite() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcDrWrite, NpcDrWrite>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcDrWrite::NpcDrWrite() {}
DEFINE_REGISTER_SELF(NpcDrWrite)
