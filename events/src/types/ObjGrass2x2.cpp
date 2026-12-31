// 0x0ba2eb0 _ZN11ObjGrass2x214staticTypeInfoEv
// 0x0ba2f60 _ZNSt3__110shared_ptrI11ObjGrass2x2ED2Ev
// 0x0ba76f0 _Z11createActorIL9ActorKind607E11ObjGrass2x2ENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0ba7830 _ZN12ActorFactory6createI11ObjGrass2x2EENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0ba7c60 _Z9makeActorI11ObjGrass2x2ENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0ba8580 _ZNK11ObjGrass2x26isTypeEPK8TypeInfo
// 0x0ba86b0 _ZNK11ObjGrass2x28typeInfoEv
// 0x0ba86d0 _ZN11ObjGrass2x212registerSelfEv
// 0x0ba8780 _Z6lockAsI11ObjGrass2x211SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ba97e0 _ZNSt3__120__shared_ptr_emplaceI11ObjGrass2x2NS_9allocatorIS1_EEED2Ev
// 0x0ba9810 _ZNSt3__120__shared_ptr_emplaceI11ObjGrass2x2NS_9allocatorIS1_EEED0Ev
// 0x0ba9850 _ZNSt3__120__shared_ptr_emplaceI11ObjGrass2x2NS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0ba9860 _ZNSt3__120__shared_ptr_emplaceI11ObjGrass2x2NS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjGrass2x2 : Type_1cab3e8 {
    ObjGrass2x2();
    explicit ObjGrass2x2(const ActorInit& init);
    TYPE_INFO(ObjGrass2x2, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjGrass2x2() override;
    char _b0[0x220];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjGrass2x2, ObjGrass2x2>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjGrass2x2::ObjGrass2x2() {}
DEFINE_REGISTER_SELF(ObjGrass2x2)
