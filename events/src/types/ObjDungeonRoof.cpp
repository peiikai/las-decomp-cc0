// 0x0b2e770 _Z11createActorIL9ActorKind438E14ObjDungeonRoofENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b2e8b0 _ZN12ActorFactory6createI14ObjDungeonRoofEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b2ece0 _ZNSt3__110shared_ptrI14ObjDungeonRoofED2Ev
// 0x0b2ed40 _Z9makeActorI14ObjDungeonRoofENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b2f7d0 _ZNK14ObjDungeonRoof6isTypeEPK8TypeInfo
// 0x0b2f900 _ZNK14ObjDungeonRoof8typeInfoEv
// 0x0b2f920 _ZN14ObjDungeonRoof12registerSelfEv
// 0x0b31520 _Z6lockAsI14ObjDungeonRoof11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b31650 _ZN14ObjDungeonRoof14staticTypeInfoEv
// 0x0b31a00 _ZNSt3__120__shared_ptr_emplaceI14ObjDungeonRoofNS_9allocatorIS1_EEED2Ev
// 0x0b31a30 _ZNSt3__120__shared_ptr_emplaceI14ObjDungeonRoofNS_9allocatorIS1_EEED0Ev
// 0x0b31a70 _ZNSt3__120__shared_ptr_emplaceI14ObjDungeonRoofNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b31a80 _ZNSt3__120__shared_ptr_emplaceI14ObjDungeonRoofNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
// 0x0b32940 _ZNK15DerivedTypeInfoI14ObjDungeonRoofE9isDerivedEPK8TypeInfo
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjDungeonRoof : Type_1cab3e8 {
    ObjDungeonRoof();
    explicit ObjDungeonRoof(const ActorInit& init);
    TYPE_INFO(ObjDungeonRoof, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjDungeonRoof() override;
    char _b0[0x2a0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjDungeonRoof, ObjDungeonRoof>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjDungeonRoof::ObjDungeonRoof() {}
DEFINE_REGISTER_SELF(ObjDungeonRoof)
