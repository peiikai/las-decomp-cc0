// 0x0cb3dc0 _Z11createActorIL9ActorKind602E17ObjTurtleRockWallENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0cb3ef0 _ZN12ActorFactory6createI17ObjTurtleRockWallEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0cb43a0 _Z9makeActorI17ObjTurtleRockWallENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0cb49d0 _ZNK17ObjTurtleRockWall6isTypeEPK8TypeInfo
// 0x0cb4b60 _ZNK17ObjTurtleRockWall8typeInfoEv
// 0x0cb4bc0 _ZN17ObjTurtleRockWall12registerSelfEv
// 0x0cb4cc0 _Z6lockAsI17ObjTurtleRockWall11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0cb50d0 _ZNSt3__120__shared_ptr_emplaceI17ObjTurtleRockWallNS_9allocatorIS1_EEED2Ev
// 0x0cb5100 _ZNSt3__120__shared_ptr_emplaceI17ObjTurtleRockWallNS_9allocatorIS1_EEED0Ev
// 0x0cb5140 _ZNSt3__120__shared_ptr_emplaceI17ObjTurtleRockWallNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0cb5150 _ZNSt3__120__shared_ptr_emplaceI17ObjTurtleRockWallNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjTurtleRockWall : Type_1cab3e8 {
    ObjTurtleRockWall();
    explicit ObjTurtleRockWall(const ActorInit& init);
    TYPE_INFO(ObjTurtleRockWall, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjTurtleRockWall() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjTurtleRockWall, ObjTurtleRockWall>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjTurtleRockWall::ObjTurtleRockWall() {}
DEFINE_REGISTER_SELF(ObjTurtleRockWall)
