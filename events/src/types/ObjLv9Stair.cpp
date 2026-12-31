// 0x0673240 _ZN11ObjLv9Stair14staticTypeInfoEv
// 0x06734e0 _ZNSt3__110shared_ptrI11ObjLv9StairED2Ev
// 0x0c03dd0 _Z11createActorIL9ActorKind606E11ObjLv9StairENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c03f10 _ZN12ActorFactory6createI11ObjLv9StairEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c04340 _Z9makeActorI11ObjLv9StairENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c04a30 _ZNK11ObjLv9Stair6isTypeEPK8TypeInfo
// 0x0c04b60 _ZNK11ObjLv9Stair8typeInfoEv
// 0x0c04b80 _ZN11ObjLv9Stair12registerSelfEv
// 0x0c04c50 _Z6lockAsI11ObjLv9Stair11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c07920 _ZNSt3__120__shared_ptr_emplaceI11ObjLv9StairNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c07930 _ZNSt3__120__shared_ptr_emplaceI11ObjLv9StairNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjLv9Stair : Type_1cab3e8 {
    ObjLv9Stair();
    explicit ObjLv9Stair(const ActorInit& init);
    TYPE_INFO(ObjLv9Stair, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjLv9Stair() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjLv9Stair, ObjLv9Stair>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjLv9Stair::ObjLv9Stair() {}
DEFINE_REGISTER_SELF(ObjLv9Stair)
