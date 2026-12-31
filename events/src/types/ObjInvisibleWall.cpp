// 0x0bc7370 _Z11createActorIL9ActorKind621E16ObjInvisibleWallENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0bc74a0 _ZN12ActorFactory6createI16ObjInvisibleWallEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0bc7950 _Z9makeActorI16ObjInvisibleWallENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0bc8070 _ZNK16ObjInvisibleWall6isTypeEPK8TypeInfo
// 0x0bc8200 _ZNK16ObjInvisibleWall8typeInfoEv
// 0x0bc8260 _ZN16ObjInvisibleWall12registerSelfEv
// 0x0bc8340 _Z6lockAsI16ObjInvisibleWall11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bc85f0 _ZNSt3__120__shared_ptr_emplaceI16ObjInvisibleWallNS_9allocatorIS1_EEED2Ev
// 0x0bc8620 _ZNSt3__120__shared_ptr_emplaceI16ObjInvisibleWallNS_9allocatorIS1_EEED0Ev
// 0x0bc8660 _ZNSt3__120__shared_ptr_emplaceI16ObjInvisibleWallNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0bc8670 _ZNSt3__120__shared_ptr_emplaceI16ObjInvisibleWallNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjInvisibleWall : Type_1cab3e8 {
    ObjInvisibleWall();
    explicit ObjInvisibleWall(const ActorInit& init);
    TYPE_INFO(ObjInvisibleWall, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjInvisibleWall() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjInvisibleWall, ObjInvisibleWall>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjInvisibleWall::ObjInvisibleWall() {}
DEFINE_REGISTER_SELF(ObjInvisibleWall)
