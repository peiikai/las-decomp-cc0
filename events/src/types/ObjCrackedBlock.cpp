// 0x0c77500 _Z11createActorIL9ActorKind424E15ObjCrackedBlockENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c77640 _ZN12ActorFactory6createI15ObjCrackedBlockEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c77a70 _ZNSt3__110shared_ptrI15ObjCrackedBlockED2Ev
// 0x0c77ad0 _Z9makeActorI15ObjCrackedBlockENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c78300 _ZNK15ObjCrackedBlock6isTypeEPK8TypeInfo
// 0x0c78430 _ZNK15ObjCrackedBlock8typeInfoEv
// 0x0c78450 _ZN15ObjCrackedBlock12registerSelfEv
// 0x0c78500 _Z6lockAsI15ObjCrackedBlock11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c78630 _ZN15ObjCrackedBlock14staticTypeInfoEv
// 0x0c7b720 _ZNSt3__120__shared_ptr_emplaceI15ObjCrackedBlockNS_9allocatorIS1_EEED2Ev
// 0x0c7b750 _ZNSt3__120__shared_ptr_emplaceI15ObjCrackedBlockNS_9allocatorIS1_EEED0Ev
// 0x0c7b790 _ZNSt3__120__shared_ptr_emplaceI15ObjCrackedBlockNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c7b7a0 _ZNSt3__120__shared_ptr_emplaceI15ObjCrackedBlockNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0c7b7b0 _Z11createActorIL9ActorKind257E15ObjCrackedBlockENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjCrackedBlock : Type_1cab3e8 {
    ObjCrackedBlock();
    explicit ObjCrackedBlock(const ActorInit& init);
    TYPE_INFO(ObjCrackedBlock, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjCrackedBlock() override;
    char _b0[0x230];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjCrackedBlock, ObjCrackedBlock>(const std::shared_ptr<Scene>&, const ActorParam*);
template std::shared_ptr<SceneObject> createActor<ActorKind::ObjSplitCaveRock, ObjCrackedBlock>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjCrackedBlock::ObjCrackedBlock() {}
DEFINE_REGISTER_SELF(ObjCrackedBlock)
