// 0x0080140 _Z11createActorIL9ActorKind436E13AreaOuterWallENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0080270 _ZN12ActorFactory6createI13AreaOuterWallEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0080720 _Z9makeActorI13AreaOuterWallENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x00810e0 _ZNK13AreaOuterWall6isTypeEPK8TypeInfo
// 0x0081270 _ZNK13AreaOuterWall8typeInfoEv
// 0x00812d0 _ZN13AreaOuterWall12registerSelfEv
// 0x00813c0 _Z6lockAsI13AreaOuterWall11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0081520 _ZNSt3__120__shared_ptr_emplaceI13AreaOuterWallNS_9allocatorIS1_EEED2Ev
// 0x0081550 _ZNSt3__120__shared_ptr_emplaceI13AreaOuterWallNS_9allocatorIS1_EEED0Ev
// 0x0081590 _ZNSt3__120__shared_ptr_emplaceI13AreaOuterWallNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x00815a0 _ZNSt3__120__shared_ptr_emplaceI13AreaOuterWallNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct AreaOuterWall final : Type_1cab3e8 {
    AreaOuterWall();
    explicit AreaOuterWall(const ActorInit& init);
    TYPE_INFO(AreaOuterWall, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~AreaOuterWall() override;
    char _b0[0x230];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::AreaOuterWall, AreaOuterWall>(const std::shared_ptr<Scene>&, const ActorParam*);

AreaOuterWall::AreaOuterWall() {}
DEFINE_REGISTER_SELF(AreaOuterWall)
